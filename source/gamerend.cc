/*
 *  gamerend.cc - Rendering methods.
 *
 *  Copyright (C) 1998-1999  Jeffrey S. Freedman
 *  Copyright (C) 2000-2025  The Exult Team
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.
 */

#ifdef HAVE_CONFIG_H
#	include <config.h>
#endif

#include "gamerend.h"
#include "world_depth_order.h"
#include <unordered_map>
#include <unordered_set>

#include "Gump.h"
#include "Gump_manager.h"
#include "actors.h"
#include "barge.h"
#include "cheat.h"
#include "chunks.h"
#include "drag.h"
#include "effects.h"
#include "font.h"
#include "gameclk.h"
#include "gamemap.h"
#include "gamewin.h"
#include "walk03_config.h"
#include "presentation_clock.h"
#include "ignore_unused_variable_warning.h"
#include "objiter.h"
#include "perf.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>

/*
 *  Paint just the map with given top-left-corner tile.
 */

void Game_window::paint_map_at_tile(
		int x, int y, int w, int h,    // Clip to this area.
		int toptx, int topty,
		int skip_above    // Don't display above this lift.
) {
	win->invalidate_visual_raster();
	const int savescrolltx = scrolltx;
	const int savescrollty = scrollty;
	const int saveskip     = skip_lift;
	scrolltx               = toptx;
	scrollty               = topty;
	skip_lift              = skip_above;
	map->read_map_data();    // Gather in all objs., etc.
	win->set_clip(x, y, w, h);
	render->paint_map(0, 0, get_width(), get_height());
	win->clear_clip();
	scrolltx  = savescrolltx;
	scrollty  = savescrollty;
	skip_lift = saveskip;
}

/*
 *  Figure offsets on screen.
 */

inline int Figure_screen_offset(
		int ch,       // Chunk #
		int scroll    // Top/left tile of screen.
) {
	// Watch for wrapping.
	int t = ch * c_tiles_per_chunk - scroll;
	if (t < -c_num_tiles / 2) {
		t += c_num_tiles;
	}
	t %= c_num_tiles;
	return t * c_tilesize;
}

/*
 *  Show the outline around a chunk.
 */

inline void Paint_chunk_outline(
		Game_window* gwin,
		int          pixel,    // Pixel value to use.
		int cx, int cy,        // Chunk coords.
		int tnum,              // Terrain #.
		int xoff, int yoff     // Where chunk was painted.
) {
	gwin->get_win()->fill8(pixel, c_chunksize, 1, xoff, yoff);
	gwin->get_win()->fill8(pixel, 1, c_chunksize, xoff, yoff);
	char text[40];    // Show chunk #.
	snprintf(text, sizeof(text), "(%d,%d)T%d", cx, cy, tnum);
	Shape_manager::get_instance()->paint_text(2, text, xoff + 2, yoff + 2);
}

/*
 *  Paint tile grid.
 */

static void Paint_grid(
		Game_window*   gwin,
		Xform_palette& xform    // For transparency.
) {
	Image_window8* win = gwin->get_win();
	// Paint grid at edit height.
	const int xtiles     = gwin->get_width() / c_tilesize;
	const int ytiles     = gwin->get_height() / c_tilesize;
	const int lift       = cheat.get_edit_lift();
	const int liftpixels = lift * (c_tilesize / 2) + 1;
	for (int y = 0; y < ytiles; y++) {
		win->fill_translucent8(0, xtiles * c_tilesize, 1, -liftpixels, y * c_tilesize - liftpixels, xform);
	}
	for (int x = 0; x < xtiles; x++) {
		win->fill_translucent8(0, 1, ytiles * c_tilesize, x * c_tilesize - liftpixels, -liftpixels, xform);
	}
}

/*
 *  Highlight selected chunks.
 */

