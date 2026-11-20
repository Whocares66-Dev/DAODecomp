#include <math.h>
class GColor { public: static void __stdcall ConvertRGBToHSI(double, double, double, double*, double*, double*); };
// FUNCTION: 0x00978D60
void __stdcall GColor::ConvertRGBToHSI(double r, double g, double b, double* h, double* s, double* i)
{
    double intensity = (r + g + b) / 3.0;
    double saturation;
    if (intensity == 0.0) saturation = 1.0;
    else { double m = r < g ? r : g; if (!(b > m)) m = b; saturation = 1.0 - m / intensity; }
    double hue = 0.0;
    if (r == g && g == b) { hue = 0.0; } else {
        hue = acos((r - g + r - b) * 0.5 / sqrt((r-g)*(r-g) + (r-b)*(g-b)));
        if (!(g > b)) hue = 0.6366197723675814 - hue;
    }
    *h = hue; *s = saturation; *i = intensity;
}



