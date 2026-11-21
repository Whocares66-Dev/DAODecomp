#include <stddef.h>
namespace GMemory { void* __stdcall Alloc(unsigned); }
struct Input;
struct Object;
struct FUN_00982E20 { bool Test(int); };
struct FUN_00982E40 { void Run(const char*, int, int); };
struct Value { unsigned char type; int pad[3]; void FUN_00983360(); };
struct GASValue { void FUN_00984200(Object*); };
struct ScaleformWrapper { void SetProperties(int, int*); };
struct Dispatch { void* unk0; void (__fastcall *release)(void*, int); };
class GASRectangleObject {
public:
 int unk0, unk4; Dispatch* unk8; char pad[36];
 static void* operator new(size_t n) throw() { void* p = GMemory::Alloc(n); if (p) { ((int*)p)[1]=0x56471e89; ((unsigned*)p)[2]=0x9fe1234a; } return p; }
 GASRectangleObject(Input*) throw();
 void FUN_009A6040(int, int*);
};
class GASRectangleProto { public: static void clone(void*); };
// FUNCTION: 0x009A7A70
void GASRectangleProto::clone(void* param) {
 if (!((FUN_00982E20*)param)->Test(0x11)) { ((FUN_00982E40*)param)->Run("Rectangle",0,0); return; }
 int next = ((int*)param)[2];
 ScaleformWrapper* self = next ? (ScaleformWrapper*)(next - 16) : 0;
 GASRectangleObject* object = new GASRectangleObject(((Input**)param)[6]);
 Value values[4];
 values[0].type=0; values[1].type=0; values[2].type=0; values[3].type=0;
 self->SetProperties(((int*)param)[6]+0x78, (int*)values);
 object->FUN_009A6040(((int*)param)[6]+0x78, (int*)values);
 ((GASValue**)param)[1]->FUN_00984200((Object*)object);
 Value* v = values + 4; int i = 3; do { --v; if (v->type >= 5) v->FUN_00983360(); } while (--i >= 0);
 if (object) object->unk8->release(object, 0);
}