static void Paint_selected_chunks(
		Game_window*   gwin,
		Xform_palette& xform,    // For transparency.
		int start_chunkx, int start_chunky, int stop_chunkx, int stop_chunky) {
	Game_map*      map = gwin->get_map();
	Image_window8* win = gwin->get_win();
	int            cx;
	int            cy;    // Chunk #'s.
	// Paint all the flat scenery.
	for (cy = start_chunky; cy != stop_chunky; cy = INCR_CHUNK(cy)) {
		const int yoff = Figure_screen_offset(cy, gwin->get_render_scrollty()) - gwin->get_scrollty_lo();
		for (cx = start_chunkx; cx != stop_chunkx; cx = INCR_CHUNK(cx)) {
			Map_chunk* chunk = map->get_chunk(cx, cy);
			if (!chunk->is_selected()) {
				continue;
			}
			const int xoff = Figure_screen_offset(cx, gwin->get_render_scrolltx()) - gwin->get_scrolltx_lo();
			win->fill_translucent8(0, c_chunksize, c_chunksize, xoff, yoff, xform);
		}
	}
}

/*
 *  Just paint terrain.  This is for terrain_editing mode.
 */

void Game_render::paint_terrain_only(int start_chunkx, int start_chunky, int stop_chunkx, int stop_chunky) {
	Game_window*   gwin = Game_window::get_instance();
	Game_map*      map  = gwin->map;
	Shape_manager* sman = Shape_manager::get_instance();
	int            cx;
	int            cy;    // Chunk #'s.
	// Paint all the flat scenery.
	for (int pass = 1; pass <= 3; pass++) {
		for (cy = start_chunky; cy != stop_chunky; cy = INCR_CHUNK(cy)) {
			const int yoff = Figure_screen_offset(cy, gwin->get_render_scrollty()) - gwin->get_scrollty_lo();
			for (cx = start_chunkx; cx != stop_chunkx; cx = INCR_CHUNK(cx)) {
				const int xoff = Figure_screen_offset(cx, gwin->get_render_scrolltx()) - gwin->get_scrolltx_lo();
				if (pass < 3) {
					Map_chunk* chunk = map->get_chunk(cx, cy);
					chunk->get_terrain()->render_all(cx, cy, pass);
				}
				if (cheat.in_map_editor() && pass == 3) {
					Paint_chunk_outline(gwin, sman->get_special_pixel(HIT_PIXEL), cx, cy, map->get_terrain_num(cx, cy), xoff, yoff);
				}
			}
		}
	}
	// Paint tile grid if desired.
	if (cheat.show_tile_grid()) {
		Paint_grid(gwin, sman->get_xform(16));
	}
}

/*
 *  Paint just the map and its objects (no gumps, effects).
 *  (The caller should set/clear clip area.)
 *
 *  Output: # light-sources found.
 */

