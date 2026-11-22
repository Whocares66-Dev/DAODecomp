#include <algorithm>
#include <xmmintrin.h>
#include "GraphicsStructures/SpeedTreeInstance.h"  // verified class header (tools/adopt.py)
namespace SpeedTree { class FartherFromPoint { public: float x,y,z; int padding; __declspec(noinline) bool operator()(const GraphicsStructures::SpeedTreeInstance*,const GraphicsStructures::SpeedTreeInstance*); }; }
bool SpeedTree::FartherFromPoint::operator()(const GraphicsStructures::SpeedTreeInstance* a,const GraphicsStructures::SpeedTreeInstance* b) {
    float da=0, db=0;
    const float* pa=&a->position.x;
    const float* pb=&b->position.x;
    const float* pp=&x;
    for(int i=0;i<3;++i) { float aa=pa[i]-pp[i], bb=pb[i]-pp[i]; da+=aa*aa; db+=bb*bb; }
    return da>db;
}
// FUNCTION: 0x00532710 std::_Insertion_sort<GraphicsStructures::SpeedTreeInstance**,SpeedTree::FartherFromPoint>
template void std::_Insertion_sort(GraphicsStructures::SpeedTreeInstance**, GraphicsStructures::SpeedTreeInstance**, SpeedTree::FartherFromPoint);
