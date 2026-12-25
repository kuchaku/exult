#include "walk07_alignment.h"
#include <cassert>
#include <fstream>
#include <iostream>
#include <vector>
using namespace walk03;
int main(int argc,char** argv){
    assert(argc==2);
    std::ifstream f(std::string(argv[1])+"/reference.dat",std::ios::binary);
    char h[10];f.read(h,10);assert(f.gcount()==10&&h[8]==44);
    int cases=0,weak=0;bool down=false;
    for(int j=0;j<44;++j){
        Byte meta[12];f.read(reinterpret_cast<char*>(meta),12);assert(f.gcount()==12);
        const int shape=meta[0]|meta[1]<<8,dir=meta[2];
        std::array<Raster,4> poses;
        for(auto& p:poses){p=Raster(64,64);f.read(reinterpret_cast<char*>(p.pixels.data()),4096);assert(f.gcount()==4096);}
        for(int i:{1,2}){
            auto old=head_align(poses[0],poses[i]);
            auto registered=gait_alignment(poses[0],poses[i]);
            if(old.score<0.45){
                ++weak;assert(std::abs(registered.x)<=3&&std::abs(registered.y)<=3);
            }else assert(registered.x==old.shift.x&&registered.y==old.shift.y);
            if(shape==721&&dir==16){
                // Actual supplied reference: both scores failed WALK06's gate.
                assert(old.score<0.45);
                down=true;
                std::cout<<"Blond Avatar down pose "<<i<<": old score "<<old.score<<", new alignment "<<registered.x<<","<<registered.y<<"\n";
            }
            ++cases;
        }
    }
    assert(down&&weak>0);
    // Same head silhouette but completely different colors: registration
    // still works and is based on geometry rather than an arbitrary threshold.
    Raster a(32,32),b(32,32);
    for(int y=8;y<15;++y)for(int x=10;x<15;++x){
        a.pixels[y*32+x]=20;b.pixels[(y+1)*32+x+2]=40;
    }
    auto p=gait_alignment(a,b);assert(p.x==-2&&p.y==-1);
    std::cout<<"PASS "<<cases<<" real reference alignments ("<<weak<<" weak matches recovered); changed colors and bounded silhouette fallback\n";
}
