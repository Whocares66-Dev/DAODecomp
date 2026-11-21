struct TypeObject;
struct TypeVtable { void* unk0; void* unk4; int (__thiscall *getType)(TypeObject*); };
struct TypeObject { TypeVtable* vtable; };
#pragma pack(push,4)
struct Value { unsigned char type; char pad[3]; double number; void FUN_00983360(); void Set(double); double FUN_00983A20(void*); };
#pragma pack(pop)
struct FUN_00991480_Owner { unsigned FUN_00991480(int); };
struct TextField { char pad[0x9c]; FUN_00991480_Owner* text; };
struct Args { int unk0; Value* result; TypeObject* object; int unkC[3]; void* env; int count; };
Value* __fastcall FUN_00983430(Args*, void*, unsigned);
class GASTextFieldProto { public: static void getFirstCharInParagraph(Args*); };
// FUNCTION: 0x00921B50
void GASTextFieldProto::getFirstCharInParagraph(Args* args) {
 if (args->object && args->object->vtable->getType(args->object) == 4) {
  TextField* field = args->object ? (TextField*)((char*)args->object - 0x6c) : 0;
  if (args->count >= 1) {
   int index = (int)((Value* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 0)->FUN_00983A20(args->env);
   if (index < 0) {
    Value* result = args->result;
    if (result->type >= 5) result->FUN_00983360();
    result->number = -1.0; result->type = 3;
   } else {
    unsigned n = field->text->FUN_00991480(index);
    double d; if (n != (unsigned)-1) d = (double)n; else d = -1.0; args->result->Set(d);
   }
  }
 }
}


