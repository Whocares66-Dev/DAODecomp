class RefObj { public: char* text; int unk4, unk8, refs; void FUN_009802B0() throw(); };
class FUN_009804B0Receiver { public: RefObj* FUN_009804B0(const char*) throw(); };
class GASStringContext { public: char pad[0x10]; RefObj* empty; char pad14[0x228]; FUN_009804B0Receiver receiver; };
class GASEnvironment { public: char pad[0x78]; GASStringContext* context; };
class GASValue { public: unsigned char type; char pad[3]; RefObj* value; void FUN_00983360() throw(); };
class GASArrayObject { public: bool FUN_009B6520() throw(); const char* FUN_009B5F30(GASEnvironment*, const char*) throw(); };
class GASFnCall { public: int unk0; GASValue* result; GASArrayObject* object; char pad[0xc]; GASEnvironment* env; bool FUN_00982E20(int); void FUN_00982E40(const char*,int,int); };
class FUN_009B5D70 { public: GASArrayObject* ptr; FUN_009B5D70(GASArrayObject*) throw(); void FUN_009B5D80() throw(); ~FUN_009B5D70() throw() { FUN_009B5D80(); } };
class GASArrayProto { public: static void toString(GASFnCall*); };
// FUNCTION: 0x009B6550
void GASArrayProto::toString(GASFnCall* fn) {
 if (!fn->FUN_00982E20(7)) { fn->FUN_00982E40("Array",0,0); return; }
 GASArrayObject* array = fn->object ? (GASArrayObject*)((char*)fn->object - 16) : 0;
 FUN_009B5D70 guard(array);
 if (array->FUN_009B6520()) {
  GASStringContext* context = fn->env->context;
  GASValue* result = fn->result;
  if (result->type >= 5) result->FUN_00983360();
  result->type = 5; result->value = context->empty; ++result->value->refs; return;
 } else {
  const char* text = array->FUN_009B5F30(fn->env, ",");
  RefObj* str = fn->env->context->receiver.FUN_009804B0(text);
  ++*(volatile int*)&str->refs;
  GASValue* result = fn->result;
  if (result->type >= 5) result->FUN_00983360();
  result->type = 5; result->value = str; ++*(volatile int*)&str->refs;
  if (--*(volatile int*)&str->refs == 0) str->FUN_009802B0();
 }
}



