#include <string.h>
#pragma pointers_to_members(full_generality, multiple_inheritance)
struct FeslFields { int data[16]; void* FUN_00424460(unsigned char*, int); void FUN_004244C0(); };
struct Service;
struct Manager { virtual void* v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual Service* v24(); };
struct Request { virtual void v0(); virtual void v1(); virtual void v2(void*, const struct Callback&, int, int); };
struct Service { virtual Request* v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(FeslFields*, int, int, int); };
extern Manager* DAT_00C1D9E4;
void FUN_00431FA0();
void FUN_00441B90();
struct FUN_00441FE0_Class { void FUN_00441FE0(); void FUN_00441B90(); };
struct FUN_004244C0_Class { void Init(); };
typedef void (FUN_00441FE0_Class::*Method)();
struct Callback { void (*a)(); void* b; union { Method method; int data[4]; }; Callback(FUN_00441FE0_Class* p, Method m) { memset(data, 0, sizeof(data)); a = FUN_00431FA0; b = p; method = m; } };
struct Buffer { int data[32]; };
// Initializes a fields buffer and submits a request with callbacks.
// FUNCTION: 0x00441FE0
void FUN_00441FE0_Class::FUN_00441FE0() {
    Buffer buffer;
    FeslFields fields;
    fields.FUN_00424460((unsigned char*)&buffer, 128);
    DAT_00C1D9E4->v24()->v7(&fields, 0, 0, 0);
    Method m = &FUN_00441FE0_Class::FUN_00441B90;
    Service* service = DAT_00C1D9E4->v24();
    Request* req = service->v0();
    req->v2(&fields, Callback(this, m), 0, 10000);
    ((FUN_004244C0_Class*)&fields)->Init();
}

