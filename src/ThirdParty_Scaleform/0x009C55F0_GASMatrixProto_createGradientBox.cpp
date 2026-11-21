#include <math.h>
class GMatrix2D { public: float M[2][3]; void SetIdentity(); GMatrix2D& Append(const GMatrix2D&); };
struct FUN_00982E40 { void Run(int,int,int); };
struct FUN_00982E20 { bool Test(int); };
struct GASValue { double FUN_00983A20(int); };
struct State { GASValue* FUN_00983430(unsigned); };
struct GASMatrixObject { void FUN_009C4DF0(int, GMatrix2D*); };
class GASMatrixProto { public: static void createGradientBox(void*); };
// FUNCTION: 0x009C55F0
void GASMatrixProto::createGradientBox(void* p) {
 if (!((FUN_00982E20*)p)->Test(15)) { ((FUN_00982E40*)p)->Run((int)"Matrix",0,0); return; }
 int next = ((int*)p)[2];
 if (next) {
  GASMatrixObject* self = (GASMatrixObject*)(next - 16);
  if (self && ((int*)p)[7] > 1) {
   GMatrix2D m; m.SetIdentity();
   float x = (float)((State*)p)->FUN_00983430(0)->FUN_00983A20(((int*)p)[6]);
   float y = (float)((State*)p)->FUN_00983430(1)->FUN_00983A20(((int*)p)[6]);
   float angle = 0, tx = x * 0.5, ty = y * 0.5;
   if (((int*)p)[7] > 2) {
    angle = (float)((State*)p)->FUN_00983430(2)->FUN_00983A20(((int*)p)[6]);
    if (((int*)p)[7] > 3) {
     tx += (float)((State*)p)->FUN_00983430(3)->FUN_00983A20(((int*)p)[6]);
     if (((int*)p)[7] > 4) ty += (float)((State*)p)->FUN_00983430(4)->FUN_00983A20(((int*)p)[6]);
    }
   }
   x *= 0.0006103515625; y *= 0.0006103515625;
   float c = (float)cos(angle); float s = (float)sin(angle);
   GMatrix2D rot = { c, -s, 0, s, c, 0 };
   m.Append(rot);
   m.M[0][0] *= x; m.M[0][1] *= x; m.M[0][2] *= x;
   m.M[1][0] *= y; m.M[1][1] *= y; m.M[1][2] *= y;
   m.M[0][2] += tx; m.M[1][2] += ty;
   self->FUN_009C4DF0(((int*)p)[6], &m);
  }
 }
}
