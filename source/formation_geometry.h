// SPDX-License-Identifier: GPL-2.0-or-later
#ifndef EXULT_FORMATION_GEOMETRY_H
#define EXULT_FORMATION_GEOMETRY_H
#include "tiles.h"
#include <algorithm>
namespace formation_geometry {
inline constexpr int followers[9][2] = {
		{ 0,  1}, // These follow Avatar (ID = -1).
		{ 2,  3}, // Follow 0.
		{-1,  4}, // Follow 1.
		{ 7, -1}, // Follow 2.
		{ 5,  6}, // Follow 3.
		{-1,  8}, // Follow 4.
		{-1, -1},
        {-1, -1},
        {-1, -1}
};

/*
 *  Offsets for the follower, depending on direction (0-3, with
 *  0 = North, 1 = East, 2 = South, 3 = West).
 */
inline constexpr int left_offsets[4][2] = {
		// Follower is behind and to left.
		{-2,  2}, // North.
		{-2, -2}, // East.
		{ 2, -2}, // South.
		{ 2,  2}
};     // West.
inline constexpr int right_offsets[4][2] = {
		// Follower is behind and to right.
		{ 2,  2}, // North.
		{-2,  2}, // East.
		{-2, -2}, // South.
		{ 2, -2}
};    // West.

inline int parent_slot(int slot) {
	for(int i=0;i<9;++i) for(int child:followers[i]) if(child==slot) return i-1;
	return -1;
}
inline Tile_coord goal(Tile_coord avatar,int dir,int slot,int count) {
	Tile_coord goals[9];
	goals[0]=avatar;
	for(int i=0;i<=slot;++i) {
		for(int side=0;side<2;++side) {
			const int child=followers[i][side];
			if(child<0 || child>=count) continue;
			const int* off=side?right_offsets[dir/2]:left_offsets[dir/2];
			goals[child+1]=goals[i]+Tile_coord(off[0],off[1],0);
			goals[child+1].fixme();
		}
	}
	return goals[slot+1];
}
inline Tile_coord step_tile(Tile_coord pos,Tile_coord dest) {
	auto next=pos+Tile_coord(std::clamp(Tile_coord::delta(pos.tx,dest.tx),-1,1),
		std::clamp(Tile_coord::delta(pos.ty,dest.ty),-1,1),0);
	next.fixme();
	return next;
}
inline int recovery_delay(int leader_delay) {
	return std::max(1,leader_delay-leader_delay/4);
}
}
#endif
