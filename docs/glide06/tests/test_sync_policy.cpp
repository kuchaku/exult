#include "sync_policy.h"
#include "visual_motion.h"
#include <cassert>
#include <cmath>
#include <iostream>
#include <cstdint>

int main() {
    assert(glide_sync_interval(0)==1);
    assert(glide_sync_interval(NAN)==1);
    assert(glide_sync_interval(50)==1);
    assert(glide_sync_interval(59.94)==1);
    assert(glide_sync_interval(60)==1);
    assert(glide_sync_interval(75)==1);
    assert(glide_sync_interval(119.88)==2);
    assert(glide_sync_interval(120)==2);
    assert(glide_sync_interval(144)==2);
    assert(glide_sync_interval(165)==2);
    assert(glide_sync_interval(180)==3);
    assert(glide_sync_interval(240)==4);
    // Simulate display-paced calls with no secondary cap. A bounded 10ms
    // game heartbeat must retain 100Hz and exact movement intervals at
    // each monitor rate, even when several logic ticks are due per frame.
    for (double monitor : {50., 59.94, 60., 75., 119.88, 120., 144., 165., 180., 240.}) {
        const double hz = monitor/glide_sync_interval(monitor);
        for (unsigned delay : {50u,200u,500u}) {
            Glide_logic_heartbeat game;
            unsigned ticks=0, moves=0;
            std::uint64_t last_tick=0;
            int logical_x=0;
            double previous=0;
            Visual_motion motion;
            auto nframes = static_cast<unsigned>(std::ceil(10*hz));
            for (unsigned n=0;n<=nframes;++n) {
                const std::uint64_t now=static_cast<std::uint64_t>(std::llround(n*1.e9/hz));
                const auto batch=game.take(now);
                assert(!batch.resynced && batch.count<=4);
                for (unsigned i=0;i<batch.count;++i) {
                    const auto ns=Glide_logic_heartbeat::tick_at(batch,i);
                    assert(ns <= now);
                    if (ticks) assert(ns==last_tick+10000000ULL);
                    last_tick=ns; ++ticks;
                    const auto ms=static_cast<std::uint32_t>(ns/1000000);
                    if(ms%delay==0) {
                        logical_x+=8; ++moves;
                        motion.retarget(-8,0,ms,delay);
                    }
                }
                const double rendered=logical_x+motion.exact_offset(static_cast<uint32_t>(now/1000000)).x;
                assert(rendered>=previous);
                previous=rendered;
            }
            assert(ticks>=1000 && ticks<=1004);
            // 50, 200, 500ms movement events are still precisely due
            // on that logical clock, regardless of the display divisor.
            assert(moves == last_tick/1000000/delay+1);
        }
        std::cout<<"PASS "<<monitor<<" Hz -> interval "<<glide_sync_interval(monitor)
                 <<" -> "<<hz<<" synchronized presents/s; 100 Hz logic and monotonic 2/5/20 Hz motion\n";
    }
    // Ordinary frames retain their phase; a modal click can complete much
    // later than the suspended outer frame. Test the production clamp.
    assert(glide_not_before(1000, 990) == 1000);
    assert(glide_not_before(1000, 14000) == 14000);
    assert(glide_not_before(1000, 1000) == 1000);
    assert(glide_not_before(0xfffffff0u, 10u) == 10u);
    assert(glide_not_before(10u, 0xfffffff0u) == 10u);
    std::cout << "PASS display timestamp cannot precede committed modal-return tick, including wrap\n";
    Glide_logic_heartbeat stalled;
    assert(stalled.take(1000000).count==1);
    const auto recovered=stalled.take(1000000000);
    assert(recovered.resynced && recovered.count==1);
    assert(stalled.next_deadline()==1010000000ULL);
    std::cout<<"PASS long stall skips backlog, not seconds of catch-up\n";
}
