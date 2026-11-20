#include <string.h>
struct FUN_00424420_Type {
    int data[16];
    FUN_00424420_Type();
    void Init();
};
struct FUN_004244C0_Class { void Init(); };
struct Handler {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c(FUN_00424420_Type*);
};
void FUN_00431FA0();
#pragma pointers_to_members(full_generality, multiple_inheritance)
struct FUN_004362D0_Class; typedef void (FUN_004362D0_Class::*Method)();
struct Callback { void (*fn)(); void* self; union { Method method; int data[4]; }; Callback(FUN_004362D0_Class* p, Method m) { memset(data, 0, sizeof(data)); fn = FUN_00431FA0; self = p; method = m; } };
struct Service { virtual void v00(); virtual void v04(); virtual void v08(FUN_00424420_Type*, const Callback&, int, int); };
struct Intermediate { virtual Service* v00(); };
struct Manager { virtual void v00(); virtual Intermediate* v04(); char pad[0x68]; Handler* handler; };
struct Context { char pad[0x80]; Manager* manager; };
void FUN_00431FA0();
void FUN_00435EC0();
struct FUN_004362D0_Class { int unk00; Context* context; void FUN_004362D0(); void FUN_00435EC0(); };
// Initializes a request and submits it to the service with a callback.
// FUNCTION: 0x004362D0
void FUN_004362D0_Class::FUN_004362D0() {
    FUN_00424420_Type request;
    context->manager->handler->v5c(&request);
    Method m = &FUN_004362D0_Class::FUN_00435EC0;
    Service* service = context->manager->v04()->v00();
    service->v08(&request, Callback(this, m), 0, 10000);
    ((FUN_004244C0_Class*)&request)->Init();
}


