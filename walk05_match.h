// WALK05: compare exact visible pixels independent of shape ID or palette index.
// SPDX-License-Identifier: GPL-2.0-or-later
#ifndef EXULT_WALK05_MATCH_H
#define EXULT_WALK05_MATCH_H
#include "walk03_pixels.h"
namespace walk03 {
// Exult's native base palette is VGA 6-bit RGB, either single or interleaved
// with the secondary palette. Never sample the changing screen/light palette.
inline bool base_palette(const Byte* raw,size_t len,Palette& out) {
    if(!raw || (len!=768 && len!=1536))return false;
    Palette result{};
    const size_t stride=len==768?1:2;
    for(size_t i=0;i<result.size();++i){
        if(raw[i*stride]>63)return false;
        result[i]=raw[i*stride]*4;
    }
    out=result;return true;
}
// Compare tight rectangles, ignoring padding: exact index identity OR exact RGB.
// Index identity also handles a shared sprite with game-specific palette colors.
// On success, optionally return the reference pose at its original aligned
// coordinates, with the native game's exact per-pixel palette indices.
// This preserves duplicate RGB entries and never changes the silhouette.
inline bool match_native_pose(const Raster& reference,const Palette& reference_pal,
                              const Raster& native,const Palette& native_pal,
                              bool mirror,Raster* indexed=nullptr){
    const Box a=reference.bounds(),b=native.bounds();
    if(!a.valid()||!b.valid()||a.w()!=b.w()||a.h()!=b.h())return false;
    bool same_indices=true,same_rgb=true;
    Raster result;
    if(indexed)result=Raster(reference.w,reference.h);
    for(int y=0;y<a.h();++y)for(int x=0;x<a.w();++x){
        Byte old=reference.at(a.x+x,a.y+y);
        Byte now=native.at(mirror?b.r-x:b.x+x,b.y+y);
        if((old==255)!=(now==255))return false;
        if(old!=255){
            if(old!=now)same_indices=false;
            for(int c=0;c<3;++c)if(reference_pal[old*3+c]!=native_pal[now*3+c])same_rgb=false;
            if(!same_indices&&!same_rgb)return false;
        }
        if(indexed)result.pixels[(a.y+y)*result.w+a.x+x]=now;
    }
    if(indexed)*indexed=std::move(result);
    return true;
}
}
#endif
