struct TypeObject;
struct TypeVtable { void* unk0; void* unk4; int (__thiscall *getType)(TypeObject*); };
struct TypeObject { TypeVtable* vtable; };
struct FUN_0091F9D0_type { void Set(double); };
#pragma pack(push, 4)
struct Value { unsigned char type; char pad[3]; double number; void FUN_00983360(); void Set(double); };
#pragma pack(pop)
struct GASEnvironment;
struct Args { int unk0; Value* result; TypeObject* object; int unkC[3]; GASEnvironment* env; int count; };
struct GASValue { double FUN_00983A20(GASEnvironment*); };
GASValue* __fastcall FUN_00983430(Args*, void*, unsigned);
struct ScaleformObject { unsigned FUN_00996E50(int, bool*); };
struct TextField { char pad[0x9c]; ScaleformObject* text; };
class GASTextFieldProto { public: static void getLineLength(Args*); };
// FUNCTION: 0x009216B0
void GASTextFieldProto::getLineLength(Args* args) {
 if (args->object && args->object->vtable->getType(args->object) == 4) {
  TextField* field = args->object ? (TextField*)((char*)args->object - 0x6c) : 0;
  if (args->count >= 1) {
   int index = (int)((GASValue* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 0)->FUN_00983A20(args->env);
   if (index < 0) {
    Value* result = args->result;
    if (result->type >= 5) result->FUN_00983360();
    result->number = -1.0;
    result->type = 3;
    return;
   }
   unsigned offset = field->text->FUN_00996E50(index, 0);
   if (offset != (unsigned)-1) ((FUN_0091F9D0_type*)args->result)->Set((double)offset);
   else ((FUN_0091F9D0_type*)args->result)->Set(-1.0);
  }
 }
}


