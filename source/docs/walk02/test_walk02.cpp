// Test the real Visual_motion class, using source-derived Exult game delays.
#include "visual_motion.h"
#include "presentation_clock.h"
#include <cassert>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>
#include <limits>

static void run_rate(int fps, int factor, int dx, int dy, int batch) {
    const unsigned delay = visual_step_duration(200*(1000/fps)/factor,100);
    const unsigned start = 100;
    const unsigned n = 1200;
    Visual_motion m;
    int prev=-1, transitions=0, last_tick=-1000;
    const double speed = std::hypot(dx,dy)*batch*1000.0/delay;
    const double rate=std::min(speed/walk02::pixels_per_pose,1000.0/walk02::minimum_pose_ms);
    int frame=0;
    unsigned presented=start;
    for (unsigned i=0;i<n;++i) {
        unsigned t=start+i*delay;
        for(int j=0;j<batch;++j) m.retarget(dx,dy,t,delay); // same-tick batch
        assert(m.set_duration_at_start(t,delay));
        for (;presented<t+delay;presented=start+(++frame*1000u/60u)) {
            const int p=m.walk_pose(presented);
            assert(p>=0&&p<=3);
            const auto o=m.exact_offset(presented);
            const auto s=(double)(t+delay-presented)/delay;
            assert(std::abs(o.x-dx*batch*s)<0.00003);
            assert(std::abs(o.y-dy*batch*s)<0.00003);
            if (prev!=-1&&p!=prev) {
                assert(p==((prev+1)&3)); // no skips/reversals at 60 Hz
                assert((int)presented-last_tick>=83); // refresh quantization
                ++transitions;
                last_tick=presented;
            }
            if (prev==-1) last_tick=presented;
            prev=p;
            assert(m.walk_pose(presented)==p); // read-only, repeat draw
        }
    }
    double actual=transitions/(n*delay/1000.0);
    assert(std::abs(actual-rate)<0.1);
    if(dx==-8 && dy==0 && batch==1)
        std::cout<<std::setw(3)<<fps<<" "<<std::setw(6)<<factor<<" "<<std::setw(4)<<delay<<" "
                 <<std::setw(8)<<speed<<" "<<std::setw(8)<<2000.0/delay<<" "<<std::setw(8)<<actual<<"\n";
    assert(m.walk_pose(start+n*delay+100)==-1);
    m.reset();assert(m.walk_pose(start+n*delay+100)==-1);
}
int main(){
    std::cout<<std::fixed<<std::setprecision(2)<<"fps factor  ms   px/sec   WALK01   WALK02\n";
    for(int fps:{2,4,5,6,8,10,15,20})for(int factor:{100,200,400})
        for(int batch:{1,2})for(int dy:{0,-8})run_rate(fps,factor,-8,dy,batch);

    Visual_motion m;
    assert(m.walk_pose(0)==-1);
    m.retarget(-8,0,100,200);
    assert(m.walk_pose(100)==0&&m.walk_pose(299)==0);
    assert(m.walk_pose(300)==1);
    m.retarget(-8,0,300,200);
    assert(m.walk_pose(300)==1&&m.walk_pose(499)==1);
    // Early same-direction retarget: only 4 pixels were covered.
    m.reset(); m.retarget(-8,0,100,200);
    assert(m.walk_pose(200)==0);
    m.retarget(-8,0,200,300); // residual 4 plus 8 = 12, .5 + 1.5 poses
    assert(m.walk_pose(200)==0&&m.walk_pose(300)==1&&m.walk_pose(499)==1);
    assert(m.walk_pose(500)==2);
    // Same-tick commits and actual final callback delay.
    m.reset();m.retarget(-8,0,100,20);m.retarget(-8,0,100,20);
    assert(m.set_duration_at_start(100,200));
    assert(m.walk_pose(199)==0&&m.walk_pose(200)==1);
    // Turn: phase continues, distance is Euclidean, no camera involvement.
    m.retarget(0,-8,200,200);
    assert(m.walk_pose(200)==1&&m.walk_pose(399)==2);
    // A complete reversal before arrival may cancel all remaining displacement.
    m.reset();m.retarget(-8,0,100,100);m.retarget(8,0,100,100);
    assert(m.walk_pose(100)==-1);
    // Wrap and snap.
    m.reset();m.retarget(-8,0,0xfffffff0u,100);
    assert(m.walk_pose(5)==0&&m.walk_pose(84)==1);
    m.reset();assert(m.walk_pose(84)==-1);
    // Eligibility: stationary/non-walk stock frames preserve original rendering.
    assert(walk02::eligible(true,1,0)&&walk02::eligible(true,2,0));
    assert(!walk02::eligible(true,0,0)&&!walk02::eligible(true,3,0));
    assert(walk02::eligible(false,0,2)&&!walk02::eligible(false,0,0));
    std::cout<<"PASS: 96 cadence cases, exact displacement, 60 Hz pose ordering, early retarget, batch, turn, cancellation, wrap, snap, eligibility.\n";
}
