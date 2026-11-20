struct GMatrix2D { float a,b,c,d,e,f; };
struct GRectF { float x1,y1,x2,y2; };
void FUN_009AF720(GMatrix2D*, const GRectF*, GRectF*);
extern short DAT_00B4F58C[];
struct Color { unsigned char r,g,b,a; Color(unsigned char v) { b=v; g=v; r=v; a=v; } Color(const Color& c) { b=c.b; g=c.g; r=c.r; a=c.a; } };
struct Vertices { short a,b,c,d,e,f,g,h; };
struct GRenderer {
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18();
 virtual void f1c(GMatrix2D*); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34();
 virtual void f38(void*,int,int,int); virtual void f3c(void*,int,int,int); virtual void f40(); virtual void f44(int,int,int,int,int); virtual void f48(); virtual void f4c(); virtual void f50(); virtual void f54();
 virtual void f58(Color); virtual void f5c(); virtual void f60(); virtual void f64(); virtual void f68(void*); virtual void f6c();
};
typedef struct { char pad[0x14]; GRenderer* renderer; } RenderContext;
// Transforms a rectangle and draws it using the renderer.
// FUNCTION: 0x009AF8E0
bool FUN_009AF8E0(RenderContext** context, GMatrix2D* matrix, const GRectF* rect, void* arg) {
 GRenderer* renderer = (*context)->renderer;
 renderer->f68(arg);
 GMatrix2D m;
 m.a=matrix->a; m.b=matrix->b; m.c=matrix->c; m.d=matrix->d; m.e=matrix->e; m.f=matrix->f;
 GRectF r;
 FUN_009AF720(&m,rect,&r);
 renderer->f1c(&m);
 Vertices vertices;
 vertices.a=(short)r.x1;
 vertices.b=(short)r.y1;
 vertices.c=(short)r.x2;
 vertices.d=vertices.b;
 vertices.e=vertices.a;
 vertices.f=(short)r.y2;
 vertices.g=vertices.c;
 vertices.h=vertices.f;
 renderer->f58(Color(255));
 renderer->f38(&vertices,4,1,0);
 renderer->f3c(DAT_00B4F58C,6,1,0);
 renderer->f44(0,0,6,0,2);
 renderer->f38(0,0,0,0);
 renderer->f3c(0,0,0,0);
 renderer->f6c();
 return true;
}




