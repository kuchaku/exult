// GLIDE06: independent follow recovery must agree with the existing
// Exult formation's row numbering (2, then 3, then 3 followers).
#ifndef EXULT_FORMATION_FOLLOW_DISTANCE_H
#define EXULT_FORMATION_FOLLOW_DISTANCE_H

constexpr int formation_follow_distance(int party_id, bool formation) {
    // In formation the first rear-row member is ID 2, not ID 3.
    // The old distance put ID 2 one tile too close to the Avatar.
    // Keep traditional non-formation follow behavior unchanged.
    return 2 + (formation && party_id >= 0 ? party_id + 1 : party_id) / 3;
}

#endif
