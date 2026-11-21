class GColor {
public:
 unsigned char red, green, blue, alpha;
 void SetHSV(int hue, int saturation, int value);
};
// FUNCTION: 0x009782C0
void GColor::SetHSV(int hue, int saturation, int value)
{
 unsigned r = value, g = value, b = value;
 if (saturation != 0 && hue > -1) {
  if (hue >= 360) hue += (hue / -360) * 360;
  unsigned i = hue / 60;
  int f = hue % 60;
  unsigned p = ((255 - saturation) * value * 2 + 255U) / 510;
  if (i & 1) {
   unsigned q = ((15300 - f * saturation) * value * 2 + 15300U) / 30600;
   switch (i) {
    case 1: r=q; g=value; b=p; break;
    case 3: r=p; g=q; b=value; break;
    case 5: r=value; g=p; b=q; break;
   }
  } else {
   unsigned t = ((15300 - (60-f) * saturation) * value * 2 + 15300U) / 30600;
   switch (i) {
    case 0: r=value; g=t; b=p; break;
    case 2: r=p; g=value; b=t; break;
    case 4: r=t; g=p; b=value; break;
   }
  }
 }
 blue = r; green = g; red = b;
}
