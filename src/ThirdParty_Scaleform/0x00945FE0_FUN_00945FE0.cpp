extern double DAT_00AF0E48;
struct Curve { float x0,y0,x1,y1,x2,y2; };
extern bool FUN_00944630(float,float,float,float,float,float,float,float);
// Splits a quadratic curve at the given interpolation parameter.

void FUN_00945EC0(float x0, float y0, float x1, float y1, float x2, float y2, float t, float* a, float* b)
{
    float y1copy = y1;
    float ax = x0 + t * (x1 - x0);
    float ay = y0 + t * (y1copy - y0);
    x1 = (x2 - x1) * t + x1;
    y1copy = (y2 - y1copy) * t + y1copy;
    float bx = ax + t * (x1 - ax);
    float by = ay + (y1copy - ay) * t;
    a[0] = x0; a[1] = y0; a[2] = ax; a[3] = ay; a[4] = bx; a[5] = by;
    b[0] = bx; b[1] = by; b[2] = x1; b[3] = y1copy; b[4] = x2; b[5] = y2;
}

// Splits a quadratic curve at its vertical extremum and compares the two crossings.
// FUNCTION: 0x00945FE0
bool FUN_00945FE0(float x0,float y0,float x1,float y1,float x2,float y2,float x,float y)
{
    if (y1 >= y0 && y1 <= y2)
        return FUN_00944630(x0,y0,x1,y1,x2,y2,x,y);
    float t = y1+y1-y0-y2;
    if (t == 0.0f) t = (float)DAT_00AF0E48;
    else t = (y1-y0)/t;
    Curve a,b;
    FUN_00945EC0(x0,y0,x1,y1,x2,y2,t,&a.x0,&b.x0);
    if (a.y0 > a.y2) {
        float tmp=a.x0; a.x0=a.x2; a.x2=tmp;
        tmp=a.y0; a.y0=a.y2; a.y2=tmp;
    }
    if (b.y0 > b.y2) {
        float tmp=b.x0; b.x0=b.x2; b.x2=tmp;
        tmp=b.y0; b.y0=b.y2; b.y2=tmp;
    }
    bool c=FUN_00944630(b.x0,b.y0,b.x1,b.y1,b.x2,b.y2,x,y);
    bool d=FUN_00944630(a.x0,a.y0,a.x1,a.y1,a.x2,a.y2,x,y);
    return d != c;
}

