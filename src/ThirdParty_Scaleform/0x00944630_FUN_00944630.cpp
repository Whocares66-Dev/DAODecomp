#include <math.h>
float FUN_009445E0(float, float, float, float);
// Tests a quadratic curve against a horizontal ray.
// FUNCTION: 0x00944630
bool FUN_00944630(float x1,float y1,float x2,float y2,float x3,float y3,float x,float y) {
 if (!(y >= y1) || !(y < y3)) return false; {
 volatile float v = (y2-y1)*(x-x2)-(y-y2)*(x2-x1);
 int a = v > 0.0f;
 double dx = x-x3, dy = y-y3;
 v = (y3-y2)*dx-(x3-x2)*dy;
 int b = v > 0.0f;
 double d = y3-y1;
 v = d*dx-(x3-x1)*dy;
 int c = v > 0.0f;
 if (a & b & c) return true;
 if ((a ^ 1) & (b ^ 1) & (c ^ 1)) return false;
 v = (y1 - y2*2.0) + y3;
 float t = -1.0f;
 if ((float&)v == 0.0f) { (float&)v = (float)d; if ((float&)v != 0.0f) t = (y-y1)/(float&)v; }
 else t = ((float)sqrt((float)((y2*y2-(y3-y)*y1)-y*2.0*y2+y3*y))+y1-y2)/v;
 return FUN_009445E0(x1,x2,x3,t) < x;
 }
 return false;
}







