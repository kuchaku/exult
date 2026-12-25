// WALK03: external, presentation-only settings shared by renderer and tuner.
// SPDX-License-Identifier: GPL-2.0-or-later
#ifndef EXULT_WALK03_CONFIG_H
#define EXULT_WALK03_CONFIG_H
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
namespace walk03 {
inline constexpr std::array<int,8> game_rates{2,4,5,6,8,10,15,20};
inline constexpr std::array<int,3> speed_factors{100,200,400};
inline double nominal_rate(int fps,int band) {
    const int delay=((200*(1000/fps)/speed_factors[band]+9)/10)*10;
    return std::min(10.0,1000.0/delay);
}
struct Settings {
    bool enabled=true, npcs=true;
    unsigned reload=0;
    std::array<std::array<double,3>,8> rates{};
    Settings(){for(int i=0;i<8;++i)for(int j=0;j<3;++j)rates[i][j]=nominal_rate(game_rates[i],j);}
};
inline std::string serialize(const Settings& s) {
    std::ostringstream o; o.imbue(std::locale::classic());
    o<<"# WALK03 visual pose rates (slow, medium, fast), normal straight-line movement.\n"
     <<"# Edit while the game is running, or use WALK03_Tuner.exe.\n"
     <<"enabled="<<s.enabled<<"\nnpcs="<<s.npcs<<"\nreload="<<s.reload<<"\n";
    o<<std::setprecision(12);
    for(int i=0;i<8;++i)o<<"fps_"<<game_rates[i]<<"="<<s.rates[i][0]<<","<<s.rates[i][1]<<","<<s.rates[i][2]<<"\n";
    return o.str();
}
inline bool parse(const std::string& text,Settings& out) {
    Settings tmp;std::istringstream in(text);std::string line;unsigned seen=0;
    while(std::getline(in,line)){
        const auto comment=line.find('#');if(comment!=std::string::npos)line.resize(comment);
        line.erase(std::remove_if(line.begin(),line.end(),[](unsigned char c){return c==' '||c=='\t'||c=='\r';}),line.end());
        if(line.empty())continue;
        const auto sep=line.find('=');if(sep==std::string::npos)return false;
        const auto key=line.substr(0,sep),val=line.substr(sep+1);
        if(key=="enabled"||key=="npcs"){
            if(val!="0"&&val!="1")return false;
            if(key=="enabled"){tmp.enabled=val=="1";seen|=1;}else{tmp.npcs=val=="1";seen|=2;}
        }else if(key=="reload"){
            std::istringstream p(val);unsigned v;char extra;
            if(val.empty()||val[0]=='-'||!(p>>v)||(p>>extra))return false;
            tmp.reload=v;seen|=4;
        }else{
            int row=-1;for(int i=0;i<8;++i)if(key=="fps_"+std::to_string(game_rates[i]))row=i;
            if(row<0)return false;
            std::istringstream p(val);p.imbue(std::locale::classic());char a,b,extra;double x,y,z;
            if(!(p>>x>>a>>y>>b>>z)||a!=','||b!=','||(p>>extra))return false;
            for(double v:{x,y,z})if(!std::isfinite(v)||v<0.25||v>20.0)return false;
            tmp.rates[row]={x,y,z};seen|=8u<<row;
        }
    }
    // Reject partially saved files. A complete settings file is tiny.
    if(seen!=2047u)return false;
    out=tmp;return true;
}
inline std::string read_text(const char* path) {
    std::ifstream f(path,std::ios::binary);if(!f)return {};
    std::string s;char c;while(f.get(c)&&s.size()<65536)s+=c;
    return s;
}
inline int rate_row(int std_delay) {
    int best=0;for(int i=1;i<8;++i)
        if(std::abs(1000/game_rates[i]-std_delay)<std::abs(1000/game_rates[best]-std_delay))best=i;
    return best;
}
inline int movement_band(int std_delay,unsigned duration) {
    // Nearest nominal mouse band, with engine heartbeat allowance.
    if(duration>=1.5*std_delay)return 0;
    if(duration>=0.75*std_delay)return 1;
    return 2;
}
inline double rate_scale(const Settings& s,int std_delay,unsigned duration) {
    const int row=rate_row(std_delay),band=movement_band(std_delay,duration);
    return s.rates[row][band]/nominal_rate(game_rates[row],band);
}
struct Runtime {
    Settings settings;
    std::string previous;
    unsigned graphics_generation=0;
    std::uint32_t last_poll=0;
    bool initialized=false;
    bool poll(std::uint32_t now) {
        if(initialized&&now-last_poll<250)return false;
        initialized=true;last_poll=now;
        auto text=read_text("walk03/settings.ini");
        if(text==previous)return false;
        previous=text;
        Settings next;
        if(!parse(text,next)){if(!text.empty())std::cout<<"WALK03: invalid settings; retaining previous settings\n";return false;}
        if(next.reload!=settings.reload)++graphics_generation;
        settings=next;return true;
    }
};
inline Runtime& runtime(){static Runtime r;return r;}
}
#endif
