struct TypeObject;
struct TypeVtable { void* unk0; void* unk4; int (__thiscall *getType)(TypeObject*); };
struct TypeObject { TypeVtable* vtable; };
struct GASEnvironment;
#pragma pack(push, 4)
struct Value { unsigned char type; char pad[3]; double number; void FUN_00983360(); double FUN_00983A20(GASEnvironment*); };
#pragma pack(pop)
struct Args { int unk0; Value* result; TypeObject* object; int unkC[3]; GASEnvironment* env; int count; };
Value* __fastcall FUN_00983430(Args*, void*, unsigned);
double FUN_00920140(double);
struct ScaleformObject { unsigned FUN_00996D50(float, float); };
struct TextField { char pad[0x9c]; ScaleformObject* text; };
class GASTextFieldProto { public: static void getLineIndexAtPoint(Args*); };
// FUNCTION: 0x009214E0
void GASTextFieldProto::getLineIndexAtPoint(Args* args) {
 if (args->object && args->object->vtable->getType(args->object) == 4) {
  TextField* field = args->object ? (TextField*)((char*)args->object - 0x6c) : 0;
  if (args->count >= 2) {
   double x = ((Value* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 0)->FUN_00983A20(args->env);
   double y = ((Value* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 1)->FUN_00983A20(args->env);
   ScaleformObject* text = field->text;
   unsigned line = text->FUN_00996D50((float)FUN_00920140(x), (float)FUN_00920140(y));
   Value* result = args->result;
   if (line != (unsigned)-1) {
    if (result->type >= 5) result->FUN_00983360();
    result->type = 3;
    result->number = (double)line;
   } else {
    if (result->type >= 5) result->FUN_00983360();
    result->type = 3;
    result->number = -1.0;
   }
  }
 }
}


