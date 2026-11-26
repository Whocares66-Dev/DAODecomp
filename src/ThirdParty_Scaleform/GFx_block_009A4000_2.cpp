#include "gfx/GRefCount.h"
#include <new>
#include "GASGlobalContext.h"  // verified class header (tools/adopt.py)

struct GASStringContext { GASGlobalContext* global; };
struct Object;
struct RefOps { void* add; void (__fastcall *release)(Object*, int); };
struct Object { int unk0, unk4; RefOps* unk8; };
struct GASArrayObject : Object { GASArrayObject(GASStringContext*) throw(); };
struct GASValue {
    unsigned int type; int data[3];
    GASValue* FUN_00982B90(Object*);
    void FUN_00983360();
};
struct Interface {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(GASStringContext*, void*, GASValue*, bool*);
};
// Creates an array and passes it to the supplied interface.

struct RefThingCtor { int FUN_00983240(int); };
struct Value { unsigned char type; int data[3]; void* FUN_00983120(int); void FUN_00983360(); };
struct Context { char pad[0x78]; char* unk78; };
struct InputTable { void* pad[13]; bool (__thiscall *get)(void*, char**, char*, Value*); };
struct Input { virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual bool get(char**,char*,Value*); };
struct Obj;
struct ObjTable { void (__thiscall *add)(Obj*); void (__fastcall *release)(Obj*, int); };
struct TypeTable { void* pad[2]; int (__thiscall *get)(void*); };
struct Obj { char pad[8]; ObjTable* table; int unkC; TypeTable* type; char pad14[0x20]; RefThingCtor** entries; int count; void FUN_009B68D0(int, int); };
__forceinline bool lookup(Input* input, char** field, char* p, Value* value) { value->type = 0; return input->get( field, p + 0x12c, value); }
// Removes the matching entry from an array-valued property.

struct RefObj { int unk0[3]; int unkC; void FUN_009802B0(); };
struct Block { int pad0[2]; char* end; char* begin; int pad10[3]; int count; };
struct Buffer { char value; void FUN_00983360(); };
struct Entry { void FUN_00983980(void*, Block*, int); };
struct State { int unk0; Buffer* unk4; int unk8; int unkC; int unk10[2]; Block* block; int unk1C; Entry* FUN_00983430(unsigned); };
void __cdecl FUN_009A44B0(Block*, int, void*, int, int);
// Removes the last entry, clears its buffer, and releases the referenced object.

template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASBitmapData { public: int pad[4]; };
class GASEnvironment;
extern int DAT_00B501A8;
class GASBitmapDataProto : public GASPrototype<GASBitmapData, GASEnvironment>, public GASBitmapData {
public:
    static int vftable;
    static int vftable_at_10;
    GASBitmapDataProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};
// Initializes the bitmap data prototype and its method table.

// From src/ThirdParty_Scaleform/0x009A4200_FUN_009A4200.cpp
// FUNCTION: 0x009A4200
bool FUN_009A4200(GASStringContext* context, Interface* target) {
    if (!target) return false;
    void* mem = GMemory::Alloc(0x48);
    GASArrayObject* array;
    if (mem) {
        array = (GASArrayObject*)mem;
        array->unk4 = 0x56471e89;
        array->unk8 = (RefOps*)0x9fe1234a;
        array = new (array) GASArrayObject(context);
    } else array = 0;
    bool flag = true;
    void* global = (char*)context->global + 0x12c;
    GASValue value;
    target->f30(context, global, value.FUN_00982B90(array), &flag);
    if ((unsigned char)value.type >= 5) value.FUN_00983360();
    if (array) array->unk8->release(array, 0);
    return true;
}

// From src/ThirdParty_Scaleform/0x009A43C0_FUN_009A43C0.cpp
// FUNCTION: 0x009A43C0
bool FUN_009A43C0(Context* ctx, Input* input, int target) {
 if (!input || !target) return false;
 Value value; char* p = ctx->unk78;
 if (lookup(input, &ctx->unk78, p, &value)) {
  Obj* obj = (Obj*)value.FUN_00983120((int)ctx);
  if (obj && obj->type->get(&obj->type) == 7) {
   obj->table->add(obj);
   for (int i = obj->count - 1; i >= 0; --i) {
    RefThingCtor* entry = obj->entries[i];
    if (entry && entry->FUN_00983240((int)ctx) == target) {
     obj->FUN_009B68D0(i, 1);
     obj->table->release(obj, 0);
     if (value.type >= 5) value.FUN_00983360();
     return false;
    }
   }
   obj->table->release(obj, 0);
  }
 }
 if (value.type >= 5) value.FUN_00983360();
 return true;
}

// From src/ThirdParty_Scaleform/0x009A4770_FUN_009A4770.cpp
// FUNCTION: 0x009A4770
void FUN_009A4770(State* volatile state) {
    State* self = state;
    if (self->unk1C >= 1) {
        self->FUN_00983430(0)->FUN_00983980((void*)&state, self->block, -1);
        Block* block = self->block;
        FUN_009A44B0(block, self->unk8, (void*)&state, self->unk1C - 1, ((block->end - block->begin) >> 4) + block->count * 32 - 36);
        Buffer* p = self->unk4;
        p->FUN_00983360();
        p->value = 0;
        RefObj* ref = (RefObj*)(State*&)state;
        if (--ref->unkC == 0) ref->FUN_009802B0();
    }
}

// From src/ThirdParty_Scaleform/0x009A5C50_FUN_009A5C50.cpp
// FUNCTION: 0x009A5C50
GASBitmapDataProto::GASBitmapDataProto(int* a, int b, int c)
    : GASPrototype<GASBitmapData, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASBitmapDataProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASBitmapDataProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B501A8, b);
}
