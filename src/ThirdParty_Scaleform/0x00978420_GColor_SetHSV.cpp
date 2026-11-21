class GColor {
public:
 unsigned char red, green, blue, alpha;
 void SetHSV(float hue, float saturation, float value);
};
// FUNCTION: 0x00978420
void GColor::SetHSV(float hue, float saturation, float value)
{
 float r, g, b;
 if (saturation == 0.0f) {
  r = g = b = value;
 } else {
  if (hue == 1.0f) hue = 0.0f;
  else hue = (float)(hue * 6.0);
  int i = (int)hue;
  float f = hue - i;
  float p = value * (1.0f - saturation);
  float q = value * (1.0f - f * saturation);
  float t = value * (1.0f - (1.0f - f) * saturation);
  switch (i) {
   case 0: r=value; g=t; b=p; break;
   case 1: r=q; g=value; b=p; break;
   case 2: r=p; g=value; b=t; break;
   case 3: r=p; g=q; b=value; break;
   case 4: r=t; g=p; b=value; break;
   default: r=value; g=p; b=q; break;
  }
 }
 blue = (unsigned char)(int)(r * 255.0);
 green = (unsigned char)(int)(g * 255.0);
 red = (unsigned char)(int)(b * 255.0);
}


