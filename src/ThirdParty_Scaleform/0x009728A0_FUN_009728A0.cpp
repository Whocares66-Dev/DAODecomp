#include <math.h>
struct Matrix { float a,b,c,d,e,f; };
struct FUN_009728A0 { char pad0[0x9dc]; float angle; char pad1[4]; float one0, tangent0, zero, tangent1, one1, zero1; void Init(float); };
// Sets the angle and builds a shear matrix from its tangent.
// FUNCTION: 0x009728A0
void FUN_009728A0::Init(float value) {
 angle = value;
 volatile Matrix tmp;
 tmp.b = (float)tan(-value);
 value = (float)tan(0.0);
 tmp.d = value;
 one0=1.0f; tangent0=tmp.b; zero=0.0f; tangent1=tmp.d; one1=1.0f; zero1=0.0f;
}

