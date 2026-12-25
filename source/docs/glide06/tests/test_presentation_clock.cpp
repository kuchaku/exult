#include "presentation_clock.h"
#include "visual_motion.h"
#include <cassert>
#include <cmath>
#include <iostream>
#include <cstdint>

int main() {
  for (unsigned fps : {30u,60u}) {
    for (unsigned game_fps : {2u,5u,20u}) {
      Presentation_clock display(fps);
      Visual_motion camera;
      unsigned frames=0, steps=0;
      int logical=0;
      double previous=0;
      unsigned interval=1000/game_fps;
      for (uint64_t ms=0; ms<10000; ++ms) {
        if (ms % interval == 0) {
          auto before=logical+camera.exact_offset(ms).x;
          logical+=8;
          camera.retarget(-8,0,ms,visual_step_duration(interval,100));
          assert(std::abs(logical+camera.exact_offset(ms).x-before)<.001);
          ++steps;
        }
        if (display.due(ms*1000000)) {
          auto offset=camera.exact_offset(ms);
          auto rounded=camera.offset(ms);
          double visual=logical+offset.x;
          assert(visual>=previous-.001);
          assert(std::abs(offset.x-rounded.x)<=.50001);
          previous=visual;
          ++frames;
          assert(!display.due(ms*1000000));
        }
      }
      assert(frames==fps*10 && steps==game_fps*10);
      std::cout << "PASS " << game_fps << " game updates/s, "
                << frames/10 << " presentations/s; no reversing camera\n";
    }
  }
  assert(visual_step_duration(12,100)==20);
  assert(visual_step_duration(50,50)==25);
  Presentation_clock late(60);
  assert(late.due(0));
  assert(late.due(1000000000));
  assert(!late.due(1000000000));
  assert(!late.due(1010000000));
  assert(late.due(1017000000));
  std::cout << "PASS missed presentation deadlines skipped, never replayed\n";
}
