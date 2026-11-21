namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct RefThing;
struct RefVtable { void (__thiscall *AddRef)(RefThing*); void (__fastcall *Release)(RefThing*, int); };
struct RefThing { int unk0, unk4; RefVtable* unk8; int* FUN_00419080(); };
struct Value { unsigned char type; int pad1, pad2, pad3; RefThing* FUN_00983120(void*); void FUN_00983360(); };
struct ArrayEntry { int* ref; RefThing* object; };
struct ArrayData { ArrayEntry* entries; int unk4, unk8; void FUN_00924580(unsigned); };
struct ContextVtable { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual bool get(void*, void*, Value*); };
struct Context { char pad[0x10]; ContextVtable vtable; };
struct GASObject { char pad[0x44]; ArrayData* array; void FUN_0096D3C0(int*, unsigned, Context*); };
// Initializes an array or updates an entry from a context value.
// FUNCTION: 0x0096D3C0
void GASObject::FUN_0096D3C0(int* arg, unsigned index, Context* ctx) {
 if (!array && !ctx) {
  ArrayData* p = (ArrayData*)GMemory::Alloc(12);
  if (p) { p->entries=0; p->unk4=0; p->unk8=0; p->FUN_00924580(index); } else p=0;
  array=p; return;
 }
 Value v; v.type=0;
 int* a=arg; int field=*a+0x11c; if (ctx->vtable.get(a, (void*)field, &v)) {
  RefThing* obj=v.FUN_00983120(0);
  if (obj) obj->unk8->AddRef(obj);
  ArrayEntry* entry=&array->entries[index];
  entry->object=obj;
  if (obj) {
   int* ref=obj->FUN_00419080();
   int* old = entry->ref; if (old && --*old==0) GMemory::Free(old);
   entry->ref=ref;

  } else {
   int* old = entry->ref; if (old && --*old==0) GMemory::Free(old);
   entry->ref=0;
  }
  if(obj) obj->unk8->Release(obj,0);
 }
 if (v.type>=5) v.FUN_00983360();
}


