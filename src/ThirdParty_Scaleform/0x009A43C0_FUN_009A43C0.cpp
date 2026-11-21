struct RefThingCtor { int FUN_00983240(int); };
struct Value { unsigned char type; int data[3]; void* FUN_00983120(int); void FUN_00983360(); };
struct Context { char pad[0x78]; char* unk78; };
struct InputTable { void* pad[13]; bool (__thiscall *get)(void*, char**, char*, Value*); };
struct Input { virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual bool get(char**,char*,Value*); };
struct Obj;
struct ObjTable { void (__thiscall *add)(Obj*); void (__fastcall *release)(Obj*, int); };
struct TypeTable { void* pad[2]; int (__thiscall *get)(void*); };
struct Obj { char pad[8]; ObjTable* table; int unkC; TypeTable* type; char pad14[0x20]; RefThingCtor** entries; int count; void FUN_009B68D0(int, int); };
__forceinline bool lookup(Input* input, char** field, char* p, Value* value) { value->type = 0; return input->get( field, p + 0x12c, value); }
// Removes the matching entry from an array-valued property.
// FUNCTION: 0x009A43C0
bool FUN_009A43C0(Context* ctx, Input* input, int target) {
 if (!input || !target) return false;
 Value value; char* p = ctx->unk78;
 if (lookup(input, &ctx->unk78, p, &value)) {
  Obj* obj = (Obj*)value.FUN_00983120((int)ctx);
  if (obj && obj->type->get(&obj->type) == 7) {
   obj->table->add(obj);
   for (int i = obj->count - 1; i >= 0; --i) {
    RefThingCtor* entry = obj->entries[i];
    if (entry && entry->FUN_00983240((int)ctx) == target) {
     obj->FUN_009B68D0(i, 1);
     obj->table->release(obj, 0);
     if (value.type >= 5) value.FUN_00983360();
     return false;
    }
   }
   obj->table->release(obj, 0);
  }
 }
 if (value.type >= 5) value.FUN_00983360();
 return true;
}


