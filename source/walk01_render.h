// WALK01: read-only visual frames; the simulation never receives replacement frame IDs.
// SPDX-License-Identifier: GPL-2.0-or-later
#ifndef EXULT_WALK01_RENDER_H
#define EXULT_WALK01_RENDER_H
#include "walk01_phase.h"
#include "shapeid.h"
#include "vgafile.h"
#include "ibuf8.h"
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <vector>

namespace walk01 {
using Byte=unsigned char;
struct Box {int x=64,y=64,r=-1,b=-1;};
inline Box bounds(const Byte* data,int w,int h,int pitch) {
    Box b{w,h,-1,-1};
    for(int y=0;y<h;++y) for(int x=0;x<w;++x) if(data[y*pitch+x]!=255) {
        b.x=std::min(x,b.x); b.y=std::min(y,b.y); b.r=std::max(x,b.r); b.b=std::max(y,b.b);
    }
    return b;
}
inline std::uint32_t hash(const Byte* data,int pitch,Box b) {
    std::uint32_t h=2166136261u;
    for(int y=b.y;y<=b.b;++y) for(int x=b.x;x<=b.r;++x) h=(h^data[y*pitch+x])*16777619u;
    return h;
}
struct Cycle {
    int shape=0,dir=0,refdir=0,x=0,y=0,w=0,h=0;
    std::uint32_t fingerprint=0;
    std::array<std::array<Byte,4096>,4> pixels{};
    std::array<std::unique_ptr<Shape_frame>,4> frames{};
    const Shape_frame* reference=nullptr;
    bool attempted=false;
};
class Pack {
    std::map<int,Cycle> entries;
    static int key(int shape,int dir){return shape*64+dir;}
public:
    Pack(){
        std::ifstream f("walk01.dat",std::ios::binary);
        if(!f){std::cout<<"WALK01: no walk01.dat; stock presentation\n";return;}
        std::array<Byte,10> hdr{};
        if(!f.read(reinterpret_cast<char*>(hdr.data()),hdr.size()) ||
            std::string(reinterpret_cast<char*>(hdr.data()),8)!=std::string("WALK01\0\1",8) ||
            hdr[8]!=44 || hdr[9]!=0) return;
        for(int i=0;i<44;++i) {
            std::array<Byte,12> r{};
            if(!f.read(reinterpret_cast<char*>(r.data()),r.size())){entries.clear();return;}
            Cycle c;
            c.shape=r[0]|(r[1]<<8); c.dir=r[2];c.refdir=r[3];c.x=r[4];c.y=r[5];c.w=r[6];c.h=r[7];
            c.fingerprint=std::uint32_t(r[8])|(std::uint32_t(r[9])<<8)|(std::uint32_t(r[10])<<16)|(std::uint32_t(r[11])<<24);
            if(c.shape>1023 || c.dir>48 || c.dir%16 || c.refdir>48 || c.refdir%16 ||
                c.w<1 || c.h<1 || c.x+c.w>64 || c.y+c.h>64){entries.clear();return;}
            for(auto& frame:c.pixels) if(!f.read(reinterpret_cast<char*>(frame.data()),frame.size())){entries.clear();return;}
            if(!entries.emplace(key(c.shape,c.dir),std::move(c)).second){entries.clear();return;}
        }
        if(f.peek()!=std::char_traits<char>::eof()){entries.clear();return;}
        std::cout<<"WALK01: loaded "<<entries.size()<<" private visual cycles\n";
    }
    Shape_frame* frame(int shape,int dir,int pose) {
        auto it=entries.find(key(shape,dir));
        if(it==entries.end()||pose<0||pose>3)return nullptr;
        auto& c=it->second;
        auto* ref=ShapeID(shape,c.refdir|1).get_shape();
        if(!ref||!ref->is_rle())return nullptr;
        if(!c.attempted||c.reference!=ref) {
            c.attempted=true;c.reference=ref;for(auto& p:c.frames)p.reset();
            Image_buffer8 target(128,128);target.fill8(255);
            ref->paint_rle(&target,64,64);
            const auto b=bounds(target.get_bits(),128,128,target.get_line_width());
            if(b.r-b.x+1!=c.w||b.b-b.y+1!=c.h||hash(target.get_bits(),target.get_line_width(),b)!=c.fingerprint) {
                std::cout<<"WALK01: native shape mismatch, stock fallback "<<shape<<"/"<<dir<<"\n";return nullptr;
            }
            // Find the original export's logical origin from the actual RLE, not a guessed 64x64 pivot.
            int ox=c.x+64-b.x,oy=c.y+64-b.y;
            if (dir==32) {
                // V3 intentionally mirrors east horizontally; the native west sprite
                // is diagonally reflected. Register the mirrored contact to native
                // west's footprint, not the opposite side of the world tile.
                auto* west=ShapeID(shape,33).get_shape();
                if(!west || !west->is_rle()) return nullptr;
                target.fill8(255);west->paint_rle(&target,64,64);
                const auto wb=bounds(target.get_bits(),128,128,target.get_line_width());
                const auto mb=bounds(c.pixels[0].data(),64,64,64);
                if(wb.r<wb.x||mb.r<mb.x)return nullptr;
                ox=(mb.x+mb.r+1)/2+1-((wb.x+wb.r+1)/2-64);
                oy=mb.b-(wb.b-64);
            }
            for(int i=0;i<4;++i) {
                const auto& pix=c.pixels[i];const auto q=bounds(pix.data(),64,64,64);
                if(q.r<q.x||q.b<q.y){for(auto& p:c.frames)p.reset();return nullptr;}
                const int w=q.r-q.x+1,h=q.b-q.y+1;
                std::vector<Byte> tight;
                for(int y=q.y;y<=q.b;++y)tight.insert(tight.end(),pix.begin()+y*64+q.x,pix.begin()+y*64+q.r+1);
                c.frames[i]=std::make_unique<Shape_frame>(tight.data(),w,h,ox-q.x,oy-q.y,true);
            }
            std::cout<<"WALK01: validated "<<shape<<"/"<<dir<<"\n";
        }
        return c.frames[pose].get();
    }
};
inline Shape_frame* frame(int shape,int dir,int pose) {
    static Pack pack;
    return pack.frame(shape,dir,pose);
}
}
#endif
