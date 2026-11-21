class GMatrix2D { public: float M[2][3]; };
struct FUN_00982E20 { bool Test(int); };
struct FUN_00982E40 { void Run(int,int,int); };
struct GASValue { double FUN_00983A20(int); };
struct State { GASValue* FUN_00983430(unsigned); };
struct GASMatrixObject { GMatrix2D* FUN_009C4CB0(GMatrix2D*, int); void FUN_009C4DF0(int, GMatrix2D*); };
class GASMatrixProto { public: static void scale(void*); };
// FUNCTION: 0x009C59F0
void GASMatrixProto::scale(void* p) {
 if (!((FUN_00982E20*)p)->Test(15)) { ((FUN_00982E40*)p)->Run((int)"Matrix",0,0); return; }
 int next = ((int*)p)[2];
 if (next) {
  GASMatrixObject* self = (GASMatrixObject*)(next - 16);
  if (self && ((int*)p)[7] > 1) {
   float x = (float)((State*)p)->FUN_00983430(0)->FUN_00983A20(((int*)p)[6]);
   float y = (float)((State*)p)->FUN_00983430(1)->FUN_00983A20(((int*)p)[6]);
   GMatrix2D m;
   self->FUN_009C4CB0(&m, ((int*)p)[6]);
   m.M[0][0] *= x; m.M[0][1] *= x; m.M[0][2] *= x;
   m.M[1][0] *= y; m.M[1][1] *= y; m.M[1][2] *= y;
   self->FUN_009C4DF0(((int*)p)[6], &m);
  }
 }
}
