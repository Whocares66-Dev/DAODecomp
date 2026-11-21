#include <intrin.h>
typedef struct { void* unk0; void* unk4; int (__thiscall *getType)(void*); } TypeVtable;
typedef struct { TypeVtable* vtable; } TypeObject;
class RefObj { public: int text; int unk4[2]; int refs; void FUN_009802B0(); };
class GASEnvironment;
class GASValue { public: int* FUN_00983980(RefObj**, GASEnvironment*, int) const; };
class ScaleformUnknown { public: void FUN_00990F30(int, int); };
struct Args { int unk0[2]; TypeObject* object; int unkC[3]; GASEnvironment* env; int count; };
GASValue* __fastcall FUN_00983430(Args*, void*, unsigned);
struct TextResult { char pad[0x9ca]; char dirty; };
struct Object;
struct ObjectVtable { void* slots[16]; TextResult* (__thiscall *getResult)(Object*); };
struct Object { ObjectVtable* vtable; char pad4[0x98]; ScaleformUnknown* text; char padA0[0x2c]; int* unkCC; };
__forceinline void Release(RefObj* str) { --str->refs; _ReadWriteBarrier(); if (str->refs == 0) str->FUN_009802B0(); }
class GASTextFieldProto { public: static void appendText(Args*); };
// FUNCTION: 0x00921280
void GASTextFieldProto::appendText(Args* args)
{
    if (args->object && args->object->vtable->getType(args->object) == 4) {
        Object* obj = args->object ? (Object*)((char*)args->object - 0x6c) : 0;
        if ((!obj->unkCC || !*obj->unkCC) && args->count >= 1) {
            RefObj* str;
            ((GASValue* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 0)->FUN_00983980(&str, args->env, -1);
            obj->text->FUN_00990F30(str->text, -1);
            TextResult* result = obj->vtable->getResult(obj);
            if (result) result->dirty = 1;
            Release(str);
        }
    }
}





