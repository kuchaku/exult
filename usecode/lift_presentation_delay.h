// Presentation-only cadence for scripted vehicle rise/descend.
// The script interpreter and time queue remain authoritative.
#ifndef EXULT_LIFT_PRESENTATION_DELAY_H
#define EXULT_LIFT_PRESENTATION_DELAY_H
#include "ucscriptop.h"
#include "presentation_clock.h"

namespace lift_presentation {
// The script has executed a lift and returned its next queue delay.
// A common carpet loop is [rise/descend, nop, repeat]. The nop occupies
// an entire additional game interval. Without it the visible lift
// reaches its destination halfway to the next lift and pauses.
// Recognize only simple explicit waits; never execute or mutate script
// instructions, predict arbitrary usecode or extend over an unknown wait.
template<class Read>
int duration(int next_delay, int standard_delay, int ip, int count, Read read) {
    const auto tick = [](unsigned ms) { return visual_step_duration(ms, 100); };
    if (next_delay <= 0 || standard_delay <= 0) return 0;
    // The next callback is rounded independently onto the logic heartbeat.
    int total = static_cast<int>(tick(static_cast<unsigned>(next_delay)));
    // Bound read-ahead: only short ordinary waits are part of lift cadence.
    for (int waits = 0; waits < 4 && ip >= 0 && ip < count; ++waits) {
        const auto op = read(ip);
        int next = ip + 1;
        int ms = standard_delay;
        if (op == Ucscript::delay_ticks) {
            if (next >= count) break;
            const auto multiplier = read(next++);
            if (multiplier <= 0 || multiplier > 4) break;
            ms *= static_cast<int>(multiplier);
        } else if (op != Ucscript::nop1 && op != Ucscript::nop2) {
            break;
        }
        // 'cont' would run the next instruction within this callback,
        // so this wait is not a separate interval before that instruction.
        if (next < count && read(next) == Ucscript::cont) break;
        total += static_cast<int>(tick(static_cast<unsigned>(ms)));
        ip = next;
    }
    return total;
}
}
#endif
