#include <math.h>
class GMatrix2D { public: float M[2][3]; GMatrix2D& Append(const GMatrix2D&); };
struct FUN_00982E40 { void Run(int,int,int); };
struct FUN_00982E20 { bool Test(int); };
struct GASValue { double FUN_00983A20(int); };
struct State { GASValue* FUN_00983430(unsigned); };
struct GASMatrixObject { GMatrix2D* FUN_009C4CB0(GMatrix2D*, int); void FUN_009C4DF0(int, GMatrix2D*); };
class GASMatrixProto { public: static void rotate(void*); };
// FUNCTION: 0x009C5900
void GASMatrixProto::rotate(void* p) {
 if (!((FUN_00982E20*)p)->Test(15)) { ((FUN_00982E40*)p)->Run((int)"Matrix",0,0); return; }
 int next = ((int*)p)[2];
 if (next) {
  GASMatrixObject* self = (GASMatrixObject*)(next - 16);
  if (self && ((int*)p)[7] > 0) {
   float angle = (float)((State*)p)->FUN_00983430(0)->FUN_00983A20(((int*)p)[6]);
   GMatrix2D matrix;
   self->FUN_009C4CB0(&matrix, ((int*)p)[6]);
   float c = (float)cos(angle);
   float s = (float)sin(angle);
   GMatrix2D rot = { c, -s, 0, s, c, 0 };
   matrix.Append(rot);
   self->FUN_009C4DF0(((int*)p)[6], &matrix);
  }
 }
}
