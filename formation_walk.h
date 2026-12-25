// SPDX-License-Identifier: GPL-2.0-or-later
#ifndef EXULT_FORMATION_WALK_H
#define EXULT_FORMATION_WALK_H
class Actor;
// True when native formation authority has handled this follower.
bool follow_formation_slot(Actor* npc, const Actor* avatar, bool blocked = false);
#endif
