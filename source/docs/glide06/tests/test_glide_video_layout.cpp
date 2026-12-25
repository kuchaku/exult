// Exercises every advertised game area, fill mode, aspect correction,
// selected nominal scaling factor, common resolutions and difficult shapes.
#include "imagewin/glide_video_layout.h"
#include <array>
#include <cassert>
#include <cmath>
#include <iostream>
#include <utility>

int main() {
	using glide_video::layout;
	using P = std::pair<int,int>;
	const P screens[] = {{320,180},{320,200},{320,240},{640,360},{640,480},
		{960,600},{1024,768},{1280,720},{1920,1080},{1920,1200},{2560,1440},
		{3440,1440},{3840,2160},{5120,1440},{7680,4320},{9600,7200},
		{1080,1920},{1,1}};
	const P areas[] = {{0,0},{320,200},{400,250},{480,300},{640,400},{800,500},
		{1280,960},{1,1},{30000,30000},{0,200}};
	const int modes[] = {1,2,3,4,5,6,7,8,9,10,11,12,13,(480<<16)|640,(720<<16)|960};
	std::size_t cases = 0;
	for (auto [sw,sh]: screens) for (auto [gw,gh]: areas)
		for (int scale = 1; scale <= 16; ++scale) for (int mode: modes) {
			auto l = layout(sw,sh,gw,gh,scale,mode);
			assert(l.game_w >= 320 && l.game_w <= 1280 && l.game_h >= 200 && l.game_h <= 960);
			assert(l.w > 0 && l.h > 0 && l.x >= -1e-7 && l.y >= -1e-7);
			assert(l.x+l.w <= sw+1e-7 && l.y+l.h <= sh+1e-7);
			assert(std::abs(2*l.x+l.w-sw)<1e-7 && std::abs(2*l.y+l.h-sh)<1e-7);
			if (mode == 1) assert(l.w == sw && l.h == sh);
			else if (mode < 65536) {
				const double aspect = mode == 3 || (mode >= 4 && (mode&1)) ? 1.2 : 1;
				assert(std::abs(l.w/l.h - l.game_w/(l.game_h*aspect))<1e-7);
			}
			if (gw>=320 && gw<=1280 && gh>=200 && gh<=960)
				assert(l.game_w==gw && l.game_h==gh);
			++cases;
		}
	const auto fit=layout(1920,1080,320,200,1,2);
	assert(fit.x==96 && fit.y==0 && fit.w==1728 && fit.h==1080);
	const auto fill=layout(1920,1080,320,200,1,1);
	assert(fill.x==0 && fill.y==0 && fill.w==1920 && fill.h==1080);
	const auto centre=layout(1920,1080,320,200,3,4);
	assert(centre.w==960 && centre.h==600 && centre.x==480 && centre.y==240);
	const auto correct=layout(1920,1080,320,200,3,5);
	assert(correct.w==960 && correct.h==720);
	const auto original=layout(960,600,320,200,1,2);
	assert(original.w==960 && original.h==600 && original.x==0 && original.y==0);
	const auto auto1=layout(1920,1080,0,0,2,1);
	const auto auto2=layout(1920,1080,0,0,4,1);
	assert(auto1.game_w==960 && auto1.game_h==540);
	assert(auto2.game_w==480 && auto2.game_h==270);
	std::cout << "PASS: " << cases << " viewport, scale, and fill combinations; baseline and explicit layout checks\n";
}
