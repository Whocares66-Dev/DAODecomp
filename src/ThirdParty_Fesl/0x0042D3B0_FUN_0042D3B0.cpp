#include <string.h>
#pragma pointers_to_members(full_generality, multiple_inheritance)

struct FeslData {
    virtual void FUN_00436EF0();
    int unk04;
    short unk08, pad0A;
    char* unk0C;
    int unk10, unk14, unk18, unk1C, unk20, unk24, unk28;
    char unk2C;
    int unk30, unk34, unk38;
    char unk3C;

    FeslData(int* buffer) {
        unk0C = (char*)buffer;
        unk04 = 0;
        unk08 = 0;
        unk10 = 256;
        unk14 = 0;
        unk24 = 0;
        unk20 = 0;
        unk1C = 0;
        unk18 = 0;
        *(char*)buffer = 0;
        unk28 = 4;
        unk2C = 0;
        unk34 = 0;
        unk30 = 0;
        unk38 = 1;
        unk3C = 0;
    }
};
void __fastcall FUN_0041F960(FeslData*);

struct TagFieldOwner;
// The callback's owner and signature come from the matched 0x004236F0.
struct Interface {
    void FUN_004236F0(TagFieldOwner*, int);
};
typedef void (Interface::*Method)(TagFieldOwner*, int);
struct Callback;
void FUN_00431FA0(Callback*, TagFieldOwner*, int);

struct MethodStorage {
    int pad0[2];
    int data[4];
    MethodStorage(Method method) {
        memset(data, 0, sizeof(data));
        memcpy(data, &method, sizeof(method));
    }
};
struct Callback {
    void (*fn)(Callback*, TagFieldOwner*, int);
    Interface* self;
    int data[4];
    Callback(Interface* owner, Method method) {
        MethodStorage storage(method);
        fn = FUN_00431FA0;
        self = owner;
        memcpy(data, storage.data, sizeof(data));
    }
};
struct Request {
    virtual void f0();
    virtual void f1();
    virtual void f2(FeslData*, const Callback&, int, int);
};
struct Service {
    virtual Request* f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13(FeslData*);
};
struct Manager {
    virtual void f0();
    virtual Service* f1();
};
extern Manager* DAT_00C1D9E4;

// Initializes a temporary message and submits a request with a telemetry callback.
// FUNCTION: 0x0042D3B0
void __fastcall FUN_0042D3B0(void* self) {
    int buffer[64];
    FeslData message(buffer);
    DAT_00C1D9E4->f1()->f13(&message);
    Method method = &Interface::FUN_004236F0;
    Request* request = DAT_00C1D9E4->f1()->f0();
    request->f2(&message, Callback((Interface*)((char*)self - 8), method), 0, 10000);
    FUN_0041F960(&message);
}
