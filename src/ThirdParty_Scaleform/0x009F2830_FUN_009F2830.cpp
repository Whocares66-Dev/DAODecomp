#include <math.h>
struct Vertex { float x,y; unsigned data; };
float FUN_009F19C0(const float*, const float*, const float*);
// Insets a triangle and collapses degenerate triangles.
// FUNCTION: 0x009F2830
bool FUN_009F2830(float* a, float* b, float* c, float amount, float epsilon)
{
    bool result = true;
    __declspec(align(8)) double dx1 = b[0]-a[0];
    float x1 = (float)dx1;
    double dy1 = b[1]-a[1];
    float y1 = (float)dy1;
    float l1 = (float)sqrt(x1*x1+y1*y1);
    double dx2 = c[0]-b[0];
    float x2 = (float)dx2;
    double dy2 = c[1]-b[1];
    float y2 = (float)dy2;
    float l2 = (float)sqrt(x2*x2+y2*y2);
    double dx3 = a[0]-c[0];
    float x3 = (float)dx3;
    double dy3 = a[1]-c[1];
    float y3 = (float)dy3;
    float l3 = (float)sqrt(x3*x3+y3*y3);
    float s = (float)((l1+l2+l3)*0.5);
    float radius = (float)sqrt(((s-l1)*(s-l2)*(s-l3))/s);
    if (radius < 0.01) {
        float t = FUN_009F19C0(a,b,c);
        if (t > 0.0f && t < 1.0f) {
            *(Vertex*)b=*(Vertex*)c;
            *(Vertex*)a=*(Vertex*)b;
        } else {
            t=FUN_009F19C0(b,c,a);
            if (t > 0.0f && t < 1.0f) {
                *(Vertex*)c=*(Vertex*)a;
                *(Vertex*)b=*(Vertex*)c;
            } else {
                *(Vertex*)a=*(Vertex*)b;
                *(Vertex*)c=*(Vertex*)a;
            }
        }
        return false;
    }
    if (amount < -radius) { amount = -radius; result = false; }
    float ox1 = (float)(dy1*amount/l1), oy1 = (float)(dx1*amount/l1);
    float ox2 = (float)(dy2*amount/l2), oy2 = (float)(dx2*amount/l2);
    float ox3 = (float)(dy3*amount/l3), oy3 = (float)(dx3*amount/l3);
    struct { float a1,b1,b2,c2,c3,a3; } px,py;
    px.a1=a[0]+ox1; py.a1=a[1]-oy1; px.b1=b[0]+ox1; py.b1=b[1]-oy1;
    px.b2=b[0]+ox2; py.b2=b[1]-oy2; px.c2=c[0]+ox2; py.c2=c[1]-oy2;
    px.c3=c[0]+ox3; py.c3=c[1]-oy3; px.a3=a[0]+ox3; py.a3=a[1]-oy3;
    double vx3=px.a3-px.c3, vy1=py.b1-py.a1, vy3=py.a3-py.c3, vx1=px.b1-px.a1;
    float det=(float)(vy1*vx3-vx1*vy3);
    if ((float)fabs(det) < epsilon) {
        a[0]=(float)(px.a3*0.25+px.c3*0.25+px.a1*0.25+px.b1*0.25);
        a[1]=(float)(py.a3*0.25+py.c3*0.25+py.a1*0.25+py.b1*0.25);
    } else {
        float t=(float)((float)((py.c3-py.a1)*vx1-(px.c3-px.a1)*vy1)/det);
        a[0]=(float)(px.c3+t*vx3); a[1]=(float)(py.c3+t*vy3);
    }
    double vy2=py.c2-py.b2, vx2=px.c2-px.b2;
    float det2=(float)(vy2*vx1-vx2*vy1);
    if ((float)fabs(det2) < epsilon) {
        b[0]=(float)(px.b1*0.25+px.a1*0.25+px.b2*0.25+px.c2*0.25);
        b[1]=(float)(py.b1*0.25+py.a1*0.25+py.b2*0.25+py.c2*0.25);
    } else {
        float t=(float)((float)((py.a1-py.b2)*vx2-(px.a1-px.b2)*vy2)/det2);
        b[0]=(float)(px.a1+t*vx1); b[1]=(float)(py.a1+t*vy1);
    }
    float det3=(float)(vx2*vy3-vy2*vx3);
    if ((float)fabs(det3) < epsilon) {
        c[0]=(float)(px.c2*0.25+px.b2*0.25+px.c3*0.25+px.a3*0.25);
        c[1]=(float)(py.c2*0.25+py.b2*0.25+py.c3*0.25+py.a3*0.25);
    } else {
        float t=(float)((float)((py.b2-py.c3)*vx3-(px.b2-px.c3)*vy3)/det3);
        c[0]=(float)(px.b2+t*vx2); c[1]=(float)(py.b2+t*vy2);
    }
    return result;
}

