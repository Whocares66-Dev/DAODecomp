#include <math.h>
struct Point { float x,y; };
struct ArrayData { unsigned size, capacity, unk8; Point** pages; unsigned growth; void FUN_00947070(unsigned); };
struct Counter { int unk0, count; };
struct Context { float tolerance; int unk4; ArrayData points; char pad1C[0x14]; Counter* counter; };
struct Params { int unk0; float radius; int mode; char padC[8]; float unk14;
 void FUN_009CCA40(Context*, float,float,float,float,float,float);
 void FUN_009CCC40(Context*, Point*,Point*,Point*,float,float,float,float,int,float,float,float);
};
void __fastcall FUN_009CCA40(Params*, void*, Context*, float,float,float,float,float,float);
void __fastcall FUN_009CCC40(Params*, void*, Context*, Point*,Point*,Point*,float,float,float,float,int,float,float,float);
__forceinline float Min(float a,float b) { return a < b ? a : b; }
__forceinline bool Intersect(float ax,float ay,float bx,float by,float cx,float cy,float dx,float dy,float* x,float* y,float epsilon) {
 float cross=(dy-cy)*(bx-ax)-(dx-cx)*(by-ay);
 if ((float)fabs(cross) < epsilon) return false;
 float numerator=(ay-cy)*(dx-cx)-(ax-cx)*(dy-cy);
 float t=numerator/cross;
 *x=t*(bx-ax)+ax;
 *y=t*(by-ay)+ay;
 return true;
}
__forceinline void Append(Context* ctx,float x,float y) {
 Point p={x,y};
 ArrayData* arr=&ctx->points;
 unsigned page=arr->size>>8; if(page>=arr->capacity) arr->FUN_00947070(page);
 arr->pages[page][arr->size&255]=p; ++arr->size; ++ctx->counter->count;
}
// Computes the join between consecutive offset line segments.
// FUNCTION: 0x009CD510
void __fastcall FUN_009CD510(Params* self, void*, Context* ctx, Point* a, Point* b, Point* c, float len1, float len2)
{
 float tolerance = (len2 + len1) * 0.009999999776482582;
 float x1 = self->radius * (b->y-a->y)/len1;
 float y1 = (a->x-b->x)*self->radius/len1;
 float x2 = self->radius * (c->y-b->y)/len2;
 float y2 = (b->x-c->x)*self->radius/len2;
 if ((float)((c->x-b->x)*(b->y-a->y)-(b->x-a->x)*(c->y-b->y)) > 0.0f) {
  self->FUN_009CCC40(ctx,a,b,c,x1,y1,x2,y2,1,Min(len1,len2)/self->radius,tolerance,0.0f); return;
 }
 float x=(x2+x1)*0.5; float y=(y2+y1)*0.5;
 float distance=(float)sqrt(x*x+y*y);
 int mode=self->mode;
 if ((mode==3 || mode==4) && self->radius-distance < ctx->tolerance*0.25*0.5) {
  if (Intersect(a->x+x1,a->y+y1,b->x+x1,b->y+y1,b->x+x2,b->y+y2,c->x+x2,c->y+y2,&x,&y,tolerance)) {
   Append(ctx,x,y);
  } else {
   Append(ctx,b->x+x1,b->y+y1);
  }
 } else {
  switch (mode) {
  case 0: case 1: case 2:
   self->FUN_009CCC40(ctx,a,b,c,x1,y1,x2,y2,mode,self->unk14,tolerance,distance); return;
  case 3:
   self->FUN_009CCA40(ctx,b->x,b->y,x1,y1,x2,y2); return;
  }
  Append(ctx,b->x+x1,b->y+y1);
  Append(ctx,b->x+x2,b->y+y2);
 }
}
