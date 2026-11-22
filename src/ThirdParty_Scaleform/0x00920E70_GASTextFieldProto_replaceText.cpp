#include "GASObjectInterface.h"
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
