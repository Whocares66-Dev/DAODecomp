#include <intrin.h>
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
struct TypeObject;
struct TypeVtable { void* unk0; void* unk4; int (__thiscall *getType)(TypeObject*); };
struct TypeObject { TypeVtable* vtable; };
struct RefObj { int unk0[3]; int refs; void FUN_009802B0(); };
struct Data;
struct RefPtr { Data* p; void Release(); void FUN_0090F560(unsigned short*, unsigned); };
int** __fastcall FUN_0090F280(int**);
struct RefCountedStringManager { RefObj** FUN_0091FA50(RefObj**, Data**); RefObj** FUN_0091FA10(RefObj**, const char*); };
struct Args { int unk0; Value* result; TypeObject* object; int unkC[3]; GASEnvironment* env; int count; };
struct GASValue { double FUN_00983A20(GASEnvironment*); void FUN_0091F9A0(RefObj**); };
GASValue* __fastcall FUN_00983430(Args*, void*, unsigned);
struct ScaleformObject { unsigned short* FUN_00996EC0(unsigned, unsigned*); };
struct TextField { char pad[0x9c]; ScaleformObject* text; };
class GASTextFieldProto { public: static void getLineText(Args*); };
// FUNCTION: 0x00921A30
void GASTextFieldProto::getLineText(Args* args) {
 if (args->object && args->object->vtable->getType(args->object) == 4) {
  TextField* field = args->object ? (TextField*)((char*)args->object - 0x6c) : 0;
  if (args->count >= 1) {
   int index = (int)((GASValue* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 0)->FUN_00983A20(args->env);
   if (index < 0) { Value* result = args->result; result->FUN_00983360(); result->type = 0; return; }
   unsigned length = 0;
   ScaleformObject* obj = field->text; unsigned short* text = obj->FUN_00996EC0(index, (unsigned*)&length);
   if (text) {
    RefPtr data;
    FUN_0090F280((int**)&data);
    data.FUN_0090F560(text, length);
    RefObj* str;
    ((RefCountedStringManager*)args->env)->FUN_0091FA50(&str, &data.p);
    ((GASValue*)args->result)->FUN_0091F9A0(&str);
    RefObj* __restrict tmp = str; if (--tmp->refs == 0) tmp->FUN_009802B0();
    data.Release();
   } else {
    RefObj* str;
    ((GASValue*)args->result)->FUN_0091F9A0(((RefCountedStringManager*)args->env)->FUN_0091FA10(&str, ""));
    RefObj* tmp = str; int* refs = &tmp->refs; --*refs; _ReadWriteBarrier(); if (*refs == 0) tmp->FUN_009802B0();
   }
  }
 }
}