int Game_render::paint_map(
		int x, int y, int w, int h    // Rectangle to cover.
) {
	Game_window*   gwin = Game_window::get_instance();
	Game_map*      map  = gwin->map;
	Shape_manager* sman = gwin->shape_man;
	render_seq++;    // Increment sequence #.
	// Keep the classic traversal for editor/transport and master-off mode.
	// Otherwise collect a single world-sprite render queue.
	std::vector<Game_object*> ordered_roots;
	auto* collect = walk03::runtime().settings.enabled && !cheat.in_map_editor() && !gwin->get_moving_barge()
		? &ordered_roots : nullptr;
	gwin->painted = true;

	const int scrolltx      = gwin->get_render_scrolltx();
	const int scrollty      = gwin->get_render_scrollty();
	int       light_sources = 0;    // Count light sources found.
	// Get chunks to start with, starting
	//   1 tile left/above.
	int start_chunkx = (scrolltx + x / c_tilesize - 1) / c_tiles_per_chunk;
	// Wrap around.
	start_chunkx     = (start_chunkx + c_num_chunks) % c_num_chunks;
	int start_chunky = (scrollty + y / c_tilesize - 1) / c_tiles_per_chunk;
	start_chunky     = (start_chunky + c_num_chunks) % c_num_chunks;
	// End 8 tiles to right.
	// The chunk limits were increased by 1 to support the Smooth Scrolling.
	// The same increase had to be added into the Game_map::read_map_data
	//   which builds the chunk cache that the Edit Terrain mode relies on.
	int stop_chunkx = 2 + (scrolltx + (x + w + c_tilesize - 2) / c_tilesize + c_tiles_per_chunk / 2) / c_tiles_per_chunk;
	int stop_chunky = 2 + (scrollty + (y + h + c_tilesize - 2) / c_tilesize + c_tiles_per_chunk / 2) / c_tiles_per_chunk;
	// Wrap around the world:
	stop_chunkx = (stop_chunkx + c_num_chunks) % c_num_chunks;
	stop_chunky = (stop_chunky + c_num_chunks) % c_num_chunks;
	if (!gwin->skip_lift) {    // Special mode for editing?
		paint_terrain_only(start_chunkx, start_chunky, stop_chunkx, stop_chunky);
		return 10;    // Pretend there's lots of light!
	}
	int cx;
	int cy;    // Chunk #'s.
	// Paint all the flat scenery.
	for (cy = start_chunky; cy != stop_chunky; cy = INCR_CHUNK(cy)) {
		const int yoff = Figure_screen_offset(cy, scrollty) - gwin->get_scrollty_lo();
		for (cx = start_chunkx; cx != stop_chunkx; cx = INCR_CHUNK(cx)) {
			const int xoff = Figure_screen_offset(cx, scrolltx) - gwin->get_scrolltx_lo();
			paint_chunk_flats(cx, cy, xoff, yoff);
		}
	}
	// Now the flat RLE terrain.
	for (cy = start_chunky; cy != stop_chunky; cy = INCR_CHUNK(cy)) {
		const int yoff = Figure_screen_offset(cy, scrollty) - gwin->get_scrollty_lo();
		for (cx = start_chunkx; cx != stop_chunkx; cx = INCR_CHUNK(cx)) {
			const int xoff = Figure_screen_offset(cx, scrolltx) - gwin->get_scrolltx_lo();
			paint_chunk_flat_rles(cx, cy, xoff, yoff, collect);
		}
	}
	// Draw the chunk grid in Map editor cheat mode.
	if (cheat.in_map_editor()) {
		for (cy = start_chunky; cy != stop_chunky; cy = INCR_CHUNK(cy)) {
			const int yoff = Figure_screen_offset(cy, scrollty) - gwin->get_scrollty_lo();
			for (cx = start_chunkx; cx != stop_chunkx; cx = INCR_CHUNK(cx)) {
				const int xoff = Figure_screen_offset(cx, scrolltx) - gwin->get_scrolltx_lo();
				Paint_chunk_outline(gwin, sman->get_special_pixel(HIT_PIXEL), cx, cy, map->get_terrain_num(cx, cy), xoff, yoff);
			}
		}
	}
	// Draw the chunks' objects
	//   diagonally NE.
	const int tmp_stopy = DECR_CHUNK(start_chunky);
	for (cy = start_chunky; cy != stop_chunky; cy = INCR_CHUNK(cy)) {
		for (int dx = start_chunkx, dy = cy; dx != stop_chunkx && dy != tmp_stopy; dx = INCR_CHUNK(dx), dy = DECR_CHUNK(dy)) {
			light_sources += paint_chunk_objects(dx, dy, collect);
		}
	}
	for (cx = (start_chunkx + 1) % c_num_chunks; cx != stop_chunkx; cx = INCR_CHUNK(cx)) {
		for (int dx = cx, dy = (stop_chunky - 1 + c_num_chunks) % c_num_chunks; dx != stop_chunkx && dy != tmp_stopy;
			 dx = INCR_CHUNK(dx), dy = DECR_CHUNK(dy)) {
			light_sources += paint_chunk_objects(dx, dy, collect);
		}
	}
	if (collect) paint_sorted_objects(ordered_roots);
	/// Dungeon Blackness (but disable in map editor mode)
	if (static_cast<int>(gwin->in_dungeon) >= gwin->skip_above_actor && !cheat.in_map_editor()) {
		paint_blackness(start_chunkx, start_chunky, stop_chunkx, stop_chunky, gwin->ice_dungeon ? 73 : 0);
	}

	// Outline selected objects.
	const Game_object_shared_vector& sel         = cheat.get_selected();
	const int                        render_skip = gwin->get_render_skip_lift();
	for (const auto& it : sel) {
		Game_object* obj = it.get();
		if (!obj->get_owner() && obj->get_lift() < render_skip) {
			gwin->set_visual_raster_phase(obj->get_visual_motion());
			obj->paint_outline(HIT_PIXEL);
			gwin->set_visual_raster_phase();
		}
	}

	// Paint tile grid if desired.
	if (cheat.in_map_editor()) {
		if (cheat.show_tile_grid()) {
			Paint_grid(gwin, sman->get_xform(16));
		}
		if (cheat.get_edit_mode() == Cheat::select_chunks) {
			Paint_selected_chunks(gwin, sman->get_xform(13), start_chunkx, start_chunky, stop_chunkx, stop_chunky);
		}
	}
	return light_sources;
}

