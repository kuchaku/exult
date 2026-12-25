#include "manual_walk_timing.h"
#include "tqueue.h"
#include <cassert>
#include <cstdint>
#include <iostream>

// Host stand-in for wall clock. Production time-queue functions are linked
// directly; unrelated game callbacks are discarded by the test linker.
static uint64_t wall_tick;
extern "C" uint64_t SDL_GetTicks() { return wall_tick; }
struct Event : Time_sensitive {
    void handle_event(unsigned long, uintptr) override {}
};

int main() {
    using Manual_walk_timing::stale_callback;
    assert(stale_callback(599, 50, 0));
    assert(stale_callback(400, 100, 100));
    assert(!stale_callback(50, 50, 0));
    assert(!stale_callback(60, 50, 0));
    assert(!stale_callback(100, 50, 100));
    assert(!stale_callback(-1, 50, 0));
    assert(!stale_callback(600, 0, 0));
    // A recovery requeues one callback at the original requested cadence.
    Time_queue walk;
    Event avatar;
    wall_tick = 1000;
    walk.add(1599, &avatar, uintptr(0));
    if (stale_callback(walk.find_delay(&avatar, 1000), 50, 0)) {
        assert(walk.remove(&avatar));
        walk.add(1050, &avatar, uintptr(0));
    }
    assert(walk.find_delay(&avatar, 1000) == 50);
    assert(!stale_callback(walk.find_delay(&avatar, 1000), 50, 50));
    assert(walk.remove(&avatar) && !avatar.in_queue());
    // While paused an early normalized entry can move beyond existing work.
    // Use the actual production queue, including the pause/resume methods.
    Time_queue queue;
    Event existing, equal1, equal2, added_during_pause;
    queue.add(2000, &existing, uintptr(0));
    queue.add(5000, &equal1, uintptr(0));
    queue.add(5000, &equal2, uintptr(0));
    queue.pause(1000);
    queue.pause(1000);
    wall_tick = 4000;
    queue.add(5000, &added_during_pause, uintptr(0));
    assert(queue.is_paused());
    queue.resume(4000);
    assert(queue.is_paused());
    queue.resume(4000);
    assert(!queue.is_paused());
    // The newly inserted normalized deadline (2000) is now 5000,
    // after the original 2000. Equal-time ordering remains stable.
    Time_queue_iterator iter(&queue, nullptr);
    Time_sensitive* current;
    uintptr data;
    assert(iter(current, data) && current == &existing);
    assert(iter(current, data) && current == &added_during_pause);
    assert(iter(current, data) && current == &equal1);
    assert(iter(current, data) && current == &equal2);
    assert(!iter(current, data));
    assert(queue.find_delay(&added_during_pause, 4000) == 1000);
    queue.clear();
    std::cout << "PASS: manual callback deadline bounds, single entry recovery, nested pause and chronological stable queue ordering\n";
}
