#include <math.h>
struct FUN_009CC770_this { float x,y,result; bool FUN_009CC770(float*); };
struct PageTable {
 unsigned count, capacity, unk8; FUN_009CC770_this** pages; unsigned unk10; bool closed;
 __forceinline void reset() { count=0; closed=false; }
 void FUN_009EDA30(unsigned); void FUN_009CC7E0(bool);
 __forceinline FUN_009CC770_this& at(unsigned i) { return pages[i>>6][i&63]; }
 __forceinline void push(const FUN_009CC770_this& p) {
  if(count>1 && !at(count-2).FUN_009CC770(&at(count-1).x)) { if(count) --count; }
  unsigned i=count>>6; if(i>=capacity) FUN_009EDA30(i); pages[i][count&63]=p; ++count;
 }
};
struct Point { float x,y; };
struct Source { char pad[0x14]; Point** pages; };
struct Path { Source* source; unsigned count, start; int unkC,unk10, id; };
struct Paths { char pad[0x1c]; unsigned count; char pad20[8]; Path** pages; };
struct FUN_009CDE90_this { char pad[0x18]; PageTable points; void FUN_009CD990(float*, bool); void FUN_009CDE90(Paths*, int, float*, bool); };
// Collects path points and processes each continuous run.
// FUNCTION: 0x009CDE90
void FUN_009CDE90_this::FUN_009CDE90(Paths* paths,int id,float* arg,bool flag) {
 points.reset();
 for(unsigned i=0;i<paths->count;++i) {
  Path* p=&paths->pages[i>>6][i&63];
  if((id<0 || p->id==id) && p->count) {
   if(points.count) {
    FUN_009CC770_this& last=points.at(points.count-1);
    Point first=p->source->pages[p->start>>8][p->start&255];
    float dx=first.x-last.x, dy=first.y-last.y;
    float length=sqrtf(dx*dx+dy*dy);
    if(length<=9.999999747378752e-05) {
     for(unsigned j=1;j<p->count;++j) { unsigned k=p->start+j; Point& v=p->source->pages[k>>8][k&255]; FUN_009CC770_this q={v.x,v.y,0}; points.push(q); }
     continue;
    }
    points.FUN_009CC7E0(!flag); FUN_009CD990(arg,flag); points.reset();
   }
   for(unsigned j=0;j<p->count;++j) { unsigned k=p->start+j; Point& v=p->source->pages[k>>8][k&255]; FUN_009CC770_this q={v.x,v.y,0}; points.push(q); }
  }
 }
 if(points.count>1) { points.FUN_009CC7E0(!flag); FUN_009CD990(arg,flag); }
}

