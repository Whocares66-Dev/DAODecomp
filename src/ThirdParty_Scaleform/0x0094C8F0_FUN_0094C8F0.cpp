#include "GRenderer.h"  // verified class header (tools/adopt.py)
struct GRect { float x1,y1,x2,y2; };
struct GMatrix2D { float m[6]; void SetIdentity(); void EncloseTransform(GRect*, GRect*); };
struct Cxform { int v[8]; Cxform(); };
struct AnonymousThis {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void* f16();
 char pad4[0x64]; unsigned short unk68;
 void FUN_0097B100(Cxform*); void FUN_0097B040(GMatrix2D*); int FUN_0097B140();
};
struct Context { int pad[7]; int flags; };
struct Color { int v[8]; };
struct Params { Context** context; int a,b; GMatrix2D matrix; Color color; int c,d,e; };
struct GFxShapeBase {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(int*,int*,int*,int*);
 GRect bounds; char pad14[0x18]; unsigned char flags;
 void Display(Params*, bool, AnonymousThis*);
 void FUN_0094C8F0(Context**, AnonymousThis*);
};
// Builds display parameters and draws the shape if it intersects the viewport.
// FUNCTION: 0x0094C8F0
void GFxShapeBase::FUN_0094C8F0(Context** context, AnonymousThis* display) {
 Cxform color;
 display->FUN_0097B100(&color);
 GMatrix2D matrix;
 matrix.SetIdentity();
 display->FUN_0097B040(&matrix);
 int c = display->FUN_0097B140();
 Params p;
 p.context = context; p.a=0; p.b=0; for (int i=0;i<6;i++) p.matrix.m[i]=matrix.m[i]; p.color=*(Color*)&color; p.c=c; p.d=0; p.e=0;
 if (flags & 0x10) {
  GRect& rect = *(GRect*)&matrix;
  p.matrix.EncloseTransform(&rect, &bounds);
  float* viewport = (float*)((char*)display->f16()+0x88);
  if (!(viewport[3] >= rect.y1 && rect.y2 >= viewport[1] && rect.x2 >= viewport[0] && viewport[2] >= rect.x1) && !((*context)->flags & 0x100)) return;
 }
 if (flags & 0x40) f13(&p.a,&p.d,&p.b,&p.e);
 Display(&p, display->unk68 > 0, display);
}




