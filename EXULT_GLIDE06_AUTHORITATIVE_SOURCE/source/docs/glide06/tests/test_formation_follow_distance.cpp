#include "formation_follow_distance.h"
#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <iostream>

// The exact distance gate in Actor::follow, with the Avatar arriving at
// its current path destination and already-formed party positions.
int approach(int from, int to, int distance) {
    if (from <= to) return to-from <= distance ? from : to-distance;
    return from-to <= distance ? from : to+distance;
}
bool queues_catchup(int x, int y, int d) {
    const int gx=approach(x,0,d), gy=approach(y,0,d);
    return std::max(std::abs(gx-x),std::abs(gy-y)) >= d;
}
int main() {
    const int xy[][2] = {
        {-2,2}, {2,2},
        {-4,4}, {0,4}, {4,4},
        {-2,6}, {2,6}, {-6,6}
    };
    int cases=0;
    for (int dir=0; dir<4; ++dir) {
        for (int i=0; i<8; ++i) {
            int x=xy[i][0], y=xy[i][1];
            for (int r=0; r<dir; ++r) {int next_x=-y; y=x; x=next_x;}
            const int old=2+i/3;
            const int next=formation_follow_distance(i,true);
            assert(formation_follow_distance(i,false)==old);
            assert((next!=old)==(i==2 || i==5));
            assert(queues_catchup(x,y,old)==(i==2 || i==5));
            assert(!queues_catchup(x,y,next));
            assert(queues_catchup(x*3,y*3,next)); // genuine separation still recovers
            ++cases;
        }
    }
    assert(formation_follow_distance(-1,true)==formation_follow_distance(-1,false));
    std::cout << "PASS: " << cases << " formed slot/heading cases. Original independent follow queues needless inward movement for slots 2 and 5 ONLY. Corrected code queues none, and genuinely distant actors still follow. Nonformation thresholds unchanged.\n";
}
