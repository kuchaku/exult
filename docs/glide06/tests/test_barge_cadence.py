#!/usr/bin/env python3
"""Exercise the actual two Exult barge methods in a deterministic queue harness.
Stubs pathfinding, world steps, scripts and window; does not run Ultima VII.
Usage: python3 test_barge_cadence.py path/to/objs/barge.cc [--legacy]
"""
import pathlib, re, subprocess, sys, tempfile
source = pathlib.Path(sys.argv[1]).read_text()
def extract(name):
    start = source.index('void Barge_object::'+name+'(')
    brace = source.index('{',start)
    depth = 1
    end = brace + 1
    while depth:
        depth += (source[end]=='{') - (source[end]=='}')
        end += 1
    return source[start:end]
prefix = r'''
#include <cassert>
#include <algorithm>
#include <iostream>
#include <vector>
#include <cstdint>
using uintptr = std::uintptr_t;
using Tick = unsigned long;
struct Tile_coord {
 int tx=0,ty=0,tz=0;
 static int delta(int a,int b){return b-a;}
};
struct Pathfinder {
 int remaining=0;
 Tile_coord pos{};
 bool NewPath(const Tile_coord& s,const Tile_coord& d,void*) {
   pos=s; remaining=d.tx-s.tx; return remaining>0;
 }
 bool GetNextStep(Tile_coord& t) {
   if (remaining<=0) return false;
   --remaining; ++pos.tx; t=pos; return true;
 }
};
using Zombie = Pathfinder;
int Get_direction4(int,int){return 0;}
struct Barge_object;
struct Queue {
 bool queued=false;
 Tick due=0;
 void add(Tick t,Barge_object*,uintptr=0) { assert(!queued); queued=true;due=t; }
};
struct Window {
 Queue queue;
 Barge_object* active=nullptr;
 Queue* get_tqueue(){return &queue;}
 Barge_object* get_moving_barge(){return active;}
} window;
Window* gwin=&window;
struct Game { static Tick now; static Tick get_ticks(){return now;} };
Tick Game::now=0;
struct Barge_object {
 Pathfinder* path=nullptr;
 int frame_time=0;
 bool first_step=true,taking_2nd_step=false,ice_raft=true;
 bool block_first=false,block_second=false;
 Tile_coord pos{};
 std::vector<Tick> movements;
 bool in_queue(){return window.queue.queued;}
 void face_direction(int){}
 Tile_coord get_tile() {return pos;}
 bool step(Tile_coord t) {
   if (block_first || (block_second && taking_2nd_step)) return false;
   pos=t; movements.push_back(Game::now); return true;
 }
 void handle_event(Tick,uintptr);
 void travel_to_tile(const Tile_coord&,int);
 void stop(){frame_time=0;first_step=true;}
 ~Barge_object(){delete path;}
};
'''
suffix=r'''
void tick(Barge_object& b,Tick t){
 Game::now=t;
 if (window.queue.queued && window.queue.due<=t) {
   window.queue.queued=false; b.handle_event(t,0);
 }
}
void setup(Barge_object& b){window=Window{};window.active=&b;Game::now=0;}
std::vector<Tick> run(int distance,int delay,int heartbeat,bool mouse,bool block_second=false) {
 Barge_object b;setup(b);b.block_second=block_second;
 for (Tick t=0;t<=2000;t+=heartbeat){
   tick(b,t);
   if ((mouse && b.frame_time==0) || t==0) {
     b.travel_to_tile({b.pos.tx+distance,0,0},delay);
   }
 }
 return b.movements;
}
int main(int argc,char**){
 bool legacy=argc>1;
 for(int delay: {35,50,100,200,400}) {
   for(int heartbeat: {1,10,16,20}) {
     auto m=run(1,delay,heartbeat,true);
     assert(m.size()>1);
     Tick minGap=999;
     for(size_t i=1;i<m.size();++i) minGap=std::min(minGap,m[i]-m[i-1]);
     if(legacy) {
       if(heartbeat==10 && delay==200) assert(minGap==10);
     } else {
       assert(minGap>=static_cast<Tick>(delay));
     }
     // Long route: deliberate two-tile batches, unchanged.
     auto l=run(1000,delay,heartbeat,false);
     assert(l.size()>1);
     assert(l[1]-l[0]>=static_cast<Tick>(delay));
     assert(l[1]==l[2]);
     if(heartbeat==10 && delay==200)
       std::cout<<(legacy?"OLD":"FIXED")<<" min close-path gap "<<minGap<<" ms, "<<m.size()<<" one-tile moves in 2 sec\n";
   }
 }
 // Stop and let any pending callback expire: no extra movement.
 {
   Barge_object b;setup(b);b.travel_to_tile({1,0,0},100);
   tick(b,0);tick(b,100);b.travel_to_tile({2,0,0},100);
   tick(b,110);b.stop();auto n=b.movements.size();
   for(Tick t=120;t<=300;t+=10)tick(b,t);
   assert(n==b.movements.size());assert(!window.queue.queued);
 }
 // Second-step collision still aborts immediately with no third step.
 {
   Barge_object b;setup(b);b.block_second=true;b.travel_to_tile({10,0,0},100);
   tick(b,0);tick(b,100);
   assert(b.pos.tx==2);assert(!b.frame_time);assert(!window.queue.queued);
   tick(b,200);assert(b.pos.tx==2);
 }
 // No input: a one-tile path ends without a phantom movement.
 {
   auto m=run(1,100,10,false);assert(m.size()==1);
 }
 // Failed first step doesn't keep a callback alive.
 {
   Barge_object b;setup(b);b.block_first=true;b.travel_to_tile({1,0,0},100);
   tick(b,0);assert(!window.queue.queued);assert(!b.frame_time);
 }
 std::cout<<"PASS: cadence, no-input stop, first/second step collisions, long-route two-step batching\n";
}
'''
with tempfile.TemporaryDirectory() as folder:
    p=pathlib.Path(folder); cpp=p/'harness.cpp'
    cpp.write_text(prefix+'\n'+extract('travel_to_tile')+'\n'+extract('handle_event')+'\n'+suffix)
    subprocess.run(['g++','-std=c++17','-Wall','-Wextra','-fsanitize=undefined',str(cpp),'-o',str(p/'test')],check=True)
    subprocess.run([str(p/'test')]+(['legacy'] if '--legacy' in sys.argv else []),check=True)
