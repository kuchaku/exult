#ifndef EXULT_WALK01_PHASE_H
#define EXULT_WALK01_PHASE_H
namespace walk01 {
// One visual contact and one passing pose in every accepted logical step.
// Companions have a 1,0,2,0 stock gait, and their cursor cycles 1..4.
constexpr int pose_index(bool avatar,int stock,int step,int half) {
    if(half<0||half>1||stock<0||stock>2)return -1;
    if(avatar) return stock==0 ? -1 : 2*(stock-1)+half;
    if(step<1||step>4)return -1;
    return 2*((step-1)&1)+half;
}
}
#endif
