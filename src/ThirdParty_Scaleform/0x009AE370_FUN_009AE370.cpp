namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct ArrayData { struct Entry* data; int size, capacity; void FUN_00924580(unsigned); };
struct RefThing { char pad[8]; struct RefVtable* vt; int* FUN_00419080(); };
struct RefVtable { void (__fastcall *add)(RefThing*); void (__fastcall *release)(RefThing*, int); };
struct Entry { int* ref; RefThing* object; };
struct Value { unsigned char type; unsigned char b, c, d; int pad[3]; RefThing* FUN_00983120(void*); void FUN_00983360(); };
struct ContextInterface { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual bool get(int*, int, Value*); };
struct Context { int pad[4]; ContextInterface iface; };
struct ContextVtable { void* pad[13]; bool (__thiscall *get)(Context*, int*, int, Value*); };
struct GASBitmapData; struct GASEnvironment;
template<class T, class E> struct GASPrototype { char pad[0x3c]; ArrayData* array; void FUN_009AE370(int*, unsigned, Context*); };
// Initializes the array or updates an entry from a resolved value.
// FUNCTION: 0x009AE370
template<> void GASPrototype<GASBitmapData, GASEnvironment>::FUN_009AE370(int* p, unsigned index, Context* context) {
 if (!array && !context) {
  ArrayData* a = (ArrayData*)GMemory::Alloc(12);
  if (a) { a->data = 0; a->size = 0; a->capacity = 0; a->FUN_00924580(index); } else a = 0;
  array = a;
  return;
 }
 Value value; value.type = 0;
 int* pp = p;
 int name = *pp + 0x11c;
 ContextInterface* iface = &context->iface;
 if (iface->get(pp, name, &value)) {
  RefThing* obj = value.FUN_00983120(0);
  if (obj) obj->vt->add(obj);
  Entry* e = &array->data[index];
  e->object = obj;
  if (obj) {
   int* ref = obj->FUN_00419080();
   int* old = e->ref; if (old && --*old == 0) GMemory::Free(old);
   e->ref = ref;
  } else {
   int* old = e->ref; if (old && --*old == 0) GMemory::Free(old);
   e->ref = 0;
  }
  if (obj) obj->vt->release(obj, 0);
 }
 if (value.type >= 5) value.FUN_00983360();
}


