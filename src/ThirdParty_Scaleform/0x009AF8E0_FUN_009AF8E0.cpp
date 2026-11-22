#include "GRenderer.h"  // verified class header (tools/adopt.py)
struct GMatrix2D { float a,b,c,d,e,f; };
struct GRectF { float x1,y1,x2,y2; };
void FUN_009AF720(GMatrix2D*, const GRectF*, GRectF*);
extern short DAT_00B4F58C[];
struct Color { unsigned char r,g,b,a; Color(unsigned char v, short& target, short value) { target=value; b=v; g=v; r=v; a=v; } Color(const Color& c) { b=c.b; g=c.g; r=c.r; a=c.a; } };
struct Vertices { short a,b,c,d,e,f,g,h; };

typedef struct { char pad[0x14]; GRenderer* renderer; } RenderContext;
// Transforms a rectangle and draws it using the renderer.
// FUNCTION: 0x009AF8E0
bool FUN_009AF8E0(RenderContext** context, GMatrix2D* matrix, const GRectF* rect, void* arg) {
 GRenderer* renderer = (*context)->renderer;
 reinterpret_cast<void (__thiscall *)(GRenderer*, void*)>((*reinterpret_cast<void***>(renderer))[0x68 / 4])(renderer, arg);
 GMatrix2D m;
 m.a=matrix->a; m.b=matrix->b; m.c=matrix->c; m.d=matrix->d; m.e=matrix->e; m.f=matrix->f;
 GRectF r;
 FUN_009AF720(&m,rect,&r);
 renderer->SetMatrix(&m.a);
 Vertices vertices;
 vertices.a=(short)r.x1;
 vertices.b=(short)r.y1;
 vertices.c=(short)r.x2;
 vertices.d=vertices.b;
 vertices.e=vertices.a;
 vertices.f=(short)r.y2;
 vertices.h=vertices.f;
 reinterpret_cast<void (__thiscall *)(GRenderer*, Color)>((*reinterpret_cast<void***>(renderer))[0x58 / 4])(renderer, Color(255, vertices.g, vertices.c));
 reinterpret_cast<void (__thiscall *)(GRenderer*, void*, int, int, int)>((*reinterpret_cast<void***>(renderer))[0x38 / 4])(renderer, &vertices,4,1,0);
 reinterpret_cast<void (__thiscall *)(GRenderer*, void*, int, int, int)>((*reinterpret_cast<void***>(renderer))[0x3C / 4])(renderer, DAT_00B4F58C,6,1,0);
 renderer->DrawIndexedTriList(0,0,6,0,2);
 reinterpret_cast<void (__thiscall *)(GRenderer*, void*, int, int, int)>((*reinterpret_cast<void***>(renderer))[0x38 / 4])(renderer, 0,0,0,0);
 reinterpret_cast<void (__thiscall *)(GRenderer*, void*, int, int, int)>((*reinterpret_cast<void***>(renderer))[0x3C / 4])(renderer, 0,0,0,0);
 renderer->EndSubmitMask();
 return true;
}