static int Get_light_strength(const Game_object* obj, const Game_object* av, int brightness) {
	// Note: originals do not seem to use center tile.
	const Tile_coord t1 = obj->get_center_tile();
	const Tile_coord t2 = av->get_center_tile();
	// Note: originals do not care about distance in Z. Maybe we should?
	const int dx = std::abs(Tile_coord::delta(t1.tx, t2.tx));
	const int dy = std::abs(Tile_coord::delta(t1.ty, t2.ty));
	// This seems to match the originals as far as distance effects go.
	const int dist_decay_factor = std::max(0, 75 - 2 * dx - 3 * dy);
	// Finally, return how bright this light is.
	return dist_decay_factor * brightness;
}

int Game_render::get_light_strength(const Game_object* obj, const Game_object* av) const {
	const Shape_info& info = obj->get_info();
	return Get_light_strength(obj, av, info.get_object_light(obj->get_framenum()));
}

void Game_render::increment_bbox_index() {
	int  bbox_indices[] = {15, 0, 22, 38, 5, 64, 80, 94, -1};
	auto start          = bbox_indices;
	auto end            = bbox_indices + std::size(bbox_indices);

	size_t found = std::find(start, end, bbox_palindex) - start;

	if (found < std::size(bbox_indices)) {
		bbox_palindex = bbox_indices[(found + 1) % std::size(bbox_indices)];
	}
	Game_window::get_instance()->set_all_dirty();
}

/*
 *  Paint a rectangle in the window by pulling in vga chunks.
 */

void Game_window::paint(
		int x, int y, int w, int h    // Rectangle to cover.
) {
	auto perftimer = PerformanceTimer::GetScopedPerfTimer(__func__);
	if (!smooth_painting) {
		// A partial legacy repaint cannot safely share a backing buffer with
		// the previous interpolated view. Repaint at the logical tile origin
		// and make world picking use that same view (especially modal targets).
		if (presented_smooth) {
			x = win->get_start_x();
			y = win->get_start_y();
			w = win->get_full_width();
			h = win->get_full_height();
		}
		presented_smooth = false;
		presented_camera = {};
		win->invalidate_visual_raster();
	}

	if (!win->ready()) {
		return;
	}
	// This will adjust and clip the rectangle as appropriate, it may end up
	// bigger or smaller
	win->BeginPaintIntoGuardBand(&x, &y, &w, &h);
	int gx = x;
	int gy = y;
	int gw = w;
	int gh = h;
	if (gx < 0) {
		gw += x;
		gx = 0;
	}
	if ((gx + gw) > get_width()) {
		gw = get_width() - gx;
	}
	if (gy < 0) {
		gh += gy;
		gy = 0;
	}
	if ((gy + gh) > get_height()) {
		gh = get_height() - gy;
	}
	win->set_clip(gx, gy, gw, gh);    // Clip to this area.

	int light_sources = 0;

	if (main_actor) {
		light_sources = render->paint_map(gx, gy, gw, gh);
	} else {
		win->fill8(0);
	}

	effects->paint();    // Draw sprites.

	clear_visual_raster_phase();
	win->set_clip(x, y, w, h);    // Clip to this area.
	// Fill black into unpainted regions
	if (y < 0) {
		win->fill8(pal->get_border_index(), w, -y, x, y);    // Region above window
	}
	if (x < 0) {
		win->fill8(pal->get_border_index(), -x, get_height(), x,
				   0);    // Region left of window
	}
	if ((x + w) > get_width()) {
		win->fill8(pal->get_border_index(), (x + w) - get_width(), get_height(), get_width(), 0);    // Region right of window
	}
	if ((y + h) > get_height()) {
		win->fill8(pal->get_border_index(), w, (y + h) - get_height(), x,
				   get_height());    // below window
	}

	gump_man->paint(false);
	if (dragging) {
		dragging->paint();    // Paint what user is dragging.
	}
	effects->paint_text();
	gump_man->paint(true);

	// Complete repaint?
	if (!presentation_only_pose && !gx && !gy && gw == get_width() && gh == get_height() && main_actor) {
		// Look for lights.
		Actor*    party[9];    // Get party, including Avatar.
		const int cnt           = get_party(party, 1);
		int       carried_light = 0;
		for (int i = 0; i < cnt; i++) {
			carried_light += Get_light_strength(party[i], main_actor, party[i]->get_light_source());
		}
		// Also check light spell.
		if (special_light && clock->get_total_minutes() > special_light) {
			// Just expired.
			special_light = 0;
			clock->set_palette();
		}
		// Set palette for lights.
		clock->set_light_source(carried_light + light_sources, in_dungeon);
	}

	win->EndPaintIntoGuardBand();
	win->clear_clip();
}

