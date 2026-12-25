// WALK03: lazy, read-only sprite overrides and compatible NPC gait synthesis.
// SPDX-License-Identifier: GPL-2.0-or-later
#ifndef EXULT_WALK03_RENDER_H
#define EXULT_WALK03_RENDER_H
#include "walk03_config.h"
#include "walk03_pixels.h"
#include "walk05_match.h"
#include "walk06_shape_key.h"
#include "walk07_alignment.h"
#include "files/U7file.h"
#include "fnames.h"
#include "shapeid.h"
#include "vgafile.h"
#include "ibuf8.h"
#include <png.h>
#include <map>
#include <memory>
#include <filesystem>
namespace walk03 {
struct Render_pose { Shape_frame* body=nullptr;Attachment hand; };
struct Native {
    Shape_frame* reference=nullptr;
    Raster raster;
    Box box;
};
inline Native native(int shape,int frame){
    Native n;n.reference=ShapeID(shape,frame).get_shape();
    auto* p=n.reference;
    if(!p||!p->is_rle()||p->is_empty()||p->get_width()<1||p->get_height()<1||
       p->get_xleft()>63||p->get_xright()>63||p->get_yabove()>63||p->get_ybelow()>63||
       p->get_width()>120||p->get_height()>120){n.reference=nullptr;return n;}
    Image_buffer8 target(128,128);target.fill8(255);p->paint_rle(&target,64,64);
    n.raster=Raster(128,128);
    for(int y=0;y<128;++y)std::copy_n(target.get_bits()+y*target.get_line_width(),128,n.raster.pixels.begin()+128*y);
    n.box=n.raster.bounds();if(!n.box.valid())n.reference=nullptr;
    return n;
}
struct Reference {
    int shape=0,dir=0,refdir=0,x=0,y=0,w=0,h=0;
    std::uint32_t hash=0;
    std::array<Raster,4> poses;
};
inline const char* party_name(int shape){
    switch(shape){
    case 721:return "Avatar_male";case 989:return "Avatar_female";
    case 465:return "Iolo";case 487:return "Shamino";case 488:return "Dupre";
    case 489:return "Spark";case 462:return "Sentri";case 490:return "Jaana";
    case 454:return "Julia";case 452:return "Katrina";case 460:return "Tseramed";
    default:return nullptr;}
}
inline const char* direction_name(int dir){
    switch(dir){case 0:return "Up";case 16:return "Down";case 32:return "Left";default:return "Right";}
}
struct Layout{
    Point origin;
    std::array<Point,8> body{},hand{};
};
inline Layout read_layout(const std::string& path){
    Layout l;std::ifstream f(path);std::string line;
    while(std::getline(f,line)){
        const auto c=line.find('#');if(c!=std::string::npos)line.resize(c);
        std::istringstream s(line);std::string key;if(!(s>>key))continue;
        auto valid=[](int v){return v>=-128&&v<=128;};
        if(key=="origin"){int x,y;if(s>>x>>y&&valid(x)&&valid(y))l.origin={x,y};}
        else if(key=="pose"){int i,x,y,hx,hy;if(s>>i>>x>>y>>hx>>hy&&i>=0&&i<8&&valid(x)&&valid(y)&&valid(hx)&&valid(hy)){l.body[i]={x,y};l.hand[i]={hx,hy};}}
    }return l;
}
struct Cycle{
    const Shape_frame* reference=nullptr;
    std::array<std::unique_ptr<Shape_frame>,8> frames;
    std::array<Attachment,8> hands;
    int count=0;
    bool custom=false,can_auto=false,auto_attempted=false;
    Render_pose get(double phase) const{
        if(!count||phase<0)return {};
        int i=std::min(count-1,int(phase*count/4.0));return {frames[i].get(),hands[i]};
    }
};
inline bool make_frame(Cycle& c,int i,const Raster& r,Point origin,Attachment hand){
    Box b=r.bounds();if(!b.valid()||b.w()>256||b.h()>256)return false;
    auto tight=r.tight(b);c.frames[i]=std::make_unique<Shape_frame>(tight.data(),b.w(),b.h(),origin.x-b.x,origin.y-b.y,true);
    c.hands[i]=hand;return true;
}
inline bool file_exists(const std::string& p){std::error_code ec;return std::filesystem::is_regular_file(p,ec);}
inline bool read_png(const std::string& path,int count,std::vector<Byte>& bytes,int& w,int& h){
    png_image image{};image.version=PNG_IMAGE_VERSION;
    if(!png_image_begin_read_from_file(&image,path.c_str())){png_image_free(&image);return false;}
    if(!image.width||!image.height||image.width%count||image.width/count>256||image.height>256){
        png_image_free(&image);return false;
    }
    image.format=PNG_FORMAT_RGBA;
    bytes.resize(PNG_IMAGE_SIZE(image));
    const bool ok=png_image_finish_read(&image,nullptr,bytes.data(),0,nullptr)!=0;
    w=image.width/count;h=image.height;png_image_free(&image);return ok;
}
inline Raster rgba_frame(const std::vector<Byte>& bytes,int w,int h,int count,int i,
                         const Raster& baseline,const Palette& pal,const Raster* original=nullptr,const Palette* source_pal=nullptr){
    // Determine edited occupied bounds before matching duplicates in baseline.
    Box b{w,h,-1,-1};
    for(int y=0;y<h;++y)for(int x=0;x<w;++x)
        if(bytes[(y*w*count+i*w+x)*4+3]>=128){b.x=std::min(b.x,x);b.y=std::min(b.y,y);b.r=std::max(b.r,x);b.b=std::max(b.b,y);}
    Raster r(w,h);const Box bb=baseline.bounds();
    for(int y=0;y<h;++y)for(int x=0;x<w;++x){
        auto* rgba=&bytes[(y*w*count+i*w+x)*4];
        const int bx=x-b.x+bb.x,by=y-b.y+bb.y;
        Byte prev=baseline.at(bx,by);
        // Unedited original art uses the native index even when SI deliberately
        // changes the RGB value at that index. Edited colors use SI palette RGB.
        if(original&&source_pal&&rgba[3]>=128&&prev!=255
            &&color_equal(*source_pal,original->at(bx,by),rgba))r.pixels[y*w+x]=prev;
        else r.pixels[y*w+x]=map_color(pal,rgba,prev);
    }return r;
}
class Assets {
    std::map<Shape_key,Reference> refs;
    std::map<Shape_key,Cycle> cycles;
    Palette palette{},si_palette{};
    bool palette_ok=false,si_palette_ok=false,si_palette_loaded=false;
    bool last_bg=true;
    bool game_initialized=false;
    unsigned generation=0;
    bool initialized=false;
    static Shape_key key(int shape,int dir){return shape_key(shape,dir);}
    void load_reference(){
        refs.clear();
        std::ifstream f("walk03/reference.dat",std::ios::binary);
        std::array<Byte,10> h{};
        if(f.read(reinterpret_cast<char*>(h.data()),h.size())&&std::string(reinterpret_cast<char*>(h.data()),8)==std::string("WALK01\0\1",8)&&h[8]==44&&h[9]==0){
            for(int i=0;i<44;++i){
                std::array<Byte,12> b{};
                if(!f.read(reinterpret_cast<char*>(b.data()),b.size())){refs.clear();break;}
                Reference r;r.shape=b[0]|b[1]<<8;r.dir=b[2];r.refdir=b[3];r.x=b[4];r.y=b[5];r.w=b[6];r.h=b[7];
                r.hash=std::uint32_t(b[8])|(std::uint32_t(b[9])<<8)|(std::uint32_t(b[10])<<16)|(std::uint32_t(b[11])<<24);
                bool ok=party_name(r.shape)&&r.dir<=48&&r.dir%16==0&&r.refdir<=48&&r.refdir%16==0&&r.w&&r.h&&r.x+r.w<=64&&r.y+r.h<=64;
                for(auto& p:r.poses){p=Raster(64,64);if(!f.read(reinterpret_cast<char*>(p.pixels.data()),4096)||!p.bounds().valid())ok=false;}
                if(!ok||!refs.emplace(key(r.shape,r.dir),std::move(r)).second){refs.clear();break;}
            }
            if(f.peek()!=std::char_traits<char>::eof())refs.clear();
        }
        std::ifstream p("walk03/palette.rgb",std::ios::binary);
        palette_ok=bool(p.read(reinterpret_cast<char*>(palette.data()),palette.size()))&&p.peek()==std::char_traits<char>::eof();
        std::cout<<"WALK03: "<<refs.size()<<" party reference cycles; RGB loader "<<(palette_ok?"ready":"unavailable")<<"\n";
    }
    void load_si_palette(){
        si_palette_loaded=true;si_palette_ok=false;
        try{
            const U7multiobject source(PALETTES_FLX,PATCH_PALETTES,0);
            size_t len=0;const auto raw=source.retrieve(len);
            si_palette_ok=base_palette(raw.get(),len,si_palette);
        }catch(...){ /* missing base palette: use native NPC animation */ }
        std::cout<<"WALK05: Serpent Isle base palette "<<(si_palette_ok?"ready":"unavailable")<<"\n";
    }
    // Shape numbers are not a cross-game identity. Verify both contacts and
    // the standing pose, including transparent holes and index or RGB identity.
    const Reference* match_si(int shape,int dir){
        if(!palette_ok||!si_palette_ok)return nullptr;
        const int refdir=dir==32?48:dir;
        const auto a=native(shape,refdir|1),b=native(shape,refdir|2),s=native(shape,refdir);
        if(!a.reference||!b.reference||!s.reference)return nullptr;
        const bool mirror=dir==32;
        const Reference* unique=nullptr;
        bool ambiguous=false;
        for(const auto& entry:refs){
            const auto& r=entry.second;
            if(r.dir!=dir||r.refdir!=refdir)continue;
            if(!match_native_pose(r.poses[0],palette,a.raster,si_palette,mirror)
                ||!match_native_pose(r.poses[1],palette,s.raster,si_palette,mirror)
                ||!match_native_pose(r.poses[2],palette,b.raster,si_palette,mirror)
                ||!match_native_pose(r.poses[3],palette,s.raster,si_palette,mirror))continue;
            if(r.shape==shape)return &r; // Prefer original ID, ONLY after pixel match.
            if(unique)ambiguous=true;
            else unique=&r;
        }
        return ambiguous?nullptr:unique;
    }
    bool build_party(Cycle& c,const Reference& ref,int shape,bool bg){
        const auto source_a=native(shape,ref.refdir|1);
        if(!source_a.reference)return false;
        if(bg&&(source_a.box.w()!=ref.w||source_a.box.h()!=ref.h||fingerprint(source_a.raster,source_a.box)!=ref.hash))return false;
        const auto source_b=native(shape,ref.refdir|2),source_s=native(shape,ref.refdir);
        if(!source_b.reference||!source_s.reference)return false;
        Point origin{ref.x+64-source_a.box.x,ref.y+64-source_a.box.y};
        const bool mirror=ref.dir==32;
        if(mirror){
            const auto west=native(shape,33);if(!west.reference)return false;
            auto mb=ref.poses[0].bounds();
            origin.x=(mb.x+mb.r+1)/2+1-((west.box.x+west.box.r+1)/2-64);
            origin.y=mb.b-(west.box.b-64);
        }
        const std::string prefix=std::string("walk03/party/")+party_name(ref.shape)+"/"+party_name(ref.shape)+"_"+direction_name(ref.dir);
        const auto layout=read_layout(prefix+"_layout.txt");
        int count=4,w=64,h=64;std::vector<Byte> pixels;
        bool external=false;
        if(palette_ok){
            if(file_exists(prefix+"_strip8.png")){
                count=8;external=read_png(prefix+"_strip8.png",count,pixels,w,h);
                if(!external)std::cout<<"WALK03: invalid 8-frame PNG "<<prefix<<"; trying 4-frame\n";
            }
            if(!external){count=4;external=read_png(prefix+"_strip4.png",count,pixels,w,h);}
        }
        if(!external){count=4;w=h=64;}
        for(int i=0;i<count;++i){
            const int base=i*4/count;
            const Native& n=base==0?source_a:base==2?source_b:source_s;
            Raster remapped;
            const Raster* old=&ref.poses[base];
            if(!bg){
                if(!match_native_pose(*old,palette,n.raster,si_palette,mirror,&remapped))return false;
                old=&remapped;
            }
            const Palette& output_pal=bg?palette:si_palette;
            Raster r=external?rgba_frame(pixels,w,h,count,i,*old,output_pal,bg?nullptr:&ref.poses[base],bg?nullptr:&palette):*old;
            Box b=r.bounds();if(!b.valid())return false;
            const int frame=ref.refdir|(base==0?1:base==2?2:0);
            Point o{origin.x+(w-64)/2+layout.origin.x-layout.body[i].x,origin.y+(h-64)/2+layout.origin.y-layout.body[i].y};
            auto a=attachment(frame,n.box,{64,64},b,o,mirror);
            a.shift.x+=layout.hand[i].x;a.shift.y+=layout.hand[i].y;
            if(!make_frame(c,i,r,o,a))return false;
        }
        c.count=count;
        std::cout<<(bg?"WALK03: BG party ":"WALK05: SI party ")<<party_name(ref.shape)<<" "<<direction_name(ref.dir)<<" "<<count<<" poses ("<<(external?"PNG":"reference")<<") shape "<<shape<<"\n";
        return true;
    }
    bool build_npc(Cycle& c,int shape,int dir){
        // The three live native frames are the authority. A fixed frame-count
        // minimum or 10-bit shape ID would reject valid extended/reflected art.
        const auto a=native(shape,dir|1),b=native(shape,dir|2),s=native(shape,dir);
        if(!a.reference||!b.reference||!s.reference)return false;
        // Human class/known Avatar is checked by the caller. Keep basic
        // bounds checks but use a silhouette fallback for weak head colors.
        for(const auto* n:{&a,&b,&s})if(n->box.h()<12||n->box.h()>70||n->box.w()>n->box.h()*1.6)return false;
        const auto ab=gait_alignment(a.raster,b.raster),as=gait_alignment(a.raster,s.raster);
        auto bias=passing_bias(dir);
        Point shifts[]={{0,0},{as.x+bias.x,as.y+bias.y},ab,{as.x+bias.x,as.y+bias.y}};
        for(int i=0;i<4;++i){
            const Native& n=i==0?a:i==2?b:s;
            int frame=dir|(i==0?1:i==2?2:0);
            Point shift=shifts[i],origin{64-shift.x,64-shift.y};
            if(!make_frame(c,i,n.raster,origin,{frame,shift,false}))return false;
        }
        c.count=4;return true;
    }
public:
    Render_pose get(int shape,int dir,double phase,bool bg,bool human,bool party_member){
        auto& r=runtime();
        if(shape<0||dir<0||dir>48||dir%16||phase<0)return {};
        auto& shapes=Shape_manager::get_instance()->get_shapes();
        // SI's blonde Avatar is 1028/1029; other skin/import IDs are
        // extended too. Ask the actual loaded shape file, not a 10-bit cap.
        if(!valid_shape(shape,shapes.get_num_shapes(),shapes.is_shape_imported(shape)))return {};
        if(!initialized||generation!=r.graphics_generation){
            generation=r.graphics_generation;initialized=true;cycles.clear();load_reference();
            si_palette_loaded=false;
        }
        if(!game_initialized||last_bg!=bg){
            game_initialized=true;last_bg=bg;cycles.clear();si_palette_loaded=false;
        }
        if(!bg&&!si_palette_loaded)load_si_palette();
        const auto k=key(shape,dir); // game switch clears the cache; no ID packing
        auto* reference=ShapeID(shape,dir|1).get_shape();
        if(!reference)return {};
        auto old=cycles.find(k);
        if(old==cycles.end()||old->second.reference!=reference){
            Cycle c;c.reference=reference;
            const auto it=refs.find(key(shape,dir));
            const Reference* party=bg?(it!=refs.end()?&it->second:nullptr):match_si(shape,dir);
            if(party){
                if(!build_party(c,*party,shape,bg)){
                    std::cout<<"WALK05: party reference mismatch/invalid PNG "<<shape<<"/"<<dir<<"; stock fallback\n";
                    c=Cycle{};c.reference=reference;
                }
            }
            // Cache the selected custom cycle independently of the automatic
            // NPC toggle. A custom match remains enabled with NPCs disabled.
            c.custom=c.count>0;
            c.can_auto=true;
            old=cycles.insert_or_assign(k,std::move(c)).first;
        }
        auto& cycle=old->second;
        if(!cycle.custom){
            if(!automatic_allowed(r.settings.npcs,party_member,human)||!cycle.can_auto)return {};
            if(!cycle.auto_attempted){
                cycle.auto_attempted=true;
                const bool ok=build_npc(cycle,shape,dir);
                if(party_member)std::cout<<"WALK07: "<<(bg?"BG":"SI")<<" party shape "<<shape<<"/"<<dir
                    <<(ok?" uses native synthesized cycle":" has no compatible cycle; stock fallback")<<"\n";
            }
        }
        return cycle.get(phase);
    }
};
inline Render_pose frame(int shape,int dir,double phase,bool bg,bool human,bool party_member){
    if(!runtime().settings.enabled)return {};
    static Assets assets;return assets.get(shape,dir,phase,bg,human,party_member);
}
}
#endif
