#include "imagewin/visual_raster.h"
#include "visual_motion.h"
#include "presentation_clock.h"
#include <cassert>
#include <chrono>
#include <iostream>
#include <vector>
#include <algorithm>
int main(){
    constexpr int W=24,H=24,N=4;
    std::vector<unsigned char> raw(W*H+32, 231);
    Visual_raster r;
    r.begin(raw.data()+16,W,W,H,N,0,0);
    r.clear(0);
    TileRect clip(0,0,6,6);
    unsigned char tex[]={1,2,3,4};
    r.copy(tex,1,1,2,2,clip);
    auto at=[&](int x,int y){return raw[16+y*W+x];};
    assert(at(4,4)==1 && at(7,7)==1 && at(8,4)==2 && at(4,8)==3 && at(8,8)==4);
    r.clear(0); r.phase(.25,-.25); r.copy(tex,1,1,2,2,clip);
    assert(at(5,3)==1 && at(4,3)==0 && at(8,6)==1 && at(9,6)==2);
    r.clear(9); r.phase(-.5,-.5); r.copy(tex,0,0,2,2,clip);
    assert(at(0,0)==1 && at(2,0)==2 && at(0,2)==3 && at(2,2)==4);
    for(int i=0;i<16;i++){assert(raw[i]==231);assert(raw[16+W*H+i]==231);}
    Xform_palette xf; for(int i=0;i<256;++i) xf.colors[i]=255-i;
    r.clear(9);r.phase(0,0);unsigned char trans[]={0,250,11,250};
    r.copy(trans,0,0,2,2,clip,true,nullptr,250,250,&xf);
    assert(at(0,0)==9 && at(4,0)==246 && at(0,4)==11 && at(4,4)==246);
    std::cout<<"PASS: nearest indexed copy, exact 1/4 pixel phase, clipping/canaries, transparency and palette-table transforms\n";
    // Same accepted camera and actor step must leave avatar stationary, not
    // introduce the previous fractional whole-image wobble.
    Visual_motion cam, actor;
    cam.retarget(-8,0,0,200); actor.retarget(-8,0,0,200);
    for(int ms=0;ms<=200;++ms){
        auto a=actor.offset(ms), c=cam.offset(ms);
        auto ae=actor.exact_offset(ms), ce=cam.exact_offset(ms);
        double phase=c.x-ce.x+ae.x-a.x;
        assert((a.x-c.x)*N+std::lround(phase*N)==0);
    }
    std::cout<<"PASS: stationary foreground under a moving fractional camera\n";
    constexpr int GW=320,GH=200;
    std::vector<unsigned char> out(GW*GH*N*N), terrain(GW*GH,7), sprite(32*40,42);
    r.begin(out.data(),GW*N,GW*N,GH*N,N,0,0);
    const TileRect full(0,0,GW,GH);
    auto begin=std::chrono::steady_clock::now();
    for(int i=0;i<300;++i){
        r.phase((i%4)*.25,0);r.copy(terrain.data(),0,0,GW,GH,full);
        for(int j=0;j<50;++j){r.phase((j%4)*.25,(i%4)*.25);r.copy(sprite.data(),j*17%GW,j*11%GH,32,40,full);}
    }
    std::cout<<"Synthetic 320x200 4x raster plus 50 32x40 blits: "
        <<std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-begin).count()/300<<" ms/frame (host CPU only)\n";
}