/*
 *  Paint whole window.
 */
void Game_window::paint() {
	if (main_actor != nullptr) {
		map->read_map_data();    // Gather in all objs., etc.
	}
	set_all_dirty();
	paint_dirty();
}

void Game_window::reset_visual_camera() {
	scrolltx_l = scrolltx;
	scrollty_l = scrollty;
	camera_motion.reset();
	quake_motion.reset();
	scrolltx_lo = scrollty_lo = 0;
	camera_raster_x = camera_raster_y = 0;
	presented_camera = {};
	presented_smooth = false;
	win->invalidate_visual_raster();
}

void Game_window::record_visual_delta(Visual_motion& motion, int dx, int dy, std::uint32_t now, int delay) {
	if (!dx && !dy) return;
	const auto duration = visual_step_duration(std::max(1, delay), 100);
	motion.retarget(dx, dy, now, duration, walk03::rate_scale(walk03::runtime().settings,get_std_delay(),duration));
	const auto elapsed = now - motion_window_start;
	const auto remaining = elapsed < motion_window_duration ? motion_window_duration - elapsed : 0;
	motion_window_start = now;
	motion_window_duration = std::max(remaining, duration);
}

void Game_window::finalize_visual_delta(Visual_motion& motion, std::uint32_t now, int delay) {
	const auto duration = visual_step_duration(std::max(1, delay), 100);
	if (!motion.set_duration_at_start(now, duration, walk03::rate_scale(walk03::runtime().settings,get_std_delay(),duration))) return;
	const auto elapsed = now - motion_window_start;
	const auto remaining = elapsed < motion_window_duration ? motion_window_duration - elapsed : 0;
	motion_window_start = now;
	motion_window_duration = std::max(remaining, duration);
}

void Game_window::record_visual_tile_delta(Visual_motion& motion, const Tile_coord& before, const Tile_coord& after,
		std::uint32_t now, int delay, int dx, int dy) {
	const int dz = before.tz - after.tz;
	record_visual_delta(motion, SUB_TILE(before.tx, after.tx) * c_tilesize - dz * (c_tilesize / 2) + dx,
		SUB_TILE(before.ty, after.ty) * c_tilesize - dz * (c_tilesize / 2) + dy, now, delay);
}

Visual_motion::Offset Game_window::sample_visual(const Visual_motion* motion) const {
	return smooth_painting && motion ? motion->offset(motion_render_tick) : Visual_motion::Offset{};
}

void Game_window::set_visual_raster_phase(const Visual_motion* motion, const Visual_motion* parent) {
	if (!smooth_painting) return;
	double x = camera_raster_x, y = camera_raster_y;
	for (const auto* m : {motion,parent}) {
		if (!m) continue;
		const auto p = m->offset(motion_render_tick);
		const auto e = m->exact_offset(motion_render_tick);
		x += e.x - p.x;
		y += e.y - p.y;
	}
	win->set_visual_raster_phase(x,y);
}
void Game_window::clear_visual_raster_phase() {
	win->set_visual_raster_phase(0,0);
}

