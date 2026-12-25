#include "visual_motion.h"
#include "walk01_phase.h"
#include <cassert>
#include <cstdint>
#include <iostream>
int main(){
    Visual_motion m;
    assert(m.walk_half(100)==-1);
    m.retarget(-8,0,100,100);
    assert(m.walk_half(100)==0&&m.walk_half(149)==0);
    assert(m.walk_half(150)==1&&m.walk_half(199)==1&&m.walk_half(200)==-1);
    // Finalized duration comes from the actual callback.
    m.retarget(-8,0,201,100);assert(m.set_duration_at_start(201,200));
    assert(m.walk_half(300)==0&&m.walk_half(301)==1);
    auto old=m.offset(301);m.walk_half(330);assert(m.offset(301).x==old.x);
    m.reset();assert(m.walk_half(301)==-1);
    m.retarget(8,0,0xfffffff0u,40);assert(m.walk_half(3)==0&&m.walk_half(4)==1&&m.walk_half(24)==-1);
    const int stock[]={1,0,2,0};const int expected[]={0,1,2,3,0,1,2,3};
    for(int step=1;step<=4;++step)for(int half=0;half<2;++half)
        assert(walk01::pose_index(false,stock[step-1],step,half)==expected[(step-1)*2+half]);
    assert(walk01::pose_index(true,1,0,0)==0&&walk01::pose_index(true,2,0,1)==3);
    assert(walk01::pose_index(true,0,0,0)==-1&&walk01::pose_index(false,3,1,0)==-1);
    assert(walk01::pose_index(false,1,1,-1)==-1);
    std::cout<<"WALK01 phase tests PASS\n";
}
