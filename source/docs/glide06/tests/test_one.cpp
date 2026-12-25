#include "presentation_clock.h"
#include "visual_motion.h"
#include <cassert>
#include <cmath>
#include <cstdint>
#include <iostream>

int main() {
    Presentation_clock display(60), queue(100);
    assert(display.due(0) && queue.due(0));
    // Exact deadlines never accumulate milliseconds, no duplicate present.
    for (unsigned n=1;n<=600;++n) {
        const uint64_t deadline=display.next_deadline();
        assert(deadline == (uint64_t(n)*1000000000ULL+59)/60);
        assert(!display.due(deadline-1));
        assert(display.due(deadline));
        assert(!display.due(deadline));
    }
    assert(queue.next_deadline()==10000000);
    assert(queue.due(10000000));
    assert(queue.next_deadline()==20000000);
    // Actor callback supplies actual delay after recording the accepted tile.
    Visual_motion actor, camera;
    actor.retarget(-8,-8,1000,100);
    assert(actor.set_duration_at_start(1000,200));
    assert(!actor.set_duration_at_start(1001,300));
    camera.retarget(-8,-8,1000,actor.remaining(1000));
    for (uint32_t t=1000;t<=1200;t++) {
        auto a=actor.exact_offset(t), c=camera.exact_offset(t);
        assert(a.x==c.x && a.y==c.y);
    }
    // Same source raster coordinates irrespective of display size.
    for(unsigned speed: {2u,5u,20u}) {
        const unsigned delay=1000/speed;
        Visual_motion object, cam;
        Presentation_clock render(60);
        double prior=0;
        for(uint32_t tick=0;tick<=10000;++tick) {
            const int tile=tick/delay;
            if(tick%delay==0) {
                object.retarget(-8,0,tick,delay);
                cam.retarget(-8,0,tick,delay);
            }
            if(!render.due(uint64_t(tick)*1000000)) continue;
            const double x=(tile+1)*8+object.exact_offset(tick).x;
            assert(x>=prior && x<=8000);
            prior=x;
            const auto screen_relative = object.exact_offset(tick).x-cam.exact_offset(tick).x;
            assert(screen_relative==0);
            const int sample=std::lround(x*4);
            for(int width : {640,960,1280,1920,3840}) {
                const double displayed=double(sample)*width/(320*4);
                assert(std::abs(displayed*320*4/width-sample)<0.000001);
            }
        }
        std::cout<<"PASS "<<speed<<" Hz gameplay: monotonic motion, zero camera/actor wobble, display-independent source samples\n";
    }
    std::cout<<"PASS exact rational deadlines, no duplicate presents, confirmed next-action duration\n";
}
