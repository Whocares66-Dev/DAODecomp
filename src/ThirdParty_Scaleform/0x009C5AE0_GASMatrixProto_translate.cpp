class GMatrix2D { public: float M[2][3]; };
struct FUN_00982E20 { bool Test(int); };
struct FUN_00982E40 { void Run(int,int,int); };
struct FUN_00983430 { char* Run(unsigned); };
struct FUN_00983A20 { double Run(int); };
struct FUN_009C4CB0 { GMatrix2D* Run(GMatrix2D*,int); };
struct FUN_009C4DF0 { void Run(int,GMatrix2D*); };
class GASMatrixProto { public: static void translate(void*); };
// FUNCTION: 0x009C5AE0
void GASMatrixProto::translate(void* p) {
 if (!((FUN_00982E20*)p)->Test(15)) { ((FUN_00982E40*)p)->Run((int)"Matrix",0,0); return; }
 int next = ((int*)p)[2];
 if (next) {
  FUN_009C4CB0* self = (FUN_009C4CB0*)(next-0x10);
  if (self && ((int*)p)[7] > 1) {
   float x = ((FUN_00983A20*)((FUN_00983430*)p)->Run(0))->Run(((int*)p)[6]);
   float y = ((FUN_00983A20*)((FUN_00983430*)p)->Run(1))->Run(((int*)p)[6]);
   GMatrix2D m;
   self->Run(&m, ((int*)p)[6]);
   m.M[0][2] += x; m.M[1][2] += y;
   ((FUN_009C4DF0*)self)->Run(((int*)p)[6], &m);
  }
 }
}
