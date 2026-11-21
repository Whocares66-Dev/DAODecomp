class GColor {
public:
 unsigned char red, green, blue, alpha;
 void GetHSV(int*, int*, int*) const;
};
// FUNCTION: 0x009785E0
void GColor::GetHSV(int* h, int* s, int* v) const {
 unsigned b = red, r = blue, g = green;
 unsigned max = r; int which = 0;
 if (g > max) { max = g; which = 1; }
 if (b > max) { max = b; which = 2; }
 unsigned min = r;
 if (g < min) min = g;
 if (b < min) min = b;
 int delta = max - min;
 *v = max;
 unsigned sat = max ? (delta * 510 + max) / (max * 2) : 0;
 *s = sat;
 if (!sat) { *h = 0; return; }
 switch(which) {
 case 0:
  if ((int)g >= (int)b) *h = (delta + ((int)g - (int)b)*120)/(delta*2);
  else *h = (delta + (delta - (int)b + (int)g)*120)/(delta*2)+300;
  break;
 case 1:
  if ((int)b > (int)r) *h = (delta + ((int)b - (int)r)*120)/(delta*2)+120;
  else *h = (delta + (delta - (int)r + (int)b)*120)/(delta*2)+60;
  break;
 case 2:
  if ((int)r > (int)g) *h = (delta + ((int)r - (int)g)*120)/(delta*2)+240;
  else *h = (delta + (delta - (int)g + (int)r)*120)/(delta*2)+180;
  break;
 }
}
