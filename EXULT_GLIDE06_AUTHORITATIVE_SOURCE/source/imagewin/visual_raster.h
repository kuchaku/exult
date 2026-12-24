/*
 * GLIDE: nearest-neighbour, palette-indexed raster on a fixed subpixel grid.
 * No extra motion clock, blend, filter or sprite order. Coordinates remain in
 * the engine's native units; the raster is the only place they are quantized.
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#ifndef EXULT_VISUAL_RASTER_H
#define EXULT_VISUAL_RASTER_H
#include "imagebuf.h"
#include <algorithm>
#include <cmath>
#include <cstring>

class Visual_raster {
	unsigned char* pixels = nullptr;
	int pitch = 0, width = 0, height = 0;
	int factor = 1, ox = 0, oy = 0, dx = 0, dy = 0;
	struct Box { int x, y, r, b; };
	Box bounds(int x, int y, int w, int h, const TileRect& clip) const {
		const int left = x * factor + ox + dx, top = y * factor + oy + dy;
		return {std::max({left, clip.x * factor + ox, 0}),
			std::max({top, clip.y * factor + oy, 0}),
			std::min({left + w * factor, (clip.x + clip.w) * factor + ox, width}),
			std::min({top + h * factor, (clip.y + clip.h) * factor + oy, height})};
	}
public:
	explicit operator bool() const { return pixels != nullptr; }
	void begin(unsigned char* p, int stride, int w, int h, int scale, int x, int y) {
		pixels = p; pitch = stride; width = w; height = h; factor = scale;
		ox = x * factor; oy = y * factor; dx = dy = 0;
	}
	void end() { pixels = nullptr; }
	void phase(double x, double y) {
		dx = int(std::lround(x * factor)); dy = int(std::lround(y * factor));
	}
	void clear(unsigned char value) {
		if (pixels) for (int y = 0; y < height; ++y) std::memset(pixels + y * pitch, value, width);
	}
	void fill(unsigned char value, int x, int y, int w, int h, const TileRect& clip,
			const Xform_palette* transform = nullptr) {
		const auto b = bounds(x,y,w,h,clip);
		if (b.r <= b.x || b.b <= b.y) return;
		for (int row = b.y; row < b.b; ++row) {
			auto* dst = pixels + row * pitch + b.x;
			if (!transform) std::memset(dst, value, b.r - b.x);
			else for (int col = b.x; col < b.r; ++col, ++dst) *dst = (*transform)[*dst];
		}
	}
	void copy(const unsigned char* src, int x, int y, int w, int h, const TileRect& clip,
			bool transparent = false, const unsigned char* remap = nullptr,
			int first = 256, int last = -1, const Xform_palette* transforms = nullptr) {
		if (!src || w <= 0 || h <= 0) return;
		const auto b = bounds(x,y,w,h,clip);
		if (b.r <= b.x || b.b <= b.y) return;
		const int left = x * factor + ox + dx, top = y * factor + oy + dy;
		const int first_col = (b.x-left)/factor, last_col = (b.r-1-left)/factor;
		const int first_row = (b.y-top)/factor, last_row = (b.b-1-top)/factor;
		for (int sy = first_row; sy <= last_row; ++sy) {
			const int y0 = std::max(b.y, top + sy * factor);
			const int y1 = std::min(b.b, top + (sy+1)*factor);
			auto* line = pixels + y0 * pitch;
			if (!transparent && !transforms) {
				// Expand one row then copy it vertically; terrain gets the
				// same fast path as sprite scanlines.
				for (int sx = first_col; sx <= last_col; ++sx) {
					const unsigned char v = src[sy*w+sx];
					const int x0 = std::max(b.x, left + sx*factor);
					const int x1 = std::min(b.r, left + (sx+1)*factor);
					std::memset(line+x0, remap ? remap[v] : v, x1-x0);
				}
				for (int ty=y0+1; ty<y1; ++ty)
					std::memcpy(pixels+ty*pitch+b.x, line+b.x, b.r-b.x);
			} else {
				for (int sx = first_col; sx <= last_col; ++sx) {
					const unsigned char v = src[sy*w+sx];
					if (transparent && !v) continue;
					const int x0 = std::max(b.x,left+sx*factor), x1=std::min(b.r,left+(sx+1)*factor);
					for (int ty=y0; ty<y1; ++ty) {
						auto* dst=pixels+ty*pitch+x0;
						if (transforms && v>=first && v<=last)
							for(int tx=x0;tx<x1;++tx,++dst) *dst=transforms[v-first][*dst];
						else std::memset(dst,remap?remap[v]:v,x1-x0);
					}
				}
			}
		}
	}
	unsigned char get(int x, int y) const {
		const int px=x*factor+ox+dx+factor/2, py=y*factor+oy+dy+factor/2;
		return px>=0 && px<width && py>=0 && py<height ? pixels[py*pitch+px] : 0;
	}
};
#endif
