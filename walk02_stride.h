// WALK02: presentation-only gait derived from the existing visual displacement.
// SPDX-License-Identifier: GPL-2.0-or-later
#ifndef EXULT_WALK02_STRIDE_H
#define EXULT_WALK02_STRIDE_H
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace walk02 {
constexpr double pixels_per_pose = 8.0;
constexpr double minimum_pose_ms = 100.0;
constexpr std::uint32_t heartbeat_grace_ms = 10;

// The segment moves a straight line from its residual offset to zero.
// Use exact, unrounded screen-space distance rather than callbacks or tiles.
// At running speeds increase stride length as necessary to limit pose cadence.
inline double segment_poses(double dx, double dy, std::uint32_t duration) {
    return std::min(std::hypot(dx,dy)/pixels_per_pose, duration/minimum_pose_ms);
}

class Stride {
    double base = 0.0;     // completed poses modulo one four-pose cycle
    double distance = 0.0; // current segment's Euclidean displacement, in pixels
    double span = 0.0;     // total pose advance across current segment
public:
    void reset() { base = distance = span = 0.0; }
    double phase(std::uint32_t elapsed, std::uint32_t duration) const {
        return base + (duration ? span * std::min(elapsed,duration)/duration : 0.0);
    }
    void retarget(std::uint32_t elapsed, std::uint32_t old_duration,
                  double dx, double dy, std::uint32_t new_duration, double scale=1.0) {
        // Fold only movement actually presented up to the retarget.
        // A new destination (even multiple moves in one tick) cannot jump phase.
        base = std::fmod(phase(elapsed,old_duration),4.0);
        distance = std::hypot(dx,dy);
        finalize(new_duration,scale);
    }
    void finalize(std::uint32_t duration,double scale=1.0) {
        span = std::min(std::min(distance/pixels_per_pose,duration/minimum_pose_ms)*scale,duration/50.0);
    }
    double visual_phase(std::uint32_t elapsed, std::uint32_t duration) const {
        if (!duration || distance == 0.0 ||
            (elapsed >= duration && elapsed-duration > heartbeat_grace_ms))
            return -1;
        return std::fmod(phase(elapsed,duration)+1e-10,4.0);
    }
    int pose(std::uint32_t elapsed, std::uint32_t duration) const {
        const double p=visual_phase(elapsed,duration);return p<0?-1:static_cast<int>(p);
    }
};

// The original frame remains authoritative for animation eligibility.
constexpr bool eligible(bool avatar,int stock,int step) {
    return stock>=0 && stock<=2 && (avatar ? stock!=0 : step>=1 && step<=4);
}
}
#endif
