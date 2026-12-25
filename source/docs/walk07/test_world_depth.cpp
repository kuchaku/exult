#include "world_depth_order.h"
#include <algorithm>
#include <cassert>
#include <chrono>
#include <iostream>
#include <random>
#include <set>
using world_depth::Node;
static size_t pos(const std::vector<size_t>& order,size_t n){return std::find(order.begin(),order.end(),n)-order.begin();}
int main(){
    // 0,1,2 are ordinary actors and ground weapons in arbitrary native order.
    // Equal Y -> right sprite later (front); same X/Y -> stable native order.
    std::vector<Node> plain={{10,40,0,true,{}},{30,10,0,true,{}},{50,10,0,true,{0}},{50,10,0,true,{}}};
    auto r=world_depth::sort(plain);
    assert((r.order==std::vector<size_t>{1,2,3,0}));
    assert(r.soft_breaks==0&&r.hard_cycles==0);
    // Original dependency says the actor must draw in front, but interpolation
    // moves its anchor above a loose object. Actual sampled Y now wins.
    plain[0].y=0;
    r=world_depth::sort(plain);
    assert((r.order==std::vector<size_t>{0,1,2,3}));
    // X priority moves ahead at exactly equal Y.
    plain[0].y=10;plain[0].x=60;
    r=world_depth::sort(plain);
    assert((r.order==std::vector<size_t>{1,2,3,0}));
    // Elevation and walls are native hard constraints, even when Y disagrees.
    std::vector<Node> wall={{0,100,0,true,{}},{0,50,0,false,{0}},{0,0,0,true,{1}},{0,-5,5,true,{1}}};
    r=world_depth::sort(wall);
    assert(pos(r.order,0)<pos(r.order,1)&&pos(r.order,1)<pos(r.order,2)&&pos(r.order,1)<pos(r.order,3));
    assert(r.soft_breaks>=1&&r.hard_cycles==0);
    // Both structural and cross-lift dependencies take precedence; all
    // nodes still drawn exactly once even on a pre-existing native cycle.
    std::vector<Node> cycle={{1,20,0,false,{1}},{1,0,0,false,{0}},{1,10,0,true,{1}}};
    r=world_depth::sort(cycle);
    assert(r.order.size()==3&&r.hard_cycles==1);
    assert(pos(r.order,1)<pos(r.order,2));
    // Stress: 10,000 sprites with randomized Y/X, arbitrary previous
    // same-plane relationships, 1,000 structures with acyclic native edges.
    std::mt19937 rng(101);
    std::vector<Node> large;
    for(int i=0;i<10000;++i){
        Node a{int(rng()%1024),int(rng()%768),int(rng()%3),true,{}};
        if(i>3){a.deps.push_back(size_t(i-3));}
        large.push_back(std::move(a));
    }
    for(int i=10000;i<11000;++i){
        Node a{int(rng()%1024),int(rng()%768),int(rng()%3),false,{size_t(i-1)}};
        large.push_back(std::move(a));
    }
    auto start=std::chrono::steady_clock::now();r=world_depth::sort(large);
    double ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();
    assert(r.order.size()==large.size()&&std::set<size_t>(r.order.begin(),r.order.end()).size()==large.size());
    std::vector<size_t> rank(large.size());for(size_t i=0;i<r.order.size();++i)rank[r.order[i]]=i;
    // All original hard structural/elevation edges must survive.
    for(size_t i=0;i<large.size();++i)for(auto j:large[i].deps)
        if(!large[i].sprite||!large[j].sprite||large[i].lift!=large[j].lift||world_depth::same_position(large[i],large[j]))
            assert(rank[j]<rank[i]);
    assert(r.hard_cycles==0);
    std::cout<<"PASS: Y then X, stable ties, sprite reversal, structural/elevation constraints, native cycle handling, 11000-object stress ("<<ms<<" ms host; "<<r.soft_breaks<<" soft constraints released)\n";
}
