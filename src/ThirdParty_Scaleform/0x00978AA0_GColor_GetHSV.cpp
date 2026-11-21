__forceinline float Minimum(float a, float b) { return a < b ? a : b; }
class GColor { public: unsigned char red, green, blue, alpha; void GetHSV(float*, float*, float*) const; };
// FUNCTION: 0x00978AA0
void GColor::GetHSV(float* h, float* s, float* v) const {
 float r = !blue ? 0.0 : blue / 255.0;
 float g = !green ? 0.0 : green / 255.0;
 float b = !red ? 0.0 : red / 255.0;
 float min = Minimum(g,b);
 float minimum = r < min ? r : min;
 float max = b < g ? g : b;
 float maximum = max < r ? r : max;
 float delta = maximum - minimum;
 *v = maximum;
 if (maximum != 0.0) {
 *s = delta / maximum;
 if (*s == 0.0) { *h = 0.0; return; }
 if (r == maximum) *h = (g - b) / delta;
 else if (maximum == g) *h = (b - r) / delta + 2.0;
 else *h = (r - g) / delta + 4.0;
 *h = *h / 6.0;
 if (*h < 0.0) *h += 1.0;
 if (*h > 1.0) *h -= 1.0;
 } else { *s = 0.0; *h = 0.0; }
}

