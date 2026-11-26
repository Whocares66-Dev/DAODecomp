#include "GASObjectInterface.h"
#include <windows.h>

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
namespace GUTF8Util { void __stdcall DecodeString(unsigned short*, const char*, int); }
struct TypeObject;
struct TypeVtable { void* a; void* b; int (__thiscall *getType)(TypeObject*); };
struct TypeObject { TypeVtable* vtable; };
struct Args { int pad[2]; TypeObject* object; int padC[3]; GASEnvironment* env; int count; };
class RefObj { public: const char* text; int unk4[2]; int refs; void FUN_009802B0(); };
struct ScaleformStringRef { RefObj* node; int GetLengthCached(); };
struct GASValueEx : GASValue { int* FUN_00983980(RefObj**, GASEnvironment*, int) const; double FUN_00983A20(GASEnvironment*); };
GASValueEx* __fastcall FUN_00983430(Args*, void*, unsigned);
struct GFxTextParagraphFormat; struct GFxTextFormat;
struct ScaleformObject { void FUN_00999880(unsigned, bool); };
struct FormatData { char pad[0x20]; GFxTextParagraphFormat* paragraph; GFxTextFormat* format; int FUN_009884B0(); bool FUN_0098A530(GFxTextFormat**, GFxTextParagraphFormat**, int); };
struct FUN_00990DC0_Object { char pad[0x10]; FormatData* formats; char pad14[0x108]; ScaleformObject* editor; void FUN_00991030(unsigned short*, unsigned, unsigned, int); void FUN_00990DC0(GFxTextFormat*, void*, int); };
void __fastcall FUN_00990DF0(FUN_00990DC0_Object*, void*, GFxTextParagraphFormat*, int, int);
struct Interface { char pad[0x9c]; FUN_00990DC0_Object* text; char padA0[0x2c]; int* unkCC; };
void __fastcall FUN_0091FE10(Interface*);
__forceinline void Release(RefObj* str) { --str->refs; _ReadWriteBarrier(); if (str->refs == 0) str->FUN_009802B0(); }
class GASTextFieldProto { public: static void replaceText(Args*); };

extern int DAT_00ADEF14;
typedef void (__thiscall *RetainFn)(void*);
typedef void (__fastcall *ReleaseFn)(void*, int);
struct Functions { RetainFn retain; ReleaseFn release; };
struct Data { int unk0; int unk4; Functions* unk8; void FUN_00998DD0(int*, int); };
struct Inner { char pad0[0x1c]; Data* unk1C; };
struct Outer { char pad0[0x11c]; Inner* unk11C; };
struct Result { char pad0[0x9ca]; char unk9CA; };

class GFxEditTextCharacter {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
 virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
 virtual Result* v16();
 char pad4[0x98]; Outer* unk9C;
 void FUN_009220B0();
};
// Retains the associated object while updating its state and marking the returned object.

namespace GMemory { void __stdcall Free(void*); }
struct Ref { int unk0; int unk4; LONG count; };
struct Callback;
struct CallbackTable { void* unk0; void (__fastcall *invoke)(Callback*, int); };
struct Callback { int unk0; int unk4; CallbackTable* unk8; };
struct Context { Callback* unk0; Ref* unk4; Ref* unk8; };
// Releases two references and invokes the optional callback.

struct RefObject {
    int unk0, unk4;
    void (__thiscall **unk8)(RefObject*);
};
struct Pair { int a, b; };
struct Value {
    Pair pair;
    RefObject* unk8;
    int unkC, unk10;
};
// Copies the fields and retains the referenced object.

// From src/ThirdParty_Scaleform/0x00920E70_GASTextFieldProto_replaceText.cpp
// FUNCTION: 0x00920E70
void GASTextFieldProto::replaceText(Args* args) {
 unsigned short buffer[1024];
 if (args->object && args->object->vtable->getType(args->object) == 4) {
  Interface* field = args->object ? (Interface*)((char*)args->object - 0x6c) : 0;
  if ((!field->unkCC || !*field->unkCC) && args->count >= 3) {
   double a = ((GASValueEx* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 0)->FUN_00983A20(args->env);
   double b = ((GASValueEx* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 1)->FUN_00983A20(args->env);
   ScaleformStringRef str;
   ((GASValueEx* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 2)->FUN_00983980(&str.node, args->env, -1);
   unsigned len = str.GetLengthCached();
   unsigned first = (unsigned)a, last = (unsigned)b;
   if (first <= last) {
    GFxTextFormat* format; GFxTextParagraphFormat* paragraph;
    if (first >= (unsigned)field->text->formats->FUN_009884B0()) { format = field->text->formats->format; paragraph = field->text->formats->paragraph; }
    else field->text->formats->FUN_0098A530(&format, &paragraph, first);
    if (len < 1024) { GUTF8Util::DecodeString(buffer, str.node->text, -1); field->text->FUN_00991030(buffer, first, last, -1); }
    else { unsigned short* p = (unsigned short*)GMemory::Alloc(len * 2 + 2); GUTF8Util::DecodeString(p, str.node->text, -1); field->text->FUN_00991030(p, first, last, -1); GMemory::Free(p); }
    if (field->text->editor) field->text->editor->FUN_00999880(first + len, false);
    if (paragraph) ((void (__thiscall *)(FUN_00990DC0_Object*, GFxTextParagraphFormat*, int, int))FUN_00990DF0)(field->text, paragraph, first, first + len);
    if (format) field->text->FUN_00990DC0(format, (void*)first, first + len);
    FUN_0091FE10(field);
   }
   Release(str.node);
  }
 }
}

// From src/ThirdParty_Scaleform/0x009220B0_FUN_009220B0.cpp
// FUNCTION: 0x009220B0
void GFxEditTextCharacter::FUN_009220B0() {
 Inner* p = unk9C->unk11C;
 if (p) {
  Data* d = p->unk1C;
  if (d) d->unk8->retain(d);
  d->FUN_00998DD0(&DAT_00ADEF14, -1);
  Result* r = v16();
  if (r) r->unk9CA = 1;
  if (d) d->unk8->release(d, 0);
 }
}

// From src/ThirdParty_Scaleform/0x00922AE0_FUN_00922AE0.cpp
// FUNCTION: 0x00922AE0
void __fastcall FUN_00922AE0(Context* self) {
    Ref* p = self->unk8;
    if (! (InterlockedExchangeAdd(&p->count, -1) - 1)) GMemory::Free(p);
    p = self->unk4;
    if (! (InterlockedExchangeAdd(&p->count, -1) - 1)) GMemory::Free(p);
    if (self->unk0) self->unk0->unk8->invoke(self->unk0, 0);
}

// From src/ThirdParty_Scaleform/0x00922D00_FUN_00922D00.cpp
// FUNCTION: 0x00922D00
Value* __fastcall FUN_00922D00(Value* self, void*, const Value* other)
{
    int a = other->pair.a;
    int b = other->pair.b;
    self->pair.a = a;
    self->pair.b = b;
    RefObject* ref = other->unk8;
    if (ref)
        ref->unk8[0](ref);
    self->unk8 = other->unk8;
    self->unkC = other->unkC;
    self->unk10 = other->unk10;
    return self;
}
