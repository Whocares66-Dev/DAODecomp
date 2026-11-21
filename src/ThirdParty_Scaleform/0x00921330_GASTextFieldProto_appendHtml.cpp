typedef struct { void* unk0; void* unk4; int (__thiscall *getType)(void*); } TypeVtable;
typedef struct { TypeVtable* vtable; } TypeObject;
class RefObj { public: const char* text; int unk4[2]; int refs; void FUN_009802B0(); };
__forceinline void release(RefObj* p) { --p->refs; if (p->refs == 0) p->FUN_009802B0(); }
class GASEnvironment;
class GASValue { public: int* FUN_00983980(int*, GASEnvironment*, int) const; };
class State;
char* __fastcall FUN_00983430(State*, void*, unsigned);
class Object { public: void FUN_00990FD0(const char*, int, int); };
struct Display { char pad[0x9ca]; char dirty; };
struct TextFieldVtable { void* pad[16]; Display* (__thiscall *getDisplay)(void*); };
struct TextField { TextFieldVtable* vtable; char pad[0x98]; Object* text; char padA0[0x2c]; int** unkCC; };
struct Args { int unk0[2]; TypeObject* object; int unkC[3]; GASEnvironment* env; int count; };
class GASTextFieldProto { public: static void appendHtml(Args*); };
// FUNCTION: 0x00921330
void GASTextFieldProto::appendHtml(Args* args)
{
    if (args->object && args->object->vtable->getType(args->object) == 4) {
        TextField* field = args->object ? (TextField*)((char*)args->object - 0x6c) : 0;
        if ((!field->unkCC || !*field->unkCC) && args->count >= 1) {
            RefObj* str;

            ((GASValue*)((char* (__thiscall *)(State*, unsigned))FUN_00983430)((State*)args, 0))->FUN_00983980((int*)&str, args->env, -1);
            field->text->FUN_00990FD0(str->text, -1, 0);
            Display* display = field->vtable->getDisplay(field);
            if (display) display->dirty = 1;
            release(str);
        }
    }
}