void Game_window::capture_visual_camera(std::uint32_t now) {
	const int dx = SUB_TILE(scrolltx_l, scrolltx);
	const int dy = SUB_TILE(scrollty_l, scrollty);
	if (dx || dy) {
		const auto* motion = camera_actor ? camera_actor->get_visual_motion() : nullptr;
		std::uint32_t ms = motion ? motion->remaining(now) : 0;
		if (!ms) ms = visual_step_duration(get_std_delay(), 100);
		if (std::abs(dx) < 4 && std::abs(dy) < 4) {
			camera_motion.retarget(dx * c_tilesize, dy * c_tilesize, now, ms);
		} else {
			camera_motion.reset();
		}
		scrolltx_l = scrolltx;
		scrollty_l = scrollty;
	}
}

bool Game_window::paint_visual_motion(std::uint32_t now) {
	if (walk03::runtime().poll(now)) set_all_dirty();

	const bool active = camera_motion.active(now) || quake_motion.active(now) || now - motion_window_start < motion_window_duration;
	if (!active && !motion_was_active && !is_dirty() && win->has_refined_world()) {
		presented_smooth = false;
		return false;
	}
	motion_was_active = active; // always paint the exact endpoint once

	// Reuse the original smooth-scroll renderer's tile origin + residual pixel
	// offset, but compute both from the same sampled camera, including seams.
	auto camera = camera_motion.offset(now);
	const auto shake = quake_motion.offset(now);
	camera.x += shake.x; camera.y += shake.y;
	constexpr int world_pixels = c_num_tiles * c_tilesize;
	const auto wrap_pixel = [](int value) {
		const int remainder = value % world_pixels;
		return remainder < 0 ? remainder + world_pixels : remainder;
	};
	const int px = wrap_pixel(scrolltx * c_tilesize + camera.x);
	const int py = wrap_pixel(scrollty * c_tilesize + camera.y);
	render_scrolltx = px / c_tilesize;
	render_scrollty = py / c_tilesize;
	scrolltx_lo = px % c_tilesize;
	scrollty_lo = py % c_tilesize;

	motion_render_tick = now;
	// The camera and all objects are evaluated at the identical timestamp.
	// Quantize only at the subpixel raster, rather than translating the
	// already-composited scene (which causes foreground wobble).
	const auto exact = camera_motion.exact_offset(now);
	const auto shake_exact = quake_motion.exact_offset(now);
	camera_raster_x = camera.x - exact.x - shake_exact.x;
	camera_raster_y = camera.y - exact.y - shake_exact.y;
	presentation_only_pose = !is_dirty() && win->has_refined_world();
	smooth_painting = true;
	const bool refined = win->begin_visual_raster();
	set_visual_raster_phase();
	set_all_dirty();
	paint_dirty();
	clear_visual_raster_phase();
	if (refined) win->end_visual_raster();
	smooth_painting = false;
	presentation_only_pose = false;
	set_painted();

	scrolltx_lo = scrollty_lo = 0;
	camera_raster_x = camera_raster_y = 0;
	presented_camera = camera;
	presented_tick = now;
	presented_smooth = active;
	return true;
}

/*
 *  Paint the flat (non-rle) shapes in a chunk.
 */

void Game_render::paint_chunk_flats(
		int cx, int cy,       // Chunk coords (0 - 12*16).
		int xoff, int yoff    // Pixel offset of top-of-screen.
) {
	Game_window* gwin  = Game_window::get_instance();
	Map_chunk*   olist = gwin->map->get_chunk(cx, cy);
	// Paint flat tiles.
	Image_buffer8* cflats = olist->get_rendered_flats();
	if (cflats) {
		gwin->win->copy8(cflats->get_bits(), c_chunksize, c_chunksize, xoff, yoff);
	}
}

/*
 *  Paint the flat RLE (terrain) shapes in a chunk.
 */

void Game_render::paint_chunk_flat_rles(
		int cx, int cy,       // Chunk coords (0 - 12*16).
		int xoff, int yoff, std::vector<Game_object*>* sorted    // Pixel offset of top-of-screen.
) {
	ignore_unused_variable_warning(xoff, yoff);
	Game_window*         gwin  = Game_window::get_instance();
	Map_chunk*           olist = gwin->map->get_chunk(cx, cy);
	Flat_object_iterator next(olist);    // Do flat RLE objects.
	Game_object*         obj;
	while ((obj = next.get_next()) != nullptr) {
		if (sorted && obj->is_dragable()) {
			sorted->push_back(obj);
			continue;
		}
		gwin->set_visual_raster_phase(obj->get_visual_motion());
		obj->paint();
		gwin->set_visual_raster_phase();
	}
}

