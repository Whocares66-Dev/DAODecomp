#include <math.h>
__forceinline bool finiteValue(double d) {
 union { double d; unsigned __int64 q; } bits;
 bits.d=d;
 return (bits.q & 0x7ff0000000000000ui64) != 0x7ff0000000000000ui64;
}
struct Value {
 unsigned char type; char pad[3]; int value;
 double FUN_00983A20(void*);
 unsigned FUN_00983CF0(void*);
};
// Converts a numeric value to an unsigned 32-bit integer with modular reduction.
// FUNCTION: 0x00983CF0
unsigned Value::FUN_00983CF0(void* arg) {
 if (type == 4) return value;
 double d = FUN_00983A20(arg);
 double original = d;
 if (d != 0.0 && finiteValue(d)) {
   if (d >= 0.0) {
    if (d <= 4294967295.0) return (unsigned)d;
   } else d = -d;
   unsigned result = (unsigned)fmod(floor(d), 4294967296.0);
   if (original < 0.0) result = -result;
   return result;
 }
 return 0;
}
