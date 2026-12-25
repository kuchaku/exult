// Host regression checks of the real cadence, settings and pixel/hand helpers.
#include "walk03_config.h"
#include "walk03_pixels.h"
#include "visual_motion.h"
#include "presentation_clock.h"
#include <cassert>
#include <cmath>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <chrono>

using namespace walk03;
static bool near(double a,double b){return std::abs(a-b)<1e-8;}
int main(int argc,char** argv){
    Settings defaults,parsed;assert(parse(serialize(defaults),parsed));
    assert(parsed.enabled&&parsed.npcs);
    for(int f:game_rates)for(int b=0;b<3;++b){
        auto d=visual_step_duration(200*(1000/f)/speed_factors[b],100);
        assert(movement_band(1000/f,d)==b);
        assert(near(rate_scale(parsed,1000/f,d),1.0));
    }
    assert(!parse("enabled=0\n",parsed)&&parsed.enabled);
    parsed.enabled=false;parsed.npcs=false;parsed.reload=9;parsed.rates[4][1]=5;
    assert(parse(serialize(parsed),defaults)&&!defaults.enabled&&!defaults.npcs&&defaults.reload==9);
    assert(near(rate_scale(defaults,125,130),0.65));
    std::cout<<"PASS: settings round trip, complete-file validation, all 24 default bands, custom rates, toggles.\n";
    {
        const auto old=std::filesystem::current_path();
        const auto tmp=std::filesystem::temp_directory_path()/("walk03-test-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
        std::filesystem::create_directories(tmp/"walk03");std::filesystem::current_path(tmp);
        Runtime r;{std::ofstream f("walk03/settings.ini");f<<serialize(defaults);}
        assert(r.poll(100)&&!r.settings.enabled&&r.graphics_generation==1);
        {std::ofstream f("walk03/settings.ini");f<<"enabled=1\n";}
        assert(!r.poll(400)&&!r.settings.enabled);
        Settings next;next.reload=10;{std::ofstream f("walk03/settings.ini");f<<serialize(next);}
        assert(!r.poll(401));assert(r.poll(700)&&r.settings.enabled&&r.graphics_generation==2);
        std::filesystem::current_path(old);std::filesystem::remove_all(tmp);
        std::cout<<"PASS: live config reload, master toggle, graphics revision and malformed-file fallback.\n";
    }
    // The actual Visual_motion class: transport never gets a walk phase;
    // accepted actor steps do, including no-action formation movement.
    Visual_motion m;
    m.retarget(-8,0,100,130,rate_scale(defaults,125,130));
    assert(m.walk_phase(100)<0);
    m.mark_walk(100);
    assert(near(m.walk_phase(100),0)&&near(m.walk_phase(200),0.5));
    double p=m.walk_phase(230);
    m.retarget(-8,0,230,130,1.0);m.mark_walk(230);
    assert(near(m.walk_phase(230),p));
    m.retarget(-8,0,300,130); // e.g. barge cargo: clears step classification.
    assert(m.walk_phase(310)<0&&m.offset(310).x!=0);
    m.reset();assert(m.walk_phase(310)<0);
    m.retarget(-8,0,400,100);m.mark_walk(400);
    assert(m.walk_phase(511)<0);
    // 8 frames sample the same phase instead of doubling stride velocity.
    assert(int(m.walk_phase(450)*2)==1);
    std::cout<<"PASS: actual accepted-walk flag, transport exclusion, phase continuity, stationary fallback, 8-frame subdivision.\n";
    // Native hand lies at (-ax,-ay), weapon grip at (-wx,-wy).
    // Translation follows body exactly; left horizontal mirror transforms hand
    // position but not the weapon grip.
    Box n{50,40,58,59},q{20,25,28,44};Point no{64,64},oo{38,47};
    auto a=attachment(17,n,no,q,oo,false);
    assert(a.frame==17&&a.shift.x==-4&&a.shift.y==2);
    auto p1=weapon_position(7,9,3,4,false,a);
    assert(p1.x==3-7-4&&p1.y==4-9+2);
    auto mirrored=attachment(49,n,no,q,oo,true);
    auto p2=weapon_position(7,9,3,4,true,mirrored);
    // reflected source hand=(-9,-7), output transform flips x, adds shift.
    assert(p2.x==4+9+mirrored.shift.x&&p2.y==3-7+mirrored.shift.y);
    auto stock=weapon_position(7,9,3,4,true,{49,{0,0},false});
    assert(stock.x==4-9&&stock.y==3-7);
    for(int dir:{0,16,32,48}){
        auto b=passing_bias(dir);
        assert(b.y==(dir==0?1:-1));
        assert(b.x==(dir==32?1:dir==48?-1:0));
    }
    Raster r(128,128),s(128,128);
    for(int y=35;y<61;++y)for(int x=47;x<56;++x){
        const Byte c=Byte(10+(x-47)*3+(y-35)*5);
        r.pixels[y*128+x]=c;s.pixels[(y+3)*128+x-2]=c;
    }
    auto align=head_align(r,s);assert(align.shift.x==2&&align.shift.y==-3&&align.score==1);
    std::cout<<"PASS: contact/standing anchor geometry, reflected/mirrored weapon grips, directional passing bias, native NPC head registration.\n";
    // Real user-provided artwork, decoded via Pillow in the harness. Verify exact
    // indexed palette mapping even with duplicate RGBs and special indices.
    if(argc==3){
        std::ifstream pal(std::string(argv[1])+"/palette.rgb",std::ios::binary);
        Palette colors{};assert(pal.read(reinterpret_cast<char*>(colors.data()),768));
        std::ifstream in(argv[2],std::ios::binary);
        unsigned frames=0;std::array<Byte,5> px{};
        while(in.read(reinterpret_cast<char*>(px.data()),5)){
            assert(map_color(colors,px.data(),px[4])==px[4]);++frames;
        }
        assert(frames==44u*4u*64u*64u);
        std::cout<<"PASS: "<<frames<<" V3 pixels retain exact source palette indices.\n";
    }
    // Synthetic padding invariance: origin moves by the same amount as pixels.
    Box padded{q.x+10,q.y+7,q.r+10,q.b+7};Point po{oo.x+10,oo.y+7};
    auto pad=attachment(17,n,no,padded,po,false);
    assert(pad.shift.x==a.shift.x&&pad.shift.y==a.shift.y);
    std::cout<<"PASS: centered cell padding preserves weapon placement.\n";
}
