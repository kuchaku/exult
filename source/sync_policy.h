/*
 * GLIDE06: Choose a single hardware swap interval, not a software FPS cap.
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#ifndef EXULT_SYNC_POLICY_H
#define EXULT_SYNC_POLICY_H
#include <cmath>
#include <cstdint>

// DXGI permits intervals 1 through 4. Preserve ~60 Hz at common multiples;
// otherwise choose the smallest native synchronized rate >= 59.5 Hz.
// e.g. 59.94 -> 1, 119.88 -> 2, 144 -> 2, 165 -> 2, 240 -> 4.
// Under 59.5 Hz use every refresh rather than inventing frames.
inline int glide_sync_interval(double refresh_hz) {
    if (!std::isfinite(refresh_hz) || refresh_hz <= 0) return 1;
    for (int n = 4; n > 1; --n)
        if (refresh_hz / n >= 59.5) return n;
    return 1;
}
// A modal UI may advance gameplay while the outer swap loop is suspended.
// Never sample a segment before that committed timestamp. Ordinary frames
// keep their display phase. Unsigned subtraction also handles tick wrap.
constexpr std::uint32_t glide_not_before(std::uint32_t sample, std::uint32_t committed) {
    return static_cast<std::int32_t>(sample - committed) < 0 ? committed : sample;
}
// The gameplay queue keeps its own 10 ms phase even when a blocking swap
// returns only every 16.667 ms. Service ordinary missed polls in a bounded
// batch; do not replay seconds of simulation after a modal/OS stall.
class Glide_logic_heartbeat {
    static constexpr std::uint64_t period = 10000000ULL;
    static constexpr unsigned max_batch = 4;
    std::uint64_t next = 0;
    bool initialized = false;
public:
    struct Batch { std::uint64_t first; unsigned count; bool resynced; };
    std::uint64_t next_deadline() const { return next; }
    Batch take(std::uint64_t now) {
        if (!initialized) { initialized = true; next = now; }
        if (now < next) return {next, 0, false};
        auto count = (now - next) / period + 1;
        const bool resync = count > max_batch;
        if (resync) { next = now; count = 1; }
        const auto first = next;
        next += count * period;
        return {first, static_cast<unsigned>(count), resync};
    }
    static std::uint64_t tick_at(Batch batch, unsigned i) { return batch.first + i * period; }
};
#endif
