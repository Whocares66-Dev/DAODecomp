typedef struct { void* unk0; } Interface;
typedef struct { void* unk0; void* unk4; int (__thiscall *getType)(void*); } TypeVtable;
typedef struct { TypeVtable* vtable; } TypeObject;
typedef struct { void* unk0; void* unk4; int** (__thiscall *getName)(void*); } ObjectVtable;
typedef struct { ObjectVtable* vtable; int unk4[3]; Interface iface; int unk14; int depth; } Object;
typedef struct { int unk0[2]; TypeObject* object; } Args;
void FUN_00922C50(Interface*, const char*, int);
void __fastcall FUN_0097B5A0(Object*);
class GASTextFieldProto { public: static void removeTextField(Args*); };
// FUNCTION: 0x009236B0
void GASTextFieldProto::removeTextField(Args* args)
{
    if (args->object && args->object->vtable->getType(args->object) == 4) {
        Object* obj = args->object ? (Object*)((char*)args->object - 0x6c) : 0;
        if (obj->depth < 0x4000) {
            FUN_00922C50(&obj->iface, "%s.removeMovieClip() failed - depth must be >= 0\n", **obj->vtable->getName(obj));
            return;
        }
        FUN_0097B5A0(obj);
    }
}
