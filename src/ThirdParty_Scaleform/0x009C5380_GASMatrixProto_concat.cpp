#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
class GMatrix2D { public: float M[2][3]; GMatrix2D& Append(const GMatrix2D&); };
struct FUN_00982E40 { void Run(int,int,int); };
struct FUN_00982E20 { bool Test(int); };
struct FUN_009C4CB0 { GMatrix2D* Run(GMatrix2D*, int); };
struct FUN_009C4DF0 { void Run(int, GMatrix2D*); };
// The partial header declares slot 2 as void; the object type query returns int.
typedef int (__thiscall *TypeQuery)(const GASObjectInterface*);
__forceinline int ObjectType(const GASObjectInterface& iface) {
    return (*reinterpret_cast<TypeQuery* const*>(&iface))[2](&iface);
}
struct GASMatrixObject;
struct Value : GASValue { GASMatrixObject* FUN_00983120(int); };
struct State { Value* FUN_00983430(unsigned); };
class GASMatrixProto { public: static void concat(void*); };
// FUNCTION: 0x009C5380
void GASMatrixProto::concat(void* param_1) {
    if (!((FUN_00982E20*)param_1)->Test(15)) {
        ((FUN_00982E40*)param_1)->Run((int)"Matrix",0,0);
        return;
    }
    int next = ((int*)param_1)[2];
    if (next) {
        FUN_009C4CB0* self = (FUN_009C4CB0*)(next - 16);
        if (self && ((int*)param_1)[7] > 0) {
            GASMatrixObject* other = ((State*)param_1)->FUN_00983430(0)->FUN_00983120(((int*)param_1)[6]);
            if (ObjectType(*reinterpret_cast<GASObjectInterface*>((char*)other + 16)) == 15) {
                GMatrix2D a, b;
                self->Run(&a, ((int*)param_1)[6]);
                a.Append(*((FUN_009C4CB0*)other)->Run(&b, ((int*)param_1)[6]));
                ((FUN_009C4DF0*)self)->Run(((int*)param_1)[6], &a);
            }
        }
    }
}

