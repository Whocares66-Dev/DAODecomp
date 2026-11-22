#include "GFxTextEditorKit.h"  // verified class header (tools/adopt.py)
struct TypeObject;
struct TypeVtable { void* a; void* b; int (__thiscall *getType)(TypeObject*); };
struct TypeObject { TypeVtable* vtable; };
struct GASEnvironment;
struct GASValue { bool FUN_00982F20(GASEnvironment*); double FUN_00983A20(GASEnvironment*); };
struct Args { int pad[2]; TypeObject* object; int padC[3]; GASEnvironment* env; int count; };
GASValue* __fastcall FUN_00983430(Args*, void*, unsigned);
struct Selection { char pad[0x24]; unsigned first, last; __forceinline unsigned GetBegin() const { unsigned b=last,a=first; return a < b ? a : b; } __forceinline unsigned GetEnd() const { unsigned b=last,a=first; return b < a ? a : b; } };
unsigned __fastcall FUN_00998AF0(GFxTextEditorKit*, void*, unsigned, unsigned, bool);
struct TextData { char pad[0x11c]; GFxTextEditorKit* editor; };
struct TextResult { char pad[0x9ca]; char dirty; };
struct TextField;
struct TextFieldVtable { void* slots[16]; TextResult* (__thiscall *getResult)(TextField*); };
struct TextField { TextFieldVtable* vtable; char pad[0x98]; TextData* text; };
class GASTextFieldProto { public: static void pasteFromClipboard(Args*); };
// FUNCTION: 0x00921F60
void GASTextFieldProto::pasteFromClipboard(Args* args) {
 if (args->object && args->object->vtable->getType(args->object) == 4) {
  TextField* field = args->object ? (TextField*)((char*)args->object - 0x6c) : 0;
  GFxTextEditorKit* editor = field->text->editor;
  if (editor) {
   bool format = (*(unsigned char*)&editor->unk64 >> 2) & 1;
   unsigned first = ((Selection*)editor->unk10.p)->GetBegin();
   unsigned last = ((Selection*)editor->unk10.p)->GetEnd();
   if (args->count >= 1) format = ((GASValue* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 0)->FUN_00982F20(args->env);
   if (args->count >= 2) first = (unsigned)((GASValue* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 1)->FUN_00983A20(args->env);
   if (args->count >= 3) last = (unsigned)((GASValue* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 2)->FUN_00983A20(args->env);
   ((unsigned (__thiscall *)(GFxTextEditorKit*, unsigned, unsigned, bool))FUN_00998AF0)(editor, first, last, format);
   TextResult* result = field->vtable->getResult(field);
   if (result) result->dirty = 1;
  }
 }
}
