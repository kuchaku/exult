#ifndef EXULT_MANUAL_WALK_TIMING_H
#define EXULT_MANUAL_WALK_TIMING_H

namespace Manual_walk_timing {
// A normal outstanding step can be scheduled at either the old or the
// newly requested speed. Allow one fixed 10 ms logic quantum of slack.
// A missed/absent callback (-1) is not an excessively delayed callback.
constexpr bool stale_callback(long remaining, int requested, int previous) {
    return requested > 0 &&
           remaining > static_cast<long>(previous > requested ? previous : requested) + 10;
}
}
#endif
