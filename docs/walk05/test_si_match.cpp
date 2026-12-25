#include "walk05_match.h"
#include <cassert>
#include <fstream>
#include <iostream>
#include <algorithm>
using namespace walk03;
int main(int argc,char** argv){
    assert(argc==2);
    std::string folder=argv[1];
    Palette bg{},si{};
    std::ifstream pal(folder+"/palette.rgb",std::ios::binary);
    pal.read(reinterpret_cast<char*>(bg.data()),768);
    assert(pal.gcount()==768);
    // Exact VGA conversion, including double/interleaved palette.
    std::array<Byte,1536> raw{};
    for(size_t i=0;i<768;++i){ assert(bg[i]%4==0);raw[2*i]=bg[i]/4;raw[2*i+1]=63; }
    assert(base_palette(raw.data(),raw.size(),si)&&si==bg);
    assert(!base_palette(raw.data(),767,si));
    std::array<Byte,768> single{};
    for(size_t i=0;i<768;++i)single[i]=bg[i]/4;
    assert(base_palette(single.data(),single.size(),si)&&si==bg);
    single[0]=64;assert(!base_palette(single.data(),single.size(),si));
    // Permute all opaque indices (simulate a different native palette).
    auto remap=[](Byte v)->Byte{return v==255?255:static_cast<Byte>((v+17)%255);};
    for(int i=0;i<255;++i)for(int c=0;c<3;++c)si[3*remap(i)+c]=bg[3*i+c];
    std::ifstream file(folder+"/reference.dat",std::ios::binary);
    char header[10];file.read(header,10);assert(file.gcount()==10&&header[8]==44);
    int checked=0;
    for(int j=0;j<44;++j){
        Byte meta[12];file.read(reinterpret_cast<char*>(meta),12);assert(file.gcount()==12);
        bool mirror=meta[2]==32;
        for(int i=0;i<4;++i){
            Raster ref(64,64);
            file.read(reinterpret_cast<char*>(ref.pixels.data()),4096);assert(file.gcount()==4096);
            auto b=ref.bounds();assert(b.valid());
            Raster native(128,128),same_idx(128,128);
            for(int y=0;y<b.h();++y)for(int x=0;x<b.w();++x){
                auto v=ref.at(b.x+x,b.y+y);
                int nx=40+(mirror?b.w()-1-x:x),ny=45+y;
                native.pixels[ny*128+nx]=remap(v);
                same_idx.pixels[ny*128+nx]=v;
            }
            Raster mapped;
            assert(match_native_pose(ref,bg,native,si,mirror,&mapped));
            assert(mapped.w==64&&mapped.h==64);
            for(size_t k=0;k<ref.pixels.size();++k)assert(mapped.pixels[k]==remap(ref.pixels[k]));
            // Same indexed sprite still qualifies when its palette has changed.
            assert(match_native_pose(ref,bg,same_idx,si,mirror,&mapped)&&mapped.pixels==ref.pixels);
            // Alter one actual pixel (remove it or alter its silhouette).
            auto bad=native;
            auto found=std::find_if(bad.pixels.begin(),bad.pixels.end(),[](Byte v){return v!=255;});
            assert(found!=bad.pixels.end());*found=255;
            assert(!match_native_pose(ref,bg,bad,si,mirror));
            ++checked;
        }
    }
    assert(file.peek()==std::char_traits<char>::eof());
    std::cout<<"PASS "<<checked<<" provided reference poses: reindexed palette, same indices with different palette, mirroring, padding, changed-pixel rejection; single/double VGA palette parsing\n";
}
