struct Value { unsigned char type; int data[3]; void FUN_00983360(); void FUN_00983480(const Value*); };
struct FUN_00939AB0Class;
struct Handler {
 virtual void f0(); virtual void f4(); virtual void f8(); virtual void fC();
 virtual void set(FUN_00939AB0Class*, void*, Value*, bool*);
 virtual void f14();
 virtual bool get(FUN_00939AB0Class*, void*, Value*);
};
struct Holder09333B0 { char* ptr; unsigned char flag; char pad[7]; char* GetOffset(); };
struct List { Holder09333B0* entries; int count; };
struct Context { char pad[0x6c]; Handler handler; };
void __fastcall FUN_00983480(Value*, void*, const Value*);
struct FUN_00939AB0Class { char pad[0x74]; Context* context; Value* FUN_009391B0(void*); void FUN_00939AB0(void*, Value*, List*); };
// Searches handlers and falls back to the object's stored value or default handler.
// FUNCTION: 0x00939AB0
void FUN_00939AB0Class::FUN_00939AB0(void* key, Value* value, List* list) {
 if (list) {
  for (int i = list->count - 1; i >= 0; --i) {
   Handler* handler = (Handler*)list->entries[i].GetOffset();
   Value temp; temp.type = 0;
   if (handler) {
    if (handler->get(this, key, &temp)) {
     bool result = false;
     handler->set(this, key, value, &result);
     if (temp.type >= 5) temp.FUN_00983360();
     return;
    }
    if (temp.type >= 5) temp.FUN_00983360();
   }
  }
 }
 Value* found = FUN_009391B0(key);
 if (found) found->FUN_00983480(value);
 else { bool result = false; context->handler.set(this, key, value, &result); }
}

