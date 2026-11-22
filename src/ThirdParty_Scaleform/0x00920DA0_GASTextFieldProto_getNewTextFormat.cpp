#include <new>
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
// GASEnvironment.h exposes only GMemory::Free; bind the allocator separately.
void* __stdcall GMemory_Alloc(unsigned);
#pragma comment(linker, "/alternatename:?GMemory_Alloc@@YGPAXI@Z=?Alloc@GMemory@@SGPAXI@Z")
struct TypeObject;
struct TypeVtable { void* unk0; void* unk4; int (__thiscall *getType)(TypeObject*); };
struct TypeObject { TypeVtable* vtable; };
struct Object;

struct GASValue : Value { void FUN_00984200(Object*); };

struct Args { int unk0; GASValue* result; TypeObject* object; int unkC[3]; GASEnvironment* env; };
struct FormatData { char pad[0x20]; void* unk20; void* unk24; };
struct TextData { char pad[0x10]; FormatData* unk10; };
struct TextField { char pad[0x9c]; TextData* text; };
struct RefOps { void* unk0; void (__fastcall *release)(void*, int); };
struct GFxTextParagraphFormat {
 int unk0; unsigned unk4; RefOps* unk8; char pad[0x7c];
 GFxTextParagraphFormat(GASEnvironment*) throw();
 void FUN_009A2710(int*, void*); void FUN_009A1CB0(int*, void*);
};
class GASTextFieldProto { public: static void getNewTextFormat(Args*); };
// FUNCTION: 0x00920DA0
void GASTextFieldProto::getNewTextFormat(Args* args) {
 if (args->object && args->object->vtable->getType(args->object) == 4) {
  TextField* field = args->object ? (TextField*)((char*)args->object - 0x6c) : 0;
  FormatData* data = field->text->unk10;
  void* a = data->unk24;
  void* b = data->unk20;
  GFxTextParagraphFormat* p = (GFxTextParagraphFormat*)GMemory_Alloc(0x88);
  if (p) { p->unk4 = 0x56471e89; p->unk8 = (RefOps*)0x9fe1234a; p = new(p) GFxTextParagraphFormat(args->env); }
  else p = 0;
  if (a) p->FUN_009A2710(&args->env->unk78, a);
  if (b) p->FUN_009A1CB0(&args->env->unk78, b);
  args->result->FUN_00984200((Object*)p);
  if (p) p->unk8->release(p, 0);
 } else { GASValue* result = args->result; result->FUN_00983360(); result->type = 0; }
}

