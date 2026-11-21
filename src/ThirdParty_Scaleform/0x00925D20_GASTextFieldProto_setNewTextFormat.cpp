#include <intrin.h>
struct Log;
struct Value { int FUN_00983120(Log*); };
struct TypeObject;
struct TypeVtable { void* a; void* b; int (__thiscall *getType)(TypeObject*); };
struct TypeObject { TypeVtable* vtable; };
struct Args { int unk0[2]; TypeObject* object; int unkC[3]; Log* env; int count; };
Value* __fastcall FUN_00983430(Args*, void*, unsigned);
struct GFxTextFormat { int data[11]; ~GFxTextFormat() throw(); GFxTextFormat* FUN_009A0EE0(GFxTextFormat*, const GFxTextFormat*); };
struct GFxTextParagraphFormat { int data[11]; GFxTextParagraphFormat(); GFxTextParagraphFormat* FUN_009A08C0(GFxTextParagraphFormat*, const GFxTextParagraphFormat*); };
struct FormatOwner { char pad[0x20]; GFxTextParagraphFormat* paragraph; GFxTextFormat* text; void FUN_0098C0B0(GFxTextParagraphFormat*); void FUN_0098BFC0(GFxTextFormat*) throw(); };
void __fastcall FUN_0098BFC0(FormatOwner*, void*, GFxTextFormat*) throw();
struct TextData { char pad[0x10]; FormatOwner* owner; };
struct TextField { char pad[0x9c]; TextData* text; char padA0[0x2c]; int* unkCC; };
struct FormatObject { char pad[0x10]; TypeObject type; char pad14[0x1c]; GFxTextFormat text; GFxTextParagraphFormat paragraph; };
class GASTextFieldProto { public: static void setNewTextFormat(Args*); };
// FUNCTION: 0x00925D20
void GASTextFieldProto::setNewTextFormat(Args* args) {
 if (args->object && args->object->vtable->getType(args->object) == 4) {
  TextField* field = args->object ? (TextField*)((char*)args->object - 0x6c) : 0;
  if ((!field->unkCC || !*field->unkCC) && args->count >= 1) {
   FormatObject* fmt = (FormatObject*)((Value* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 0)->FUN_00983120(args->env);
   if (fmt && fmt->type.vtable->getType(&fmt->type) == 0x1e) {
    GFxTextFormat* a = field->text->owner->text;
    GFxTextParagraphFormat* b = field->text->owner->paragraph;
    _ReadWriteBarrier();
    TextData* owner = field->text;
    int storage[11];
    GFxTextFormat* temp = (GFxTextFormat*)storage;
    owner->owner->FUN_0098BFC0(a->FUN_009A0EE0(temp, &fmt->text));
    temp->~GFxTextFormat();
    owner = field->text;
    GFxTextParagraphFormat* p = (GFxTextParagraphFormat*)storage;
    owner->owner->FUN_0098C0B0(b->FUN_009A08C0(p, &fmt->paragraph));
    p->GFxTextParagraphFormat::GFxTextParagraphFormat();
   }
  }
 }
}


