#include <math.h>
struct ScaleformValue {
 unsigned char type; char pad[3]; int value;
 double FUN_00983A20(int*);
 int FUN_00983C00(int*);
};
// Converts a value to a 32-bit integer.
// FUNCTION: 0x00983C00
int ScaleformValue::FUN_00983C00(int* p) {
 if (type == 4) return value;
 double d = FUN_00983A20(p);
 if (d != 0.0) {
  union { double d; unsigned __int64 u; } bits;
  bits.d = d;
  unsigned __int64 exp = bits.u & 0x7ff0000000000000ui64;
  int n = 0;
  if (exp != 0x7ff0000000000000ui64) {
   if (d >= -2147483648.0 && d <= 2147483647.0) return (int)d;
   double a = d >= 0.0 ? d : -d;
   n = (unsigned int)fmod(floor(a), 4294967296.0);
   if (d < 0.0) n = -n;
   return n;
  }
 }
 return 0;
}


