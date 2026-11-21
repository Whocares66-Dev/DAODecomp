#include <math.h>
class GColor { public: static void __stdcall ConvertHSIToRGB(double, double, double, double*, double*, double*); };
// FUNCTION: 0x00978760
void __stdcall GColor::ConvertHSIToRGB(double h, double s, double i, double* r, double* g, double* b)
{
 double x,y,z;
 if (h == 0.0) { x=y=z=i; }
 else if (h > 0.0 && h < 2.0943951023931957) {
  h = tan(h - 1.0471975511965979);
  double t = h * (1.0 / sqrt(3.0));
  z = (1.0-s)*i;
  y = (1.5+1.5*t)*i - (1.5*t+0.5)*z;
  x = 3.0*i-y-z;
 } else if (h >= 2.0943951023931957 && h < 4.188790204786391) {
  h = tan(h - 3.141592653589793);
  double t = h * (1.0 / sqrt(3.0));
  x = (1.0-s)*i;
  z = (1.5+1.5*t)*i - (1.5*t+0.5)*x;
  y = 3.0*i-z-x;
 } else {
  h = tan(h - 5.235987755982989);
  double t = h * (1.0 / sqrt(3.0));
  y = (1.0-s)*i;
  x = (1.5+1.5*t)*i - (1.5*t+0.5)*y;
  z = 3.0*i-x-y;
 }
 *r=x; *g=y; *b=z;
}

