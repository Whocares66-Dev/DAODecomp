#include <math.h>
#include <new>
template<class T> struct GPoint { T x,y; };
__forceinline float Round(float v) { return (float)floor((float)(v+0.5)); }
__forceinline void Snap(GPoint<float>& p) { p.x=Round(p.x); p.y=Round(p.y); }
class GMatrix2D { public: void Transform(GPoint<float>*, const GPoint<float>&) const; };
namespace GMemory { void* __stdcall Alloc(unsigned int); }
class GFxDrawingContext { public: int unk0,unk4; unsigned unk8; int padC[33]; static void* operator new(unsigned n) throw() { GFxDrawingContext* v=(GFxDrawingContext*)GMemory::Alloc(n); if(v) { v->unk4=0x56471e89; v->unk8=0x9fe1234a; } return v; } GFxDrawingContext() throw(); void FUN_009DB780(float,float); void FUN_009DB7B0(float,float); void FUN_009DB970(); void FUN_009DBB50(void*); };
class ScaleformObject { public: char pad0[0xc4]; GFxDrawingContext *unkC4; void FUN_009AFA30(float,float,float,float,float*,int,int,void*,GMatrix2D*,GMatrix2D*); };
// Draws rectangles for an underline pattern within a clipping rectangle.
// FUNCTION: 0x009AFA30
void ScaleformObject::FUN_009AFA30(float x,float y,float height,float width,float* clip,int length,int style,void* color,GMatrix2D* m1,GMatrix2D* m2) {
 __declspec(align(64)) struct { union { GPoint<float> raw; double patternWidth; }; GPoint<float> p,q,r,q5,r5; double step,end; } l;
 GPoint<float> ends,origin;
 origin.x = clip[0] >= x ? clip[0] : (clip[2] <= x ? clip[2] : x);
 origin.y = clip[1] >= y ? clip[1] : (clip[3] <= y ? clip[3] : y);
 l.raw.x = x + (float)length;
 if (style != 2) l.raw.y = y + height; else l.raw.y = y + (height + height);
 l.p.x = clip[0] >= l.raw.x ? clip[0] : (clip[2] <= l.raw.x ? clip[2] : l.raw.x);
 l.p.y = clip[1] >= l.raw.y ? clip[1] : (clip[3] <= l.raw.y ? clip[3] : l.raw.y);
 ((volatile GPoint<float>&)ends).x=l.p.x; ((volatile GPoint<float>&)ends).y=l.p.y; Snap(ends);
 if (!unkC4) { GFxDrawingContext *v = new GFxDrawingContext; if (unkC4) ((void (__fastcall **)(GFxDrawingContext*,unsigned))unkC4->unk8)[1](unkC4,0); unkC4=v; }
 unkC4->FUN_009DBB50(color);
 float factor = style == 3 ? 2.0f : 1.0f;
 switch(style) {
 case 1: case 2:
 unkC4->FUN_009DB780(origin.x,origin.y); unkC4->FUN_009DB7B0(ends.x,origin.y); unkC4->FUN_009DB7B0(ends.x,ends.y); unkC4->FUN_009DB7B0(origin.x,ends.y); unkC4->FUN_009DB7B0(origin.x,origin.y); unkC4->FUN_009DB970(); return;
 case 3: case 4: {
 float cur=origin.x; l.end=ends.x; if(ends.x>cur) { l.patternWidth=factor*width; l.step=l.patternWidth+l.patternWidth; do {
 l.p.x=cur; l.p.y=ends.y; m1->Transform(&l.q,l.p); l.p.x=Round(l.q.x); l.p.y=Round(l.q.y); m2->Transform(&l.r,l.p); l.p.x=Round(l.r.x); l.p.y=Round(l.r.y); cur=l.p.x;
 unkC4->FUN_009DB780(l.p.x,origin.y); unkC4->FUN_009DB7B0((float)(l.p.x+l.patternWidth),origin.y); unkC4->FUN_009DB7B0((float)(l.p.x+l.patternWidth),ends.y); unkC4->FUN_009DB7B0(l.p.x,ends.y); unkC4->FUN_009DB7B0(l.p.x,origin.y); unkC4->FUN_009DB970(); cur=(float)(cur+l.step);
 } while(cur<l.end); } return; }
 case 5: { l.step=ends.x; for(int i=0;i<2;++i) { float cursor=i*width+origin.x; if(cursor<l.step) { l.end=width+width; do { l.raw.x=cursor; l.raw.y=origin.y; m1->Transform(&l.q5,l.raw); l.raw.x=Round(l.q5.x); l.raw.y=Round(l.q5.y); m2->Transform(&l.r5,l.raw); l.raw.x=Round(l.r5.x); l.raw.y=Round(l.r5.y); cursor=l.raw.x;
 unkC4->FUN_009DB780(l.raw.x,l.raw.y); unkC4->FUN_009DB7B0(l.raw.x+width,l.raw.y); unkC4->FUN_009DB7B0(l.raw.x+width,l.raw.y+height); unkC4->FUN_009DB7B0(l.raw.x,l.raw.y+height); unkC4->FUN_009DB7B0(l.raw.x,l.raw.y); unkC4->FUN_009DB970(); cursor=(float)(cursor+l.end); } while(cursor<l.step); } origin.y+=height; } }
 }
}

