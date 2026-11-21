#include <string.h>

struct __single_inheritance CallbackTarget;
typedef void (CallbackTarget::*Method)(int, int);
struct Callback;
void FUN_00437B40(Callback*, int, int);

struct MethodBinding {
    CallbackTarget* object;
    Method method;

    __forceinline MethodBinding(CallbackTarget* target, Method member) {
        method = member;
        object = target;
    }
};

struct Callback {
    void (*fn)(Callback*, int, int);
    CallbackTarget* object;
    int data[4];

    __forceinline Callback(CallbackTarget* target, Method member)
        : fn(FUN_00437B40) {
        memset(data, 0, sizeof(data));
        MethodBinding binding(target, member);
        memcpy(&object, &binding, sizeof(binding));
    }
};

struct FUN_00420FF0 {
    bool Add(int, Callback, unsigned);
};

struct FUN_00438420_Class {
    char pad0[0x33d4];
    FUN_00420FF0 callbacks;
    void FUN_00438420(int, CallbackTarget*, Method, unsigned);
};

struct FeslFields {
    int data[16];
    void* FUN_00424460(unsigned char*, int);
};

struct FUN_004244C0_Class {
    void Init();
};

struct Container {
    void* FUN_00437BF0(int);
};

struct FeslLookup {
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void vc();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual int v68();
    int FUN_00437650(int);
    Container* FUN_00439C00(const char*);
};

struct FeslInterface {
    void FUN_00438470(int, CallbackTarget*, Method, int, int);
};

struct FeslService {
    virtual FUN_00438420_Class* v0();
    virtual void v4();
    virtual void v8();
    virtual void vc();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c(FeslFields*, void*, void**, int, int);
};

struct FeslManager {
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void vc();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual FeslLookup* v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual FeslService* v60();
};

extern FeslManager* DAT_00C1D9E4;

struct __single_inheritance CallbackTarget {
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual int vc();
    char key[0x64];
    int unk68[4];
    int unk78;
    void FUN_0043E640(int, int);
    void FUN_0043F8F0();
};

typedef void (__thiscall *ServiceCall)(FeslService*, FeslFields*, void*, void**, int, int);

// Starts the operation and reports lookup or initialization failures.
// FUNCTION: 0x0043F8F0
void CallbackTarget::FUN_0043F8F0() {
    int result = vc();
    unk78 = result;
    FeslManager* manager = DAT_00C1D9E4;
    if (!result) {
        FUN_00438420_Class* p = manager->v60()->v0();
        FeslLookup* lookup = DAT_00C1D9E4->v3c();
        int status = lookup->FUN_00437650(-713);
        p->callbacks.Add(status, Callback(this, &CallbackTarget::FUN_0043E640), 0);
        return;
    }
    if (result == -1) {
        FUN_00438420_Class* p = manager->v60()->v0();
        FeslLookup* failureLookup = DAT_00C1D9E4->v3c();
        p->FUN_00438420(failureLookup->FUN_00437650(-717),
                       this, &CallbackTarget::FUN_0043E640, 0);
        return;
    }
    FeslLookup* lookup0 = manager->v3c();
    Container* container = lookup0->FUN_00439C00(key);
    if (container) {
        char* item = (char*)container->FUN_00437BF0(unk78);
        if (item) {
            int buffer[64];
            FeslFields fields;
            fields.FUN_00424460((unsigned char*)buffer, 256);
            void* value = item + 0x3c;
            FeslLookup* lookup = DAT_00C1D9E4->v3c();
            FeslService* service = DAT_00C1D9E4->v60();
            // Preserve the slot address across v68(), then read the function.
            ServiceCall& operation = (*reinterpret_cast<ServiceCall**>(service))[11];
            operation(service, &fields, unk68, &value, 1, lookup->v68());
            ((FeslInterface*)DAT_00C1D9E4->v60()->v0())->FUN_00438470(
                (int)&fields, this, &CallbackTarget::FUN_0043E640, 0, 10000);
            ((FUN_004244C0_Class*)&fields)->Init();
            return;
        }
    }
    FUN_00438420_Class* p = DAT_00C1D9E4->v60()->v0();
    FeslLookup* failureLookup = DAT_00C1D9E4->v3c();
    p->FUN_00438420(failureLookup->FUN_00437650(-715),
                   this, &CallbackTarget::FUN_0043E640, 0);
}
