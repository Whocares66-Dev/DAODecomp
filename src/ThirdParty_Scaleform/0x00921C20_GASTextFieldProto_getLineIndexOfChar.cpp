struct TypeObject;
struct TypeVtable { void* unk0; void* unk4; int (__thiscall *getType)(TypeObject*); };
struct TypeObject { TypeVtable* vtable; };
struct GASEnvironment;
#pragma pack(push, 4)
struct Value { unsigned char type; char pad[3]; double number; void FUN_00983360(); void Set(double); double FUN_00983A20(GASEnvironment*); };
#pragma pack(pop)
struct Args { int unk0; Value* result; TypeObject* object; int unkC[3]; GASEnvironment* env; int count; };
Value* __fastcall FUN_00983430(Args*, void*, unsigned);
struct ScaleformObject { int GetIndex(int); };
struct TextField { char pad[0x9c]; ScaleformObject* text; };
class GASTextFieldProto { public: static void getLineIndexOfChar(Args*); };
// FUNCTION: 0x00921C20
void GASTextFieldProto::getLineIndexOfChar(Args* args) {
 if (args->object && args->object->vtable->getType(args->object) == 4) {
  TextField* field = args->object ? (TextField*)((char*)args->object - 0x6c) : 0;
  if (args->count >= 1) {
   int index = (int)((Value* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 0)->FUN_00983A20(args->env);
   if (index < 0) {
    Value* result = args->result;
    if (result->type >= 5) result->FUN_00983360();
    result->number = -1.0;
    result->type = 3;
    return;
   }
   unsigned line = field->text->GetIndex(index);
   if (line != (unsigned)-1) args->result->Set((double)line);
   else args->result->Set(-1.0);
  }
 }
}

