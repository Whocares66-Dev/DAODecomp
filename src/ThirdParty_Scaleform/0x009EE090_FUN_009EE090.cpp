#include <math.h>
struct Value { float x, y; unsigned z; };
struct Triangle { unsigned a,b,c; };
struct PageTable {
    unsigned count, capacity; int unk8; void** blocks; int grow;
    void FUN_009EDA30(unsigned index);
    __forceinline unsigned vertex(float x,float y,unsigned z) {
        Value v = {x,y,z}; unsigned i = count >> 6;
        if (i >= capacity) FUN_009EDA30(i);
        ((Value*)blocks[i])[count & 63] = v; ++count;
        return ((volatile PageTable*)this)->count-1;
    }
    __forceinline void triangle(unsigned a,unsigned b,unsigned c) {
        Triangle t = {a,b,c}; unsigned i = count >> 6;
        if (i >= capacity) FUN_009EDA30(i);
        ((Triangle*)blocks[i])[count & 63] = t; ++count;
    }
};
struct Params { float a,b,r,c,d,s; int pad[7]; bool f34,f35,f36,f37,f38; };
struct Point { float x,y; };
struct FUN_009EDAA0_Type {
    int pad0[4]; unsigned color1,color2; int pad18[4]; float tolerance; int pad2c[6];
    PageTable buffer, triangles;
    unsigned i6c,i70,i74,i78;
    unsigned Add(float a,float b,unsigned c);
    void FUN_009EE090(Point*,Point*,float,Params*,bool);
};
// Builds a semicircular cap between two points and appends its vertices and triangles.
// FUNCTION: 0x009EE090
void FUN_009EDAA0_Type::FUN_009EE090(Point* p, Point* q, float length, Params* v, bool reverse) {
    float d,c,b,a;
    if (reverse) { a=v->b; b=v->a; c=v->d; d=v->c; }
    else { a=v->a; b=v->b; c=v->c; d=v->d; }
    float dx=(q->y-p->y)/length;
    float dy=(p->x-q->x)/length;
    float ax=a*dx, ay=a*dy, bx=b*dx, by=b*dy;
    float cx=c*dx, cy=c*dy, dx2=d*dx, dy2=d*dy;
    float angle=(float)atan2(-cy,-cx);
    double arc=(float)(angle+3.1415927410125732)-angle;
    double radius=v->s;
    float step=(float)acos((float)(radius/(radius+tolerance*0.25)));
    step=(float)(step*2.0);
    int n=(int)(arc/step)+1;
    step=(float)(arc/n);
    angle=static_cast<const volatile float&>(step)+angle;
    if (reverse) { i6c=i70; i74=i78; }
    else {
        unsigned t=Add(p->x-ax,p->y-ay,color1);
        i70=t; i6c=t;
        if (v->f36 || v->f37) t=Add(p->x-cx,p->y-cy,-1);
        i78=t; i74=t;
    }
    float centerx=(float)((dx2-cx)*0.5+p->x);
    float centery=(float)((dy2-cy)*0.5+p->y);
    float outerCenterX=(float)((bx-ax)*0.5+p->x);
    float outerCenterY=(float)((by-ay)*0.5+p->y);
    for(int i=0; i<n; ++i) {
        dx=(float)cos(angle);
        dy=(float)sin(angle);
        float x=centerx+dx*v->s, y=centery+dy*v->s;
        float x2=outerCenterX+dx*v->r, y2=outerCenterY+dy*v->r;
        unsigned outer;
        if (v->f38) outer=buffer.vertex(x2,y2,reverse?color1:color2);
        else outer=i6c;
        unsigned inner;
        if (v->f36 || v->f37) inner=buffer.vertex(x,y,-1);
        else inner=outer;
        if (reverse) {
            if (v->f34 || v->f35) triangles.triangle(i6c,outer,i70);
            if (v->f36 || v->f37) { triangles.triangle(i6c,i74,inner); triangles.triangle(i6c,inner,outer); }
            i6c=outer; i74=inner;
        } else {
            if (v->f34 || v->f35) triangles.triangle(i6c,i70,outer);
            if (v->f36 || v->f37) { triangles.triangle(i70,i78,inner); triangles.triangle(i70,inner,outer); }
            i70=outer; i78=inner;
        }
        angle=static_cast<const volatile float&>(step)+angle;
    }
}
