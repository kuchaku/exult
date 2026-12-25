#include "walk06_shape_key.h"
#include <cassert>
#include <set>
#include <iostream>
using namespace walk03;
int main(){
    // Stock SI's extended multiracial avatars: 1024..1035.
    for(int shape=1024;shape<=1035;++shape){
        assert(valid_shape(shape,1036,false));
        assert(valid_shape(shape,1024,true));
        assert(!valid_shape(shape,1024,false));
    }
    assert(valid_shape(1028,1036,false)); // blonde male Avatar
    assert(valid_shape(1029,1036,false)); // blonde female Avatar
    assert(!valid_shape(-1,1036,true));
    assert(!valid_shape(1036,1036,false));
    assert(valid_shape(4000,1036,true)); // imported mod shape
    std::set<Shape_key> keys;
    for(int shape=0;shape<4096;++shape)for(int dir:{0,16,32,48})
        assert(keys.insert(shape_key(shape,dir)).second);
    assert(automatic_allowed(false,true,true));
    assert(!automatic_allowed(false,false,true));
    assert(!automatic_allowed(true,true,false));
    assert(automatic_allowed(true,false,true));
    std::cout<<"PASS: SI 1024-1035, imported shapes, invalid IDs, 16384 unique cache keys, party fallback independent of NPC toggle\n";
}
