/*
 * Render-only displacement interpolation for Exult.
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#ifndef EXULT_VISUAL_MOTION_H
#define EXULT_VISUAL_MOTION_H

#include <cstdint>
#include "walk02_stride.h"

// A segment is an offset from the already-committed logical destination.
// It is never written back to the simulation. Keep the unrounded offset when
// retargeting, then round once to the original artwork's pixel grid.
class Visual_motion {
public:
	struct Exact_offset { double x, y; };
	struct Offset {
		int x = 0;
		int y = 0;
	};

private:
	static constexpr std::int64_t unit = 65536;
	std::int64_t x = 0, y = 0;
	std::uint32_t start = 0, duration = 0;
	walk02::Stride walk_stride;
	bool walking_segment = false;
	// A bounding box, sprite, weapon and text may ask for the same pose.
	// Reuse one sampled pixel offset per presentation timestamp.
	mutable std::uint32_t sampled_at = 0;
	mutable Offset sampled_offset;
	mutable Exact_offset sampled_exact{0, 0};
	mutable bool sample_valid = false;

	std::int64_t sample(std::int64_t value, std::uint32_t now) const {
		const auto elapsed = now - start; // unsigned subtraction handles tick wrap
		if (!duration || elapsed >= duration) {
			return 0;
		}
		return (value * (duration - elapsed)) / duration;
	}

	static int pixel(std::int64_t value) {
		return static_cast<int>(value >= 0 ? (value + unit / 2) / unit : -((-value + unit / 2) / unit));
	}

public:
	void reset() {
		x = y = 0;
		duration = 0;
		walk_stride.reset();
		walking_segment = false;
		sample_valid = false;
	}

	bool active(std::uint32_t now) const {
		return remaining(now) != 0;
	}

	std::uint32_t remaining(std::uint32_t now) const {
		const auto elapsed = now - start;
		return elapsed < duration ? duration - elapsed : 0;
	}

	// Read-only half-step for visual-only walk animation. -1 when inactive.
	int walk_half(std::uint32_t now) const {
		const auto left = remaining(now);
		if (!left) return -1;
		return left > duration / 2 ? 0 : 1;
	}

	// WALK02: read-only pose, in the same time domain as visual position.
	int walk_pose(std::uint32_t now) const {
		return walk_stride.pose(now-start,duration);
	}

	double walk_phase(std::uint32_t now) const {return walking_segment ? walk_stride.visual_phase(now-start,duration) : -1.0;}
	void mark_walk(std::uint32_t now) {if(duration && start==now) walking_segment=true;}

	// dx/dy are OLD logical pixel position minus NEW logical pixel position.
	void retarget(int dx, int dy, std::uint32_t now, std::uint32_t ms, double walk_scale=1.0) {
		if (!ms) {
			reset();
			return;
		}
		x = sample(x, now) + dx * unit;
		y = sample(y, now) + dy * unit;
		walk_stride.retarget(now-start,duration,double(x)/unit,double(y)/unit,ms,walk_scale);
		walking_segment = false;
		start = now;
		duration = ms;
		sample_valid = false;
	}

	Offset offset(std::uint32_t now) const {
		if (!sample_valid || sampled_at != now) {
			const auto sx = sample(x, now), sy = sample(y, now);
			sampled_offset = {pixel(sx), pixel(sy)};
			sampled_exact = {double(sx) / unit, double(sy) / unit};
			sampled_at = now;
			sample_valid = true;
		}
		return sampled_offset;
	}

	// A movement callback publishes the accepted coordinate first. Before
	// another frame can render, its original queue handler supplies the
	// actual next action delay, not a guessed previous walking speed.
	bool set_duration_at_start(std::uint32_t now, std::uint32_t ms, double walk_scale=1.0) {
		if (!duration || start != now || !ms) return false;
		duration = ms;
		walk_stride.finalize(ms,walk_scale);
		sample_valid = false;
		return true;
	}

	Exact_offset exact_offset(std::uint32_t now) const {
		offset(now);
		return sampled_exact;
	}

};

#endif
