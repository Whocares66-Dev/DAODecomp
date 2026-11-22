struct Triangle { unsigned a,b,c; Triangle(unsigned x,unsigned y,unsigned z):a(x),b(y),c(z) {} };
struct PageTable { unsigned count, capacity; int unk8; Triangle** pages; int unk10; void FUN_009EDA30(unsigned); void Append(Triangle v) { unsigned i=count>>6; if(i>=capacity) FUN_009EDA30(i); pages[i][count&63]=v; ++count; } };
struct Point { float x,y; Point() {} Point(float a,float b): x(a),y(b) {} Point(const Point& p):x(p.x),y(p.y) {} __forceinline Point operator*(float s) const { return Point(x*s,y*s); } };
struct Params { float a,b,unk8,c,d; int pad[8]; bool flag34,flag35,flag36,flag37,flag38; };
struct FUN_009EDAA0_Type {
 int pad0[4]; unsigned color0,color1; int pad18[16]; PageTable triangles; unsigned v0,v1,v2,v3;
 unsigned Add(float,float,unsigned);
 void FUN_009EFCA0(const Point*,const Point*,float,const Params*);
};
// Builds triangle indices around the endpoint and updates the four current vertices.
// FUNCTION: 0x009EFCA0
void FUN_009EDAA0_Type::FUN_009EFCA0(const Point* p1,const Point* p2,float len,const Params* p) {
 struct GeometryTemps { Point a,c; unsigned unk10[8]; Point b,d; unsigned unk40[39]; } u;
 float nx,ny; unsigned t,w,z,v;
 nx=(p2->y-p1->y)/len; ny=(p1->x-p2->x)/len;
 u.a.x=nx*p->a; u.a.y=ny*p->a;
 u.b.x=nx*p->b; u.b.y=ny*p->b;
 u.c.x=nx*p->c; u.c.y=ny*p->c;
 u.d.x=nx*p->d; u.d.y=ny*p->d;
 v=Add(p2->x-u.a.x,p2->y-u.a.y,color0);
 if(p->flag36) w=Add(p2->x-u.c.x,p2->y-u.c.y,~0u); else w=v;
 if(p->flag38) z=Add(p2->x+u.b.x,p2->y+u.b.y,color1); else z=v;
 if(p->flag37) t=Add(p2->x+u.d.x,p2->y+u.d.y,~0u); else t=z;

 if(p->flag34 || p->flag35) {
  triangles.Append(Triangle(v0,z,v));
  triangles.Append(Triangle(v0,v1,z));
 }
 if(p->flag36) {
  triangles.Append(Triangle(v2,v0,v));
  triangles.Append(Triangle(v2,v,w));
 }
 if(p->flag37) {
  triangles.Append(Triangle(v1,t,z));
  triangles.Append(Triangle(v1,v3,t));
 }
 v0=v; v2=w; v1=z; v3=t;
}




