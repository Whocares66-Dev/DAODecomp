#include <string.h>
#pragma pointers_to_members(full_generality, multiple_inheritance)
struct FeslFields { int data[16]; FeslFields(); void Init(); };
struct OnlineFeatures;
typedef void (OnlineFeatures::*Method)(void*, int);
void FUN_00431FA0();
struct Payload { unsigned words[4]; }; struct Callback { void (*fn)(); OnlineFeatures* context; Payload payload; __forceinline Callback(OnlineFeatures* p, Method m) { memset(&payload,0,sizeof(payload)); Payload source; memcpy(&source,&m,sizeof(m)); source.words[2]=payload.words[2]; source.words[3]=payload.words[3]; fn=FUN_00431FA0; context=p; memcpy(&payload,&source,sizeof(payload)); } };
struct Request { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(void*, const Callback&, int); };
struct FUN_00433700_Class { void FUN_00433700(FeslFields*, OnlineFeatures*, Method, int, int); };
struct Service { virtual FUN_00433700_Class* v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(FeslFields*, void*, void*, unsigned); };
struct Manager { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void* v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual Service* v24(); };
namespace Fesl { struct Allocator { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(void*,int); static Allocator* GetInstance(); }; }
extern Manager* DAT_00C1D9E4;
extern int DAT_00BF1690;
struct OnlineFeatures { void FUN_00441FE0(); __declspec(noalias) void FUN_0043C480(void**, unsigned*); void FUN_0043DA00(void*, int); void FUN_00442090(void*, int); };
  struct V2 { virtual void a(); virtual void b(); virtual __int64 c(); };
  struct V1 { virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual void e(); virtual void f(); virtual void g(); virtual void h(); virtual void i(); virtual void j(); virtual V2* k(); };
struct FUN_004420E0_Class { int pad0[13]; Manager* manager; void FUN_004420E0(); };
// Registers a callback and submits the pending data or falls back to the next request.
// FUNCTION: 0x004420E0
void FUN_004420E0_Class::FUN_004420E0() {

 OnlineFeatures* self;
 {
 Method m=&OnlineFeatures::FUN_0043DA00; Request* request=(Request*)manager->v24()->v0();
 self=(OnlineFeatures*)((char*)this-8);
 request->v6(&DAT_00BF1690, Callback(self, m), 0);
 void* data; unsigned size=0;
 self->FUN_0043C480(&data,&size);
 unsigned length=size;
 if (length>0)
 {
  FeslFields fields;
  struct { __int64 value; int valid; } key = {0,0};
  key.value=((V1*)DAT_00C1D9E4->v18())->k()->c(); key.valid=1;
  Service* service=DAT_00C1D9E4->v24();
  service->v12(&fields,&key,data,length);
  DAT_00C1D9E4->v24()->v0()->FUN_00433700(&fields,self,&OnlineFeatures::FUN_00442090,0,10000);
  Fesl::Allocator::GetInstance()->v8(data,2);
  fields.Init();
  return;
 }
 }
 self->FUN_00441FE0();
}


