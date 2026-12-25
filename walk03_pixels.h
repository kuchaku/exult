// WALK03: reusable, engine-independent raster/attachment helpers.
// SPDX-License-Identifier: GPL-2.0-or-later
#ifndef EXULT_WALK03_PIXELS_H
#define EXULT_WALK03_PIXELS_H
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <vector>
namespace walk03 {
using Byte=unsigned char;
struct Point{int x=0,y=0;};
struct Box{
    int x=0,y=0,r=-1,b=-1;
    bool valid()const{return r>=x&&b>=y;}
    int w()const{return valid()?r-x+1:0;}
    int h()const{return valid()?b-y+1:0;}
};
struct Raster{
    int w=0,h=0;
    std::vector<Byte> pixels;
    Raster()=default;
    Raster(int w_,int h_):w(w_),h(h_),pixels(static_cast<size_t>(w_)*h_,255){}
    Byte at(int x,int y)const{return x>=0&&x<w&&y>=0&&y<h?pixels[y*w+x]:255;}
    Box bounds()const{
        Box q{w,h,-1,-1};
        for(int y=0;y<h;++y)for(int x=0;x<w;++x)if(at(x,y)!=255){
            q.x=std::min(q.x,x);q.y=std::min(q.y,y);q.r=std::max(q.r,x);q.b=std::max(q.b,y);
        }
        return q;
    }
    std::vector<Byte> tight(Box q)const{
        std::vector<Byte> v;for(int y=q.y;y<=q.b;++y)
            v.insert(v.end(),pixels.begin()+y*w+q.x,pixels.begin()+y*w+q.r+1);
        return v;
    }
};
inline std::uint32_t fingerprint(const Raster& r,Box b){
    std::uint32_t h=2166136261u;
    for(int y=b.y;y<=b.b;++y)for(int x=b.x;x<=b.r;++x)h=(h^r.at(x,y))*16777619u;
    return h;
}
struct Attachment {
    int frame=-1; // native source pose, including reflection bits
    Point shift;  // v = (mirror?-native_x:native_x, native_y)+shift
    bool mirror=false;
};
// native and output are tight occupied boxes; origins refer to each canvas.
inline Attachment attachment(int frame,Box native,Point native_origin,Box output,Point output_origin,bool mirror){
    return {frame,{output.x-output_origin.x+(mirror?native.r-native_origin.x:-(native.x-native_origin.x)),
                   output.y-output_origin.y-(native.y-native_origin.y)},mirror};
}
// Existing Exult offset metadata is expressed as origin minus hand position.
// Reflection transposes both the actor and weapon axes before optional horizontal
// mirroring of the body. Mirror the HAND, not the weapon's grip vector.
inline Point weapon_position(int ax,int ay,int wx,int wy,bool reflected,Attachment a){
    if(reflected){std::swap(ax,ay);std::swap(wx,wy);}
    return {wx+(a.mirror?ax:-ax)+a.shift.x,wy-ay+a.shift.y};
}
inline Point passing_bias(int dir){
    if(dir==0)return {0,1}; // facing up: contact is higher
    if(dir==16)return {0,-1};
    if(dir==48)return {-1,-1};
    return {1,-1};
}
// Head registration on a native humanoid raster. Use the upper 35% of the
// contact silhouette, maximizing exact indexed matches, penalizing mismatches.
struct Alignment{Point shift;double score=0;};
inline Alignment head_align(const Raster& a,const Raster& b){
    const Box q=a.bounds(),t=b.bounds();if(!q.valid()||!t.valid())return {};
    const int top=std::min(q.b,q.y+std::max(5,std::min(10,q.h()/3)));
    Alignment best{{0,0},-1};
    for(int dy=-8;dy<=8;++dy)for(int dx=-8;dx<=8;++dx){
        int same=0,total=0;
        for(int y=q.y;y<=top;++y)for(int x=q.x;x<=q.r;++x){
            Byte ca=a.at(x,y);if(ca==255)continue;
            ++total;if(ca==b.at(x-dx,y-dy))++same;
        }
        const double score=total?double(same)/total:0;
        const int effort=std::abs(dx)+std::abs(dy),previous=std::abs(best.shift.x)+std::abs(best.shift.y);
        if(score>best.score+1e-9||(std::abs(score-best.score)<1e-9&&effort<previous))best={{dx,dy},score};
    }
    return best;
}
using Palette=std::array<Byte,768>;
inline bool color_equal(const Palette& pal,int idx,const Byte* rgb){
    return idx>=0&&idx<255&&pal[idx*3]==rgb[0]&&pal[idx*3+1]==rgb[1]&&pal[idx*3+2]==rgb[2];
}
inline Byte map_color(const Palette& pal,const Byte* rgba,Byte previous=255){
    if(rgba[3]<128)return 255;
    if(color_equal(pal,previous,rgba))return previous; // retain duplicate RGB index exactly
    for(int i=0;i<255;++i)if(color_equal(pal,i,rgba))return static_cast<Byte>(i);
    int best=0,dist=std::numeric_limits<int>::max();
    // New non-palette colors map to the ordinary palette, not animated/xform colors.
    for(int i=0;i<224;++i){
        int r=int(rgba[0])-pal[i*3],g=int(rgba[1])-pal[i*3+1],b=int(rgba[2])-pal[i*3+2];
        int d=r*r+g*g+b*b;if(d<dist){dist=d;best=i;}
    }
    return static_cast<Byte>(best);
}
}
#endif
