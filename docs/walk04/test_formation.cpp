#include "formation_geometry.h"
#include "formation_depth.h"
#include <cassert>
#include <iostream>
#include <vector>
#include <set>
using namespace formation_geometry;
struct Object {
	std::vector<Object*> deps;
	const auto& get_dependencies() const {return deps;}
};
int main(){
	int rosters=0;
	// All combinations of active slots, including every possible queued subset.
	// Compact permanent absences, not queue state. Every active slot has exactly
	// one parent and is visited exactly once regardless of queue distribution.
	for(unsigned active=1;active<256;++active){
		std::vector<int> ids;
		for(int i=0;i<8;++i)if(active&(1u<<i))ids.push_back(i);
		int n=ids.size();
		for(unsigned queued=0;queued<(1u<<n);++queued){
			int visits[8]={},steps[8]={};
			auto visit=[&](auto&& self,int parent)->void{
				for(int child:followers[parent+1]){
					if(child<0||child>=n)continue;
					assert(parent_slot(child)==parent);
					++visits[child];
					if(!(queued&(1u<<child)))++steps[child];
					self(self,child);
				}
			};
			visit(visit,-1);
			for(int i=0;i<n;++i){assert(visits[i]==1);assert(steps[i]==!(queued&(1u<<i)));}
			++rosters;
		}
	}
	const Tile_coord av(100,100,0);
	const int expected[8][2]={{-2,2},{2,2},{-4,4},{0,4},{4,4},{-2,6},{2,6},{-6,6}};
	for(int dir=0;dir<8;dir+=2){
		std::set<std::pair<int,int>> unique;
		for(int i=0;i<8;++i){
			auto g=goal(av,dir,i,8);
			int x=expected[i][0],y=expected[i][1];
			for(int r=0;r<dir/2;++r){int old=x;x=-y;y=old;}
			assert(g.tx==100+x&&g.ty==100+y);
			assert(unique.emplace(g.tx,g.ty).second);
			auto p=Tile_coord(88,88,0);
			for(int step=0;step<30 && p!=g;++step)p=step_tile(p,g);
			assert(p==g);
		}
	}
	assert(step_tile(Tile_coord(0,0,0),Tile_coord(c_num_tiles-1,c_num_tiles-1,0))==Tile_coord(c_num_tiles-1,c_num_tiles-1,0));
	assert(step_tile(Tile_coord(c_num_tiles-1,c_num_tiles-1,0),Tile_coord(0,0,0))==Tile_coord(0,0,0));
	for(int fps:{2,4,5,6,8,10,15,20})for(int factor:{1,2,4}){
		int delay=2000/fps/factor;
		assert(recovery_delay(delay)>0&&recovery_delay(delay)<=delay);
	}
	// Paint priority replaces a direct reverse party edge but never an
	// indirect environmental constraint. Transitive new edges are considered.
	Object a,b,c,wall;
	b.deps={&a};
	Formation_depth<Object> graph;
	assert(graph.add(&a,&b));assert(graph.suppressed(&b,&a));
	assert(graph.add(&b,&c));assert(graph.add(&a,&c));
	int edges=0;graph.before(&a,[&](Object*){++edges;});assert(edges==2);
	assert(!graph.add(&c,&a));
	Object d,e; e.deps={&wall};wall.deps={&d};
	Formation_depth<Object> constrained;
	assert(!constrained.add(&d,&e));assert(!constrained.suppressed(&e,&d));
	std::cout<<"PASS "<<rosters<<" active/queued roster cases; native geometry, world wrap, 24 speeds, render dependency constraints\n";
}
