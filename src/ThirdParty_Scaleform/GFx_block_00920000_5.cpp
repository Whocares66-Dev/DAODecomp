#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

struct TextDocument;
struct GFxEditTextCharacter {
    void FUN_0097B3D0(TextDocument* document);
    struct TextDocumentListener {
        void* vfunction10(TextDocument* document);
    };
};
int** __fastcall FUN_0090F280(int** p);

struct TypeObject;
struct TypeVtable { void* a; void* b; int (__thiscall *getType)(TypeObject*); };
struct TypeObject { TypeVtable* vtable; };
struct GASEnvironment;
struct GFxTextFormat { char data[0x2c]; };
struct GFxTextParagraphFormat;
struct FormatObject { char pad[0x10]; TypeObject type; char pad14[0x1c]; GFxTextFormat format; GFxTextParagraphFormat* unused; };
struct Value { FormatObject* FUN_00983120(GASEnvironment*); double FUN_00983A20(GASEnvironment*); };
struct Args { int pad[2]; TypeObject* object; int padC[3]; GASEnvironment* env; int count; Value* FUN_00983430(unsigned); };
struct FUN_00990DC0_Object { void FUN_00990DC0(GFxTextFormat*, void*, int); void FUN_00990DF0(GFxTextParagraphFormat*, int, int); };
struct Interface { char pad[0x9c]; FUN_00990DC0_Object* text; char padA0[0x2c]; int* unkCC; };
void __fastcall FUN_0091FE10(Interface*);
class GASTextFieldProto { public: static void setTextFormat(Args*); };

struct Ref;
struct Ops {
    void (__thiscall *add)(Ref*);
    void (__fastcall *release)(Ref*, int);
};
struct Ref { int unk0; int unk4; Ops* unk8; };
struct Source { int* unk0; Ref** unk4; };
typedef struct {
    int unk0;
    Ref* unk4;
    void FUN_00922D40(Source* src);
} Data;
// Copies a value and updates a reference-counted pointer.

// From src/ThirdParty_Scaleform/0x00920A10_FUN_00920A10.cpp
// FUNCTION: 0x00920A10
void* GFxEditTextCharacter::TextDocumentListener::vfunction10(TextDocument* document) {
    FUN_0090F280((int**)document);
    ((GFxEditTextCharacter*)((char*)this - 0xd4))->FUN_0097B3D0(document);
    return document;
}

// From src/ThirdParty_Scaleform/0x00920B20_GASTextFieldProto_setTextFormat.cpp
// FUNCTION: 0x00920B20
void GASTextFieldProto::setTextFormat(Args* args) {
 if (args->object && args->object->vtable->getType(args->object) == 4) {
  Interface* field = args->object ? (Interface*)((char*)args->object - 0x6c) : 0;
  if (!field->unkCC || !*field->unkCC) {
   if (args->count == 1) {
    FormatObject* fmt = args->FUN_00983430(0)->FUN_00983120(args->env);
    if (fmt && fmt->type.vtable->getType(&fmt->type) == 0x1e) {
     field->text->FUN_00990DC0(&fmt->format, 0, -1);
     field->text->FUN_00990DF0((GFxTextParagraphFormat*)((char*)fmt + 0x5c), 0, -1);
     FUN_0091FE10(field);
    }
   } else if (args->count == 2) {
    FormatObject* fmt = args->FUN_00983430(1)->FUN_00983120(args->env);
    if (fmt && fmt->type.vtable->getType(&fmt->type) == 0x1e) {
     FUN_00990DC0_Object* text = field->text;
     text->FUN_00990DC0(&fmt->format, (void*)(unsigned)args->FUN_00983430(0)->FUN_00983A20(args->env), -1);
     text = field->text;
     text->FUN_00990DF0((GFxTextParagraphFormat*)((char*)fmt + 0x5c), (unsigned)args->FUN_00983430(0)->FUN_00983A20(args->env), -1);
     FUN_0091FE10(field);
    }
   } else if (args->count >= 3) {
    FormatObject* fmt = args->FUN_00983430(2)->FUN_00983120(args->env);
    if (fmt && fmt->type.vtable->getType(&fmt->type) == 0x1e) {
     unsigned first = (unsigned)args->FUN_00983430(0)->FUN_00983A20(args->env);
     unsigned last = (unsigned)args->FUN_00983430(1)->FUN_00983A20(args->env);
     if (first <= last) {
      field->text->FUN_00990DC0(&fmt->format, (void*)first, last);
      field->text->FUN_00990DF0((GFxTextParagraphFormat*)((char*)fmt + 0x5c), first, last);
      FUN_0091FE10(field);
     }
    }
   }
  }
 }
}

// From src/ThirdParty_Scaleform/0x00922D40_FUN_00922D40.cpp
// FUNCTION: 0x00922D40
void Data::FUN_00922D40(Source* src)
{
    unk0 = *src->unk0;
    Ref** p = src->unk4;
    if (*p) (*p)->unk8->add(*p);
    if (unk4) unk4->unk8->release(unk4, 0);
    unk4 = *p;
}
