#include "Pathfinding/Path.h"  // verified class header (tools/adopt.py)
namespace Pathfinding {
__forceinline int WaypointCount(const ECBase::ECDynArray<Vector3>& waypoints) {
 int f = (int)waypoints.RawFirst();
 int n;
 if (f == 0) n = 0; else n = ((int)waypoints.RawLast() - f) / 12;
 return n;
}
struct PathfinderTailState {
 char unk0;
 char flag1;
 char pad2[0x2e];
 int unk30;
 int unk34;
 float tailLength;
};
class Pathfinder {
public:
 bool TailCollapsible(PathfinderTailState* s, Path** holder);
 void ComputeTailLength(PathfinderTailState* state, Path* path);
 float OctileDistance2D(float* a, float* b);
};
}
// FUNCTION: 0x00A4CEE0
bool Pathfinding::Pathfinder::TailCollapsible(PathfinderTailState* s, Path** holder) {
 if (s->flag1) {
  Path* p = *holder;
  if (s->unk30 < WaypointCount(p->waypoints)-1) {
   s->unk34 = WaypointCount(p->waypoints)-1;
   return true;
  }
 }
 ComputeTailLength(s, *holder);
 float d = OctileDistance2D((float*)(*holder)->GetWaypoint(s->unk30), (float*)(*holder)->GetWaypoint(WaypointCount((*holder)->waypoints)-1));
 float t = s->tailLength;
 if (!(t + 0.25 < d) && d >= t - 0.25) {
  s->unk34 = WaypointCount((*holder)->waypoints)-1;
  return false;
 }
 return true;
}



