#include <math.h>
struct Point { float x, y; };
struct Path { unsigned unk0, count, start; char pad[12]; };
typedef struct {
 char pad0[0x14]; Point **points; char pad18[4]; unsigned count; char pad20[8]; Path **paths;
 void FUN_009D59B0(float tolerance);
} Unnamed;
// Replaces adjacent points that lie within the supplied distance.
// FUNCTION: 0x009D59B0
void Unnamed::FUN_009D59B0(float tolerance) {
 for (unsigned i=0; i<count; ++i) {
  Path &path=paths[i>>6][i&63];
  if (path.count>2) {
   unsigned start=path.start;
   unsigned end=path.count-1;
   Point prev=points[start>>8][start&255];
   for (unsigned j=1; j<end; ++j) {
    unsigned index=start+j;
    Point &p=points[index>>8][index&255];
    if (fabsf(p.x-prev.x)+fabsf(p.y-prev.y)>=tolerance) prev=p;
    else p=prev;
   }
   unsigned index=start+end;
   prev=points[index>>8][index&255];
   index=start+end-1;
   Point &p=points[index>>8][index&255];
   if (fabsf(p.x-prev.x)+fabsf(p.y-prev.y)<tolerance) p=prev;
  }
 }
}




