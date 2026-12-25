// GLIDE06: one world raster, one destination, one inverse mouse transform.
// Independent of SDL for exhaustive geometry tests.
#ifndef GLIDE_VIDEO_LAYOUT_H
#define GLIDE_VIDEO_LAYOUT_H
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace glide_video {
struct Layout {
    int game_w, game_h;
    double x, y, w, h;
};

// Preserve the Exult menu's numeric fill-mode values. Auto exposes more
// world pixels as the nominal scale decreases; cap the logical viewport
// to prevent a multi-megapixel world repaint on a 4K/8K desktop.
inline Layout layout(int display_w, int display_h, int game_w, int game_h,
                     int scale, int mode) {
    display_w = std::max(1, display_w);
    display_h = std::max(1, display_h);
    scale = std::clamp(scale, 1, 16);
    const bool centre = mode >= 4 && mode < 65536;
    const bool custom = mode >= 65536;
    const bool aspect = mode == 3 || (centre && (mode & 1));
    const double pixel_aspect = aspect ? 1.2 : 1.0;
    const double multiplier = centre ? 1.0 + ((mode & ~1) - 4) / 4.0 : 1.0;
    // Custom Exult fill modes specify the requested displayed rectangle.
    const int custom_w = custom ? (mode & 65535) : 0;
    const int custom_h = custom ? ((static_cast<uint32_t>(mode) >> 16) & 65535) : 0;
    if (game_w <= 0 || game_h <= 0) {
        const auto target_w = custom_w > 0 ? std::min(display_w, custom_w) : display_w;
        const auto target_h = custom_h > 0 ? std::min(display_h, custom_h) : display_h;
        game_w = int(target_w / (scale * multiplier));
        game_h = int(target_h / (scale * multiplier * pixel_aspect));
    }
    game_w = std::clamp(game_w, 320, 1280);
    game_h = std::clamp(game_h, 200, 960);
    double w = display_w, h = display_h;
    if (mode != 1) {
        if (custom_w > 0 && custom_h > 0) {
            w = std::min(display_w, custom_w);
            h = std::min(display_h, custom_h);
        } else {
            const double eff_h = game_h * pixel_aspect;
            double factor = std::min(display_w / double(game_w), display_h / eff_h);
            // Centre is the selected nominal pixel scale, never cropped.
            if (centre) factor = std::min(factor, scale * multiplier);
            w = game_w * factor;
            h = eff_h * factor;
        }
    }
    return {game_w, game_h, (display_w-w)/2, (display_h-h)/2, w, h};
}
}
#endif
