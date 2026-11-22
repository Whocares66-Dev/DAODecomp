#include <string.h>
struct FUN_009DD370_Object { unsigned size; unsigned unk4; unsigned *data; void Resize(unsigned, int); };
struct Point { float x,y; };
struct Path { int start,end,unk8,unkC; };
struct Data { char pad0[8]; bool rotated; char pad9[3]; FUN_009DD370_Object xs,ys; char pad24[12]; unsigned pointCount; char pad34[8]; Point **points; unsigned unk40; unsigned pathCount; char pad48[8]; Path **paths; char pad54[0xa4]; float minx,miny,maxx,maxy; };
__forceinline unsigned RoundToUInt(float f) { return (unsigned)(f + 0.5); }
// Counts edge crossings and rotates the points when the other axis has fewer crossings.
// FUNCTION: 0x009E5AB0
void __fastcall FUN_009E5AB0(Data *p) {
 float dx=p->maxx-p->minx; p->rotated=false; float dy=p->maxy-p->miny;
 if (dx>0.0f && dy>0.0f && p->pointCount>64) {
  FUN_009DD370_Object *y=&p->ys; y->Resize(66,0); FUN_009DD370_Object *x=&p->xs; x->Resize(66,0);
  memset(y->data,0,y->size*4); memset(x->data,0,x->size*4);
  float sx=(float)(64.0/dx), sy=(float)(64.0/dy);
  for(unsigned i=0;i<p->pathCount;i++) {
   Path *path=&p->paths[i>>6][i&63];
   for(int j=path->start+1;j<=path->end;j++) {
    Point *a=&p->points[(unsigned)(j-1)>>10][(j-1)&1023];
    Point *b=&p->points[(unsigned)j>>10][j&1023];
    unsigned x1=RoundToUInt((a->x-p->minx)*sx), x2=RoundToUInt((b->x-p->minx)*sx);
    if(x1>x2) { unsigned t=x1;x1=x2;x2=t; }
    for(unsigned k=x1;k<x2;k++) p->xs.data[k]++;
    unsigned y1=RoundToUInt((a->y-p->miny)*sy), y2=RoundToUInt((b->y-p->miny)*sy);
    if(y1>y2) { unsigned t=y1;y1=y2;y2=t; }
    for(unsigned k=y1;k<y2;k++) p->ys.data[k]++;
   }
  }
  unsigned xsum=0,ysum=0;
  for(unsigned i=0;i<64;i+=4) { xsum+=p->xs.data[i]+p->xs.data[i+1]+p->xs.data[i+3]+p->xs.data[i+2]; ysum+=p->ys.data[i+2]+p->ys.data[i+3]+p->ys.data[i]+p->ys.data[i+1]; }
  if(xsum<ysum) {
   for(unsigned i=0;i<p->pointCount;i++) { Point *a=&p->points[i>>10][i&1023]; dy=a->x; a->x=-a->y; a->y=dy; }
   float t=p->minx; p->rotated=true; p->minx=-p->miny; p->miny=t;
   t=p->maxx; p->maxx=-p->maxy; p->maxy=t;
   t=p->minx; p->minx=p->maxx; p->maxx=t;
  }
 }
}







