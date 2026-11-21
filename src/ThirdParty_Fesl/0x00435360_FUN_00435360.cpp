#pragma pointers_to_members(full_generality, multiple_inheritance)
struct FeslFields { int data[16]; void* FUN_00424460(unsigned char*, int); void FUN_004244C0(); };
struct OnlineFeatures;
typedef void (OnlineFeatures::*MemberCallback)(void*, int);
struct FUN_00433700_Class { void FUN_00433700(FeslFields*, OnlineFeatures*, MemberCallback, int, int); };
struct Requester { virtual FUN_00433700_Class* Send() = 0; };
struct Handler { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void Make(FeslFields*, const char*, const char*, const char*, const char*, int); };
struct Service { virtual void v0(); virtual Requester* GetRequester(); char pad[0x68]; Handler* handler; };
struct Context { char pad[0x80]; Service* service; };
struct Buffer { int data[0x12a]; const char* FUN_004320C0(const char*, const char*, const char*, const char*); };
struct Storage { int data[0x100]; };
struct String { void FUN_004311F0(const char*); };
struct OnlineFeatures { char pad0[4]; Context* context; char pad8[8]; String str; char pad14[0x4a4]; int pending; void FUN_004341F0(void*, int); void FUN_00435360(const char*, const char*, const char*, const char*, int); };
#include <intrin.h>
// Builds and sends a request and stores its pending identifier.
// FUNCTION: 0x00435360
void OnlineFeatures::FUN_00435360(const char* a, const char* b, const char* c, const char* d, int e) {
 if (!pending) {
  FeslFields fields; Storage data; Buffer buf;
  fields.FUN_00424460((unsigned char*)&data, 0x400);
  bool hasText = false; if (c) { hasText = *c != 0; _ReadWriteBarrier(); }
  if (c && hasText) context->service->handler->Make(&fields, 0, 0, d, c, e);
  else context->service->handler->Make(&fields, a, b, d, 0, e);
  context->service->GetRequester()->Send()->FUN_00433700(&fields, this, &OnlineFeatures::FUN_004341F0, 0, 20000);
  pending = fields.data[9];
  str.FUN_004311F0(buf.FUN_004320C0(a,b,c,d));
  fields.FUN_004244C0();
 }
}


