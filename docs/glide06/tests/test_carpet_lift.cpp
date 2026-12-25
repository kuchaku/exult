#include "lift_presentation_delay.h"
#include "visual_motion.h"
#include <array>
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

static int cadence(int base, int after, std::vector<int> ops) {
    return lift_presentation::duration(after, base, 0, static_cast<int>(ops.size()),
        [&](int i){ return ops.at(i); });
}

int main() {
    using namespace Ucscript;
    int samples=0;
    for (int base : {50, 100, 125, 200, 500}) {
        const int tick=static_cast<int>(visual_step_duration(base,100));
        // Consecutive lift operations use one interval; a NOP doubles it.
        assert(cadence(base,base,{rise})==tick);
        assert(cadence(base,base,{nop1, repeat,-2,10})==2*tick);
        assert(cadence(base,base,{nop2, repeat,-2,10})==2*tick);
        assert(cadence(base,base,{delay_ticks,2,descend})==tick+static_cast<int>(visual_step_duration(2*base,100)));
        assert(cadence(base,base,{nop1,cont,rise})==tick);
        assert(cadence(base,base,{wait_while_near,3})==tick);
        assert(cadence(base,base,{delay_ticks})==tick);
        assert(cadence(base,base,{delay_ticks,255})==tick);
        assert(cadence(base,0,{nop1})==0);
        // Model the production code: each actual lift records a 4px
        // projected displacement, then the common script delay finalizes
        // the segment for the vehicle and every passenger at the same tick.
        std::array<Visual_motion,9> motion;
        for (int dir : {1,-1}) {
            const int duration=cadence(base,base,{nop1,repeat,-2,10});
            for (auto& m : motion) m.reset();
            int z=dir>0 ? 0 : 10;
            unsigned now=1000;
            double prev=-4.0*z;
            for (int step=0;step<10;++step) {
                z+=dir;
                for (auto& m : motion) {
                    m.retarget(4*dir,4*dir,now,tick);
                    assert(m.set_duration_at_start(now,duration));
                }
                const auto first=motion[0].exact_offset(now);
                assert(std::abs(-4.0*z + first.x - prev)<0.0001);
                for (int elapsed=0;elapsed<=duration;++elapsed) {
                    const auto p=motion[0].exact_offset(now+elapsed);
                    double world=-4.0*z+p.x;
                    double expected=-4.0*(z-dir)-4.0*dir*elapsed/duration;
                    assert(std::abs(world-expected)<0.0001);
                    assert(p.x==p.y);
                    for (auto& m : motion) {
                        auto q=m.exact_offset(now+elapsed);
                        assert(q.x==p.x && q.y==p.y);
                    }
                    ++samples;
                }
                prev=-4.0*z;
                now+=duration;
            }
            assert(z==(dir>0?10:0));
            for (auto& m : motion) assert(!m.active(now));
        }
    }
    std::cout<<"PASS: script cadence, separate 10ms heartbeat rounding, ten lifts and ten descents with nine synchronized segment samples, no mid-step stop, "<<samples<<" samples; invalid and conditional waits ignored.\n";
}