/*
 *  Paint a chunk's objects, left-to-right, top-to-bottom.
 *
 *  Output: # light sources found.
 */

int Game_render::paint_chunk_objects(
		int cx, int cy, std::vector<Game_object*>* sorted    // Chunk coords (0 - 12*16).
) {
	Game_object*      obj;
	Game_window*      gwin          = Game_window::get_instance();
	Map_chunk*        olist         = gwin->map->get_chunk(cx, cy);
	int               light_sources = 0;    // Also check for light sources.
	Main_actor* const main_actor    = gwin->get_main_actor();
	if (main_actor != nullptr) {
		const auto& lights = gwin->is_in_dungeon() ? olist->get_dungeon_lights() : olist->get_non_dungeon_lights();
		for (const auto& light_obj : lights) {
			const Shape_info& info = light_obj->get_info();
			if (info.get_object_light(light_obj->get_framenum()) > 0) {
				// Count light sources.
				light_sources += get_light_strength(light_obj, main_actor);
			}
		}
	}
	skip = gwin->get_render_skip_lift();
	Nonflat_object_iterator next(olist);

	while ((obj = next.get_next()) != nullptr) {
		if (sorted) {
			if (obj->get_lift() < skip) sorted->push_back(obj);
		} else if (obj->render_seq != render_seq) {
			paint_object(obj);
		}
	}

	skip = 255;    // Back to a safe #.
	return light_sources;
}

/*
 *  Render an object after first rendering any that it depends on.
 */

// Gather the exact native traversal closure first. The postorder provides
// stable tie-breaking and a safe order for any pre-existing dependency cycle.
void Game_render::paint_sorted_objects(const std::vector<Game_object*>& roots) {
	auto* win = Game_window::get_instance();
	skip = win->get_render_skip_lift();
	std::unordered_set<Game_object*> seen;
	std::vector<Game_object*> objects;
	seen.reserve(roots.size());
	objects.reserve(roots.size());
	auto visit = [&](auto&& self, Game_object* obj) -> void {
		if (!obj || obj->get_lift() >= skip || !seen.insert(obj).second) return;
		for (auto* dep : obj->get_dependencies()) self(self,dep);
		objects.push_back(obj);
	};
	for (auto* root : roots) visit(visit,root);
	std::unordered_map<Game_object*,size_t> indices;
	indices.reserve(objects.size());
	for (size_t i=0;i<objects.size();++i) indices.emplace(objects[i],i);
	std::vector<world_depth::Node> nodes;
	nodes.reserve(objects.size());
	for (auto* obj : objects) {
		int x,y;
		win->get_shape_location(obj,x,y);
		const auto& info = obj->get_info();
		const int frame = obj->get_framenum();
		// A body/held weapon is one sprite group. Loose weapons and ordinary
		// one-tile items share this same sort. Keep multi-tile/occluding
		// structures and significant vertical extents under native relations.
		const bool sprite = obj->as_actor() ||
			(!info.occludes() && info.get_shape_class()!=Shape_info::building
			 && info.get_3d_xtiles(frame)<=1 && info.get_3d_ytiles(frame)<=1
			 && info.get_3d_height()<5);
		world_depth::Node node{x,y,obj->get_lift(),sprite,{}};
		for (auto* dep : obj->get_dependencies()) {
			const auto it=indices.find(dep);
			if (it!=indices.end()) node.deps.push_back(it->second);
		}
		nodes.push_back(std::move(node));
	}
	const auto ordering = world_depth::sort(nodes);
	for (const auto i : ordering.order) paint_object_only(objects[i]);
	skip = 255;
}

void Game_render::paint_object(Game_object* obj) {
	if (obj->get_lift() >= skip) return;
	obj->render_seq = render_seq;
	for (auto* dep : obj->get_dependencies()) {
		if (dep && dep->render_seq != render_seq) paint_object(dep);
	}
	paint_object_only(obj);
}

