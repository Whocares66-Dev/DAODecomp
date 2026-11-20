#include <string.h>
struct FUN_00424420_Type { int data[16]; FUN_00424420_Type(); };
struct FUN_004244C0_Class { void Init(); };
void FUN_00431FA0();
void FUN_00434530();
struct Callback { void (*fn)(); void* obj; Callback(void (*f)(), void* o) : fn(f), obj(o) {} Callback() {} };
struct Request { Callback a; Callback b; int x[2]; };
struct FeslTask { virtual void v0(); virtual void v1(); virtual void submit(FUN_00424420_Type*, Request*, int, int); };
struct FeslService { virtual FeslTask* task(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void setup(FUN_00424420_Type*, const char*); };
struct FeslInner { char pad[0x6c]; FeslService* service; };
struct FeslOuter { char pad[0x80]; FeslInner* inner; };
struct FUN_00435560_Class { int unk0; FeslOuter* outer; void FUN_00435560(const char*); };
__forceinline void Submit(FeslTask* task, FUN_00424420_Type* local, void (*a)(), void* ao, Callback b) {
    Request request;
    memset(&request.b, 0, 16);
    request.a.fn = a; request.a.obj = ao; request.b = b;
    task->submit(local, &request, 0, 30000);
}
// Prepares and submits a Fesl request.
// FUNCTION: 0x00435560
void FUN_00435560_Class::FUN_00435560(const char* name) {
    FUN_00424420_Type local;
    if (name && !*name) name = 0;
    outer->inner->service->setup(&local, name);
    Submit(outer->inner->service->task(), &local, FUN_00431FA0, this, Callback(FUN_00434530, 0));
    ((FUN_004244C0_Class*)&local)->Init();
}
