// WALK07: compatible native humanoid gait registration with a conservative
// silhouette fallback when exact indexed head matches are weak.
// SPDX-License-Identifier: GPL-2.0-or-later
#ifndef EXULT_WALK07_ALIGNMENT_H
#define EXULT_WALK07_ALIGNMENT_H
#include "walk03_pixels.h"
namespace walk03 {
// Color matching remains preferred for good matches. A weak palette/color
// score does NOT make an accepted native humanoid walking pose invalid.
inline Point gait_alignment(const Raster& a,const Raster& b) {
    auto exact=head_align(a,b);
    if(exact.score>=0.45)return exact.shift;
    const auto q=a.bounds(),t=b.bounds();
    if(!q.valid()||!t.valid())return {};
    // Compare the masks in the highest portion of the sprites. The limited
    // relative shift prevents low-confidence matches sliding a body far away.
    const int rows=std::max(3,std::min(7,std::min(q.h(),t.h())/4));
    const int qlast=std::min(q.b,q.y+rows-1),tlast=std::min(t.b,t.y+rows-1);
    const int center_x=std::clamp((q.x+q.r-t.x-t.r)/2,-3,3);
    const int center_y=std::clamp(q.y-t.y,-3,3);
    Point best{center_x,center_y};
    double best_score=-1;
    for(int dy=-3;dy<=3;++dy)for(int dx=-3;dx<=3;++dx){
        int overlap=0,total=0;
        const int left=std::min(q.x,t.x+dx),right=std::max(q.r,t.r+dx);
        const int top=std::min(q.y,t.y+dy),bottom=std::max(qlast,tlast+dy);
        for(int y=top;y<=bottom;++y)for(int x=left;x<=right;++x){
            const bool p=y>=q.y&&y<=qlast&&a.at(x,y)!=255;
            const bool r=y-dy>=t.y&&y-dy<=tlast&&b.at(x-dx,y-dy)!=255;
            overlap+=p&&r;total+=p||r;
        }
        const double score=total?double(overlap)/total:0;
        const int effort=std::abs(dx)+std::abs(dy);
        const int best_effort=std::abs(best.x)+std::abs(best.y);
        // Prefer modest shifts in ties, rather than a pose-dependent jump.
        if(score>best_score+1e-9||(std::abs(score-best_score)<1e-9&&effort<best_effort)){
            best={dx,dy};best_score=score;
        }
    }
    return best;
}
}
#endif