void Game_render::paint_object_only(Game_object* obj) {
	if (obj->get_lift() >= skip) return;
	obj->render_seq = render_seq;
	auto* gwin = Game_window::get_instance();
	gwin->set_visual_raster_phase(obj->get_visual_motion());
	int bbox_x, bbox_y;
	Game_window::get_instance()->get_shape_location(obj, bbox_x, bbox_y);

	// paint bbox back
	if (bbox_palindex != -1) {
		obj->get_info().paint_bbox(
				bbox_x, bbox_y, obj->get_framenum(), Game_window::get_instance()->get_win()->get_ib8(), bbox_palindex, 2);
	}
	obj->paint();    // Finally, paint this one.
	// paint bbox front
	if (bbox_palindex != -1) {
		obj->get_info().paint_bbox(
				bbox_x, bbox_y, obj->get_framenum(), Game_window::get_instance()->get_win()->get_ib8(), bbox_palindex, 1);
	}
	gwin->set_visual_raster_phase();
}

/*
 *  Paint 'dirty' rectangle.
 */

void Game_window::paint_dirty() {
	effects->update_dirty_text();

	TileRect box = clip_to_win(dirty);
	if (box.w > 0 && box.h > 0) {
		paint(box);    // (Could create new dirty rects.)
	}
	clear_dirty();
}

/*
 *  Dungeon Blacking
 *
 *  This is really simple. If there is a dungeon roof over our head we
 *  black out every tile on screen that doens't have a roof at the height
 *  of the roof that is directly over our head. The tiles are blacked out
 *  at the height of the the roof.
 *
 *  I've done some simple optimizations. Generally all the blackness will
 *  cover entire chunks. So, instead of drawing each tile individually, I
 *  work out home many tiles in a row that need to be blacked out, and then
 *  black them all out at the same time.
 */

void Game_render::paint_blackness(int start_chunkx, int start_chunky, int stop_chunkx, int stop_chunky, int index) {
	Game_window* gwin = Game_window::get_instance();
	// Calculate the offset due to the lift (4x the lift).
	const int off = gwin->in_dungeon << 2;

	// For each chunk that might be renderable
	for (int cy = start_chunky; cy != stop_chunky; cy = INCR_CHUNK(cy)) {
		for (int cx = start_chunkx; cx != stop_chunkx; cx = INCR_CHUNK(cx)) {
			// Coord of the left edge
			const int xoff = Figure_screen_offset(cx, gwin->get_render_scrolltx()) - off - gwin->get_scrolltx_lo();
			// Coord of the top edge
			int y = Figure_screen_offset(cy, gwin->get_render_scrollty()) - off - gwin->get_scrollty_lo();

			// Need the chunk cache (needs to be setup!)
			Map_chunk* mc = gwin->map->get_chunk(cx, cy);
			if (!mc->has_dungeon()) {
				gwin->win->fill8(index, c_tilesize * c_tiles_per_chunk, c_tilesize * c_tiles_per_chunk, xoff, y);
				continue;
			}
			// For each line in the chunk
			for (int tiley = 0; tiley < c_tiles_per_chunk; tiley++) {
				// Start and width of the area to black out
				int x = xoff;
				int w = 0;

				// For each tile in the line
				for (int tilex = 0; tilex < c_tiles_per_chunk; tilex++) {
					// If the tile is blocked by 'roof'
					if (!mc->is_dungeon(tilex, tiley)) {
						// Add to the width of the area
						w += c_tilesize;
					}
					// If not blocked and have area,
					else if (w) {
						// Draw blackness
						gwin->win->fill8(index, w, c_tilesize, x, y);

						// Set the start of the area to the next tile
						x += w + c_tilesize;

						// Clear the width
						w = 0;
					}
					// Not blocked, and no area
					else {
						// Increment the start of the area to the next tile
						x += c_tilesize;
					}
				}

				// If we have an area, paint it.
				if (w) {
					gwin->win->fill8(index, w, c_tilesize, x, y);
				}

				// Increment the y coord for the next line
				y += c_tilesize;
			}
		}
	}
}
