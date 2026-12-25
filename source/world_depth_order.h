// Render-only Y/X order for a native dependency graph.
// SPDX-License-Identifier: GPL-2.0-or-later
#ifndef EXULT_WORLD_DEPTH_ORDER_H
#define EXULT_WORLD_DEPTH_ORDER_H
#include <algorithm>
#include <cstddef>
#include <map>
#include <numeric>
#include <queue>
#include <tuple>
#include <vector>
namespace world_depth {
struct Node {
    int x,y,lift;
    bool sprite; // ordinary freely sortable sprite, not structural geometry
    // Native painter's dependency indices. All nodes are in native paint order.
    std::vector<size_t> deps;
};
struct Result {
    std::vector<size_t> order;
    size_t soft_breaks=0,hard_cycles=0;
};
// Original native sequence breaks exact screen-coordinate ties. Primary Y,
// secondary X, both increasing from back to front.
inline auto key(const std::vector<Node>& nodes,size_t i){
    return std::make_tuple(nodes[i].y,nodes[i].x,i);
}
inline bool same_position(const Node& a,const Node& b){return a.x==b.x&&a.y==b.y;}
inline Result sort(const std::vector<Node>& nodes){
    const size_t n=nodes.size();
    struct Edge{size_t to;bool hard;};
    std::vector<std::vector<Edge>> outgoing(n);
    std::vector<size_t> all(n,0),hard(n,0);
    auto edge=[&](size_t from,size_t to,bool fixed){
        if(from>=n||to>=n||from==to)return;
        outgoing[from].push_back({to,fixed});
        ++all[to];if(fixed)++hard[to];
    };
    // Preserve the engine's native dependencies involving structural bounds,
    // elevation, or exact coordinate ties. Replace only ordinary same-plane
    // sprite relations: their NEW interpolated coordinates are the authority.
    for(size_t to=0;to<n;++to)for(size_t from:nodes[to].deps){
        if(from>=n||from==to)continue;
        const auto& a=nodes[from];const auto& b=nodes[to];
        if(a.sprite&&b.sprite&&a.lift==b.lift&&!same_position(a,b))continue;
        edge(from,to,true);
    }
    std::vector<size_t> sequence(n);std::iota(sequence.begin(),sequence.end(),0);
    std::sort(sequence.begin(),sequence.end(),[&](size_t a,size_t b){return key(nodes,a)<key(nodes,b);});
    // One chain per lift guarantees Y/X order of all ordinary sprites, not
    // just party members. O(N) soft constraints instead of O(N^2) pair tests.
    std::map<int,size_t> last;
    for(size_t i:sequence)if(nodes[i].sprite){
        auto it=last.find(nodes[i].lift);
        if(it!=last.end())edge(it->second,i,false);
        last[nodes[i].lift]=i;
    }
    auto later=[&](size_t a,size_t b){return key(nodes,a)>key(nodes,b);};
    std::priority_queue<size_t,std::vector<size_t>,decltype(later)> ready(later),hard_ready(later);
    for(size_t i=0;i<n;++i){if(!all[i])ready.push(i);if(!hard[i])hard_ready.push(i);}
    std::vector<unsigned char> drawn(n,0);
    Result out;out.order.reserve(n);
    size_t fallback=0;
    while(out.order.size()<n){
        while(!ready.empty()&&drawn[ready.top()])ready.pop();
        while(!hard_ready.empty()&&drawn[hard_ready.top()])hard_ready.pop();
        size_t i;
        if(!ready.empty()){i=ready.top();ready.pop();}
        else if(!hard_ready.empty()){
            // Cycle/conflict with structural constraints: release a soft Y/X
            // edge only. Do not draw an actor through a wall to satisfy Y.
            i=hard_ready.top();hard_ready.pop();++out.soft_breaks;
        }else{
            // The original dependency graph can itself be cyclic. It already
            // breaks cycles with visited-before-recursion; preserve its
            // deterministic native paint order here instead of hanging.
            while(fallback<n&&drawn[fallback])++fallback;
            i=fallback;++out.hard_cycles;
        }
        if(drawn[i])continue;
        drawn[i]=1;out.order.push_back(i);
        for(auto [to,fixed]:outgoing[i]){
            if(drawn[to])continue;
            if(fixed&&--hard[to]==0)hard_ready.push(to);
            if(--all[to]==0)ready.push(to);
        }
    }
    return out;
}
}
#endif
