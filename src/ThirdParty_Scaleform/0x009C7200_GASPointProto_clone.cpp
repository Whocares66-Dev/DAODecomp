#include <stddef.h>
namespace GMemory { void* __stdcall Alloc(unsigned); }
struct Input { int pad[30]; int* unk78; };
struct FUN_00982E20 { bool Test(int); };
struct FUN_00982E40 { void Run(int,int,int); };
struct Object;
struct GASValue { unsigned char type; int pad[3]; void FUN_00983360(); void FUN_00984200(Object*); };
struct FUN_009C6730 { void Run(int**, GASValue*); };
struct Dispatch { void* unk0; void (__fastcall *release)(void*, int); };
class GASPointObject { public:
 int unk0, unk4; Dispatch* unk8; int pad[9];
 static void* operator new(size_t n) throw() { void* p = GMemory::Alloc(n); if (p) { ((int*)p)[1]=0x56471e89; ((unsigned*)p)[2]=0x9fe1234a; } return p; }
 GASPointObject(Input*) throw();
 void FUN_009C6770(int**, GASValue*);
};
class GASPointProto { public: static void clone(void*); };
// FUNCTION: 0x009C7200
void GASPointProto::clone(void* param) {
 if (!((FUN_00982E20*)param)->Test(16)) { ((FUN_00982E40*)param)->Run((int)"Point",0,0); return; }
 int next = ((int*)param)[2];
 FUN_009C6730* self = next ? (FUN_009C6730*)(next - 16) : 0;
 GASPointObject* object = new GASPointObject(((Input**)param)[6]);
 GASValue values[2];
 values[0].type = 0; values[1].type = 0;
 int** source = &((Input**)param)[6]->unk78;
 self->Run(source, values);
 object->FUN_009C6770(source, values);
 ((GASValue**)param)[1]->FUN_00984200((Object*)object);
 GASValue* v = values + 2;
 int i = 1;
 do { --v; if (v->type >= 5) v->FUN_00983360(); } while (--i >= 0);
 if (object) object->unk8->release(object, 0);
}


