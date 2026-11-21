namespace Pathfinding {
struct Vector3 { float x,y,z; };
struct Waypoints {
 int unk0;
 Vector3* first;
 Vector3* last;
 __forceinline int size() const {
  int f = (int)first;
  int n;
  if (f == 0) n = 0; else n = ((int)last - f) / 12;
  return n;
 }
};
class Path {
public:
 int pad0[0x1c];
 Waypoints waypoints;
 void* GetWaypoint(int index);
};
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
  if (s->unk30 < p->waypoints.size()-1) {
   s->unk34 = p->waypoints.size()-1;
   return true;
  }
 }
 ComputeTailLength(s, *holder);
 float d = OctileDistance2D((float*)(*holder)->GetWaypoint(s->unk30), (float*)(*holder)->GetWaypoint((*holder)->waypoints.size()-1));
 float t = s->tailLength;
 if (!(t + 0.25 < d) && d >= t - 0.25) {
  s->unk34 = (*holder)->waypoints.size()-1;
  return false;
 }
 return true;
}



