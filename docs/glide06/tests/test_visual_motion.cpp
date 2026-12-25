#include "visual_motion.h"
#include <cassert>
#include <cstdint>
#include <iostream>

int main() {
    Visual_motion m;
    assert(!m.active(0));
    m.retarget(-8, 8, 1000, 160);
    for (unsigned i = 0; i <= 8; ++i) {
        const auto now = 1000 + i * 20;
        const auto expected = 8 - static_cast<int>(i);
        const auto v = m.offset(now);
        assert(v.x == -expected && v.y == expected);
        assert(m.offset(now).x == v.x);
    }
    assert(!m.active(1160));

    // Adjacent early retarget: the actual presentation coordinate remains
    // continuous across the new authoritative position.
    m.retarget(-8, 0, 2000, 100);
    const int old_logical_x = 8;
    const int before = old_logical_x + m.offset(2050).x;
    m.retarget(-8, 0, 2050, 100);
    const int new_logical_x = 16;
    assert(new_logical_x + m.offset(2050).x == before);
    assert(m.offset(2150).x == 0);

    // Independent actors: same clock, different direction and duration.
    Visual_motion npc;
    m.retarget(-8, 0, 3000, 100);
    npc.retarget(0, -8, 3000, 200);
    assert(m.offset(3050).x == -4);
    assert(npc.offset(3050).y == -6);

    // Camera and actor on the same accepted step stay spatially aligned.
    Visual_motion camera;
    camera.retarget(-8, 0, 3000, 100);
    for (std::uint32_t now = 3000; now <= 3100; now += 5) {
        assert(camera.offset(now).x == m.offset(now).x);
    }

    // SDL tick wrap is normal unsigned arithmetic.
    m.reset();
    m.retarget(8, 0, UINT32_MAX - 49, 100);
    assert(m.offset(0).x == 4);
    assert(m.offset(50).x == 0);
    assert(!m.active(50));

    // A teleport/zero duration invalidates any cached visual displacement.
    m.retarget(8, 8, 4000, 100);
    assert(m.offset(4000).x == 8);
    m.reset();
    assert(m.offset(4000).x == 0);
    m.retarget(8, 8, 4000, 0);
    assert(m.offset(4000).y == 0);
    assert(!m.active(4000));

    std::cout << "PASS: endpoints, monotonic signed motion, early retarget, "
                 "independent actors, camera agreement, tick wrap, cache invalidation and snap.\n";
}
