#include <math.h>
struct FUN_009CC770_this { float x,y,z; bool FUN_009CC770(float*); };
struct PageTable {
 unsigned count, capacity, unk8; FUN_009CC770_this** pages; char unk10[4]; bool closed;
 void FUN_009CC7E0(bool); void FUN_009EDA30(unsigned);
 __forceinline void clear() { count=0; closed=false; }
 __forceinline FUN_009CC770_this& at(unsigned i) { return pages[i >> 6][i & 63]; }
 __forceinline void append(float x,float y) {
  FUN_009CC770_this p; p.x=x; p.y=y; p.z=0;
  if(count>1 && !at(count-2).FUN_009CC770(&at(count-1).x) && count) --count;
  unsigned page=count>>6; if(page>=capacity) FUN_009EDA30(page);
  pages[page][count & 63]=p; ++count;
 }
};
struct Point2 { float x,y; };
struct Source { char pad[0x14]; Point2** pages; };
struct Path { Source* source; unsigned count, start; int unkC,unk10,kind; };
struct Input { char pad[0x1c]; unsigned count; char pad20[8]; Path** pages; };
struct FUN_009F0C00_this { char pad[0x2c]; PageTable table; int unk44; char pad48[0x10]; int unk58; void FUN_009F0570(); void FUN_009F0C00(Input*,int); };
// Builds point sequences from the selected paths.
// FUNCTION: 0x009F0C00
void FUN_009F0C00_this::FUN_009F0C00(Input* input,int kind) {
 table.clear(); unk44=0; unk58=0;
 for(unsigned i=0;i<input->count;++i) {
  Path* path=&input->pages[i>>6][i&63];
  if((kind<0 || path->kind==kind) && path->count) {
   
   if(table.count) {
    FUN_009CC770_this& last=table.at(table.count-1);
    Point2 p=path->source->pages[path->start>>8][path->start&255];
    float dx=p.x-last.x, dy=p.y-last.y;
    float dist=(float)sqrt(dx*dx+dy*dy);
    if(dist <= 9.999999747378752e-05) { for(unsigned j=1;j<path->count;++j) { unsigned n=path->start+j; Point2 &p=path->source->pages[n>>8][n&255]; table.append(p.x,p.y); } continue; }
    table.FUN_009CC7E0(false); FUN_009F0570(); table.clear();
   }
   for(unsigned j=0;j<path->count;++j) {
    unsigned n=path->start+j; Point2 &p=path->source->pages[n>>8][n&255];
    table.append(p.x,p.y);
   }
  }
 }
 if(table.count>1) { table.FUN_009CC7E0(false); FUN_009F0570(); }
}
