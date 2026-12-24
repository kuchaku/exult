/*
 * Independent, wall-clock display cadence. Never drives the gameplay queue.
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#ifndef EXULT_PRESENTATION_CLOCK_H
#define EXULT_PRESENTATION_CLOCK_H
#include <cstdint>

// The original Windows game-event heartbeat is 10 ms. A 12 ms walking
// delay, for example, is first eligible on the second heartbeat. Match that
// existing cadence in the visual segment; never change the queue delay.
constexpr unsigned visual_step_duration(unsigned game_delay, unsigned percent) {
	return ((game_delay + 9) / 10 * 10) * percent / 100;
}

class Presentation_clock {
	std::uint64_t epoch = 0, frame = 0;
	unsigned rate;
	bool initialized = false;
public:
	explicit Presentation_clock(unsigned fps) : rate(fps ? fps : 60) {}
	std::uint64_t next_deadline() const {
		if (!initialized) return 0;
		return epoch + (frame / rate) * 1000000000ULL
			+ ((frame % rate) * 1000000000ULL + rate - 1) / rate;
	}
	bool due(std::uint64_t now) {
		if (!initialized) {
			epoch = now;
			frame = 1;
			initialized = true;
			return true;
		}
		// Exact rational cadence, no accumulating 16 ms rounding error.
		// If briefly blocked, skip missed presentations rather than replay.
		const auto elapsed = now - epoch;
		const auto reached = (elapsed / 1000000000ULL) * rate
			+ ((elapsed % 1000000000ULL) * rate) / 1000000000ULL;
		if (reached < frame) return false;
		frame = reached + 1;
		return true;
	}
};
#endif
