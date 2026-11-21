struct Object;
struct Value {
 unsigned char type, flags; short pad; Object* obj; int unk8, unkC;
 Object* FUN_00983120(int);
 void FUN_00983360();

};
struct Output;
struct Object { void* unk0; volatile int unk4; void* table; char padC[12]; bool FUN_00984D40(void*, Value*); };
struct Interface { virtual void f0(); virtual void f1(); virtual int f2(); };
struct ArrayObject { char pad[16]; Interface iface; char pad14[32]; Value** values; int count; };
struct VTable { void* unk0; void (__fastcall *release)(Object*, int); };
unsigned FUN_0097FCD0(const char*, int);
// Removes the matching object from its listener values.
// FUNCTION: 0x00983280
void __cdecl FUN_00983280(Object* obj) {
 if (obj->unk4 == 2 && *((char*)obj + 0x2d)) {
  Value value;
  value.type = 0; value.flags = 0;
  struct Key { const char* str; unsigned hash; } key;
  key.str = "_listeners";
  key.hash = FUN_0097FCD0("_listeners", 10);
  if (((Object*)((char*)obj + 0x18))->FUN_00984D40(&key, &value)) {
   ArrayObject* array = (ArrayObject*)value.FUN_00983120(0);
   if (array && array->iface.f2() == 7) {
    int count = array->count;
    for (int i = 0; i < count; ++i) {
     Value* item = array->values[i];
     if (item && item->type == 6 && item->FUN_00983120(0) == obj) {
      Object* p = item->obj;
      ((VTable*)p->table)->release(p, 0);
      item->obj = 0;
      break;
     }
    }
   }
  }
  if (value.type >= 5) value.FUN_00983360();
 }
}




