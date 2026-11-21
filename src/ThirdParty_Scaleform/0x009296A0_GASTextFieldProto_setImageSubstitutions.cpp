struct Log;
struct Value { unsigned char type; char pad[3]; unsigned char data; void FUN_00983360(); void* FUN_00983120(Log*); };
struct TypeObject { virtual void f0(); virtual void f1(); virtual int getType(); };
struct Args { int unk0; Value* result; TypeObject* object; int unkC[3]; Log* env; int count; };
Value* __fastcall FUN_00983430(Args*, void*, unsigned);
struct Owner { char pad[0x14e]; unsigned char flags; void FUN_009287C0(); };
struct Interface;
struct ScaleformThing { virtual void f0(); virtual void f1(); virtual const char*** getName(); char pad[0x98]; Owner* owner; void FUN_00929080(Args*, int, Value*); };
void __fastcall FUN_00928AA0(ScaleformThing*);
void FUN_00922C50(Interface*, const char*, const char*);
struct ArrayObject { char pad[0x10]; TypeObject type; char pad14[0x20]; Value** values; int count; };
class GASTextFieldProto { public: static void setImageSubstitutions(Args*); };
// FUNCTION: 0x009296A0
void GASTextFieldProto::setImageSubstitutions(Args* args) {
 Value* result = args->result;
 result->FUN_00983360(); result->type = 2; result->data = 0;
 if (args->object && args->object->getType() == 4) {
  ScaleformThing* field = args->object ? (ScaleformThing*)((char*)args->object - 0x6c) : 0;
  if (args->count >= 1) {
   if (((Value* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 0)->type == 1) {
    FUN_00928AA0(field); field->owner->FUN_009287C0(); field->owner->flags |= 2; return;
   }
   ArrayObject* obj = (ArrayObject*)((Value* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 0)->FUN_00983120(args->env);
   if (obj) {
    if (obj->type.getType() == 7) {
     int count = obj->count;
     for (int i = 0; i < count; ++i) field->FUN_00929080(args, i, obj->values[i]);
    } else field->FUN_00929080(args, 0, ((Value* (__thiscall *)(Args*, unsigned))FUN_00983430)(args, 0));
   } else FUN_00922C50((Interface*)((char*)field + 0x10), "%s.setImageSubstitutions() failed: parameter should be either 'null', object or array\n", **field->getName());
  }
 }
}

