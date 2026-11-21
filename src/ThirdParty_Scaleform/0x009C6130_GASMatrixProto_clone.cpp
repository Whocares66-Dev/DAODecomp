#include <stddef.h>
namespace GMemory { void* __stdcall Alloc(unsigned); }
struct Input;
struct GMatrix2D { float data[6]; };
struct FUN_00982E20 { bool Test(int); };
struct FUN_00982E40 { void Run(int,int,int); };
struct FUN_009C4CB0 { GMatrix2D Run(Input*); };
struct Object;
struct GASValue { unsigned char type; void FUN_00983360(); void FUN_00984200(Object*); };
struct Dispatch { void* unk0; void (__fastcall *release)(void*, int); };
class GASMatrixObject {
public:
 int unk0, unk4; Dispatch* unk8; char pad[36];
 static void* operator new(size_t n) throw() { void* p = GMemory::Alloc(n); if (p) { ((int*)p)[1]=0x56471e89; ((unsigned*)p)[2]=0x9fe1234a; } return p; }
 GASMatrixObject(Input*) throw();
 void FUN_009C4DF0(Input*, const GMatrix2D&);
};
class GASMatrixProto { public: static void clone(void*); };
// FUNCTION: 0x009C6130
void GASMatrixProto::clone(void* param) {
 if (!((FUN_00982E20*)param)->Test(15)) { ((FUN_00982E40*)param)->Run((int)"Matrix",0,0); return; }
 int next = ((int*)param)[2];
 FUN_009C4CB0* self = next ? (FUN_009C4CB0*)(next - 16) : 0;
 if (!self) { GASValue* result = ((GASValue**)param)[1]; result->FUN_00983360(); result->type = 0; return; }
 GASMatrixObject* object = new GASMatrixObject(((Input**)param)[6]);

 object->FUN_009C4DF0(((Input**)param)[6], self->Run(((Input**)param)[6]));
 ((GASValue**)param)[1]->FUN_00984200((Object*)object);
 if (object) object->unk8->release(object, 0);
}

