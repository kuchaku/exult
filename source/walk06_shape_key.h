// WALK06: native shape domain, including extended and imported Avatar skins.
// SPDX-License-Identifier: GPL-2.0-or-later
#ifndef EXULT_WALK06_SHAPE_KEY_H
#define EXULT_WALK06_SHAPE_KEY_H
#include <utility>
namespace walk03 {
using Shape_key=std::pair<int,int>;
constexpr bool valid_shape(int shape,int shape_count,bool imported) {
    return shape>=0&&(shape<shape_count||imported);
}
constexpr Shape_key shape_key(int shape,int dir){return {shape,dir};}
constexpr bool automatic_allowed(bool npc_enabled,bool party_member,bool human){
    return human&&(npc_enabled||party_member);
}
}
#endif
