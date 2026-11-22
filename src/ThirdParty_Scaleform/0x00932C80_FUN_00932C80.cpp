#include <new>
struct GASEnvironment;
#pragma pack(push,4)
struct Value { unsigned char type; unsigned char p1,p2,p3; double number; int extra; void FUN_00983360(); };
#pragma pack(pop)
struct Arg;
struct Object { bool FUN_00920270(Arg*, const char*, int); };
struct GASObject { char pad[0x10]; Object object; GASObject(GASEnvironment*) throw(); };
struct GASValue { void FUN_00984200(Object*); };
struct Obj { bool FUN_009AE820(unsigned*); };
namespace GMemory { void* __stdcall Alloc(unsigned); }
struct VTable { void* slots[1]; void (__fastcall *release)(void*, int); };
struct Ref { int pad[2]; VTable* vtable; };
struct Provider2 { virtual void v0(); virtual void v1(); virtual void v2(); virtual Obj* get(int); };
struct ProviderResult { char pad[0x10]; Provider2 provider; };
struct Provider { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual ProviderResult* get(); };
struct Context { char pad[0x74]; Provider* provider; char arg[4]; };
struct Params { int pad; GASValue* result; char pad8[0x10]; Context* context; };
struct Data { unsigned color0, color1, color2, color3, color4, color5; unsigned readingText, readingBackground, fontSize, readingFontSize; unsigned flags; };
__forceinline bool HasFlag(unsigned short flags, unsigned bit) { return ((unsigned char)(flags >> bit) & 1) ? true : false; }
// Retrieves text and reading-window style settings and publishes them as an object.
// FUNCTION: 0x00932C80
void FUN_00932C80(Params* p) {
 ProviderResult* result = p->context->provider->get();
 Provider2* provider = &result->provider;
 Obj* source = provider->get(0x1a);
 if (!source) return;
 {
 Data data; *(unsigned short*)((char*)&data + 40) = 0;
 if (source->FUN_009AE820((unsigned*)&data)) {
  Value v0,v1,v2,v3,v4,v5,v6,v7,v8,v9;
  GASObject* obj = 0;
  void* mem = GMemory::Alloc(0x30);
  if (mem) { ((int*)mem)[1] = 0x56471e89; ((unsigned*)mem)[2] = 0x9fe1234a; obj = new(mem) GASObject((GASEnvironment*)p->context); }
  if (HasFlag(data.flags, 0)) { v0.type = 3; v0.number = (double)(data.color0 & 0xffffff); obj->object.FUN_00920270((Arg*)&p->context->arg, "textColor", (int)&v0); if (v0.type >= 5) v0.FUN_00983360(); }
  if (HasFlag(data.flags, 1)) { v1.type = 3; v1.number = (double)(data.color1 & 0xffffff); obj->object.FUN_00920270((Arg*)&p->context->arg, "backgroundColor", (int)&v1); if (v1.type >= 5) v1.FUN_00983360(); }
  if (HasFlag(data.flags, 2)) { v2.type = 3; v2.number = (double)(data.color2 & 0xffffff); obj->object.FUN_00920270((Arg*)&p->context->arg, "indexBackgroundColor", (int)&v2); if (v2.type >= 5) v2.FUN_00983360(); }
  if (HasFlag(data.flags, 3)) { v3.type = 3; v3.number = (double)(data.color3 & 0xffffff); obj->object.FUN_00920270((Arg*)&p->context->arg, "selectedTextColor", (int)&v3); if (v3.type >= 5) v3.FUN_00983360(); }
  if (HasFlag(data.flags, 4)) { v4.type = 3; v4.number = (double)(data.color4 & 0xffffff); obj->object.FUN_00920270((Arg*)&p->context->arg, "selectedTextBackgroundColor", (int)&v4); if (v4.type >= 5) v4.FUN_00983360(); }
  if (HasFlag(data.flags, 5)) { v5.type = 3; v5.number = (double)(data.color5 & 0xffffff); obj->object.FUN_00920270((Arg*)&p->context->arg, "selectedIndexBackgroundColor", (int)&v5); if (v5.type >= 5) v5.FUN_00983360(); }
  if (HasFlag(data.flags, 6)) { v6.type = 3; v6.number = (double)data.fontSize; obj->object.FUN_00920270((Arg*)&p->context->arg, "fontSize", (int)&v6); if (v6.type >= 5) v6.FUN_00983360(); }
  if (HasFlag(data.flags, 7)) { v7.type = 3; v7.number = (double)data.readingText; obj->object.FUN_00920270((Arg*)&p->context->arg, "readingWindowTextColor", (int)&v7); if (v7.type >= 5) v7.FUN_00983360(); }
  if ((((unsigned char*)&data.flags)[1] & 1)) { v8.type = 3; v8.number = (double)data.readingBackground; obj->object.FUN_00920270((Arg*)&p->context->arg, "readingWindowBackgroundColor", (int)&v8); if (v8.type >= 5) v8.FUN_00983360(); }
  if ((((data.flags >> 9) & 1) ? true : false)) { v9.type = 3; v9.number = (double)data.readingFontSize; obj->object.FUN_00920270((Arg*)&p->context->arg, "readingWindowFontSize", (int)&v9); if (v9.type >= 5) v9.FUN_00983360(); }
  p->result->FUN_00984200((Object*)obj);
  if (obj) ((Ref*)obj)->vtable->release(obj, 0);
 }
 }
 ((Ref*)source)->vtable->release(source, 0);
}



