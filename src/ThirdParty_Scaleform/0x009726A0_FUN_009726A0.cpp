#include <math.h>
struct Rect { float a,b,c,d; };
struct Flags { char pad[7]; unsigned char flags, x, y, z, w; };
class FUN_009726A0_Class {
public:
 char pad[0x44]; unsigned width, margin;
 unsigned FUN_00972670(unsigned);
 bool FUN_009726A0(Rect*, unsigned, float, Flags*, float);
};
// Computes whether the scaled range fits the available width.
// FUNCTION: 0x009726A0
bool FUN_009726A0_Class::FUN_009726A0(Rect* r, unsigned n, float scale, Flags* f, float factor) {
 if (f->x || f->y || f->w) return true;
 unsigned v = (unsigned)(n * scale + 0.5);
 if (!(f->flags & 1)) v = FUN_00972670(v);
 float size = (float)v;
 float hi = (float)ceil((float)(r->d * size * 0.0009765625));
 float lo = (float)floor((float)(r->b * size * 0.0009765625));
 unsigned count = (unsigned)hi - (unsigned)lo + 1;
 return (float)count < (float)(width - margin * 2) * factor;
}

