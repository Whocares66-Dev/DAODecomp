#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

struct FeslHandler {
    virtual void unk0();
    virtual void unk4(int);
    virtual void unk8(unsigned);
    int unk4data;
    int unk8data;
};
struct FeslNode { int unk0; FeslHandler* unk4; };
struct FeslMap {
    int unk0;
    FeslNode** unk4;
    unsigned unk8;
    void FUN_0042A1B0(FeslNode**, unsigned*);
};
struct FeslState {
    int unk0;
    FeslMap unk4;
    char pad10[0x14];
    FeslHandler* unk24;
    int unk28;
    void FUN_0042C430(unsigned, int);
};
// Switches the active handler and invokes its virtual callbacks.

class FeslBuf {
public:
 char pad[0x18]; int unk18;
 void Reset();
 void FUN_00424690(const char*, const char*);
 void FUN_00424580(const char*, int);
};
extern char* DAT_00BF194C;
void __fastcall FUN_00427C70(void*, void*, FeslBuf*, const char*, unsigned, unsigned, int, int);
struct Team { char id[0x40]; int unk40, unk44, unk48; };
// Builds a team message and forwards its attributes.

struct Message { void FUN_00424580(const char*, unsigned); void FUN_00424690(const char*, const char*); };
struct Owner { unsigned lo, hi, type, unkC; };
// Writes the owner count and each owner's ID and type to the message.

struct FeslObject {
    void FUN_00424690(const char*, const char*);
    void FUN_00424580(const char*, int);
    void FUN_00428530(FeslObject*, const char**, unsigned);
    void FUN_0042CF20(FeslObject*, const void*, const char**, unsigned, unsigned, int);
};
int FUN_0041E160(unsigned);
struct FeslOwner { __int64 unk0; int unk8; };
// Writes owner and period fields and forwards the list of values.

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

// Fills a Fesl TAGD-style message: UID (64-bit decimal) and TYPE ("G" or "P").

struct FeslMsg {
    char pad0[0x18];
    int tag;
    char pad1[0x4];
    int unk20;
    int unk24;
    int kind;
    void FUN_0041FE20();
    void FUN_00424690(const char* key, const char* value);
};

struct FeslRequest {
    int pad[8];
    int unk20;
    void FUN_00424690(const char*, const char*);
};
struct FeslVTable {
    int pad[39];
    void (__thiscall *unk9C)(void*, FeslRequest*, int, int, int, int, int, int, int, int);
};
// Forwards the request and sets its status and type.

extern const char DAT_00AE39A0[];
extern const char DAT_00AE4044[];
extern const char DAT_00AE4048[];
struct FeslTypeObject {
    char pad0[0x18]; int unk18; char pad1[0x0c]; int unk28;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
};

// Sets a tag and three named values on a Fesl object.
struct DaoObj {
    char pad0[0x18];
    int tag18;
    char pad1[0xc];
    int val28;
    void FUN_0041FE20();
    void FUN_00424580(const char* key, int value);
};

struct Transaction { int id; char pad04[0x20]; int unk24; char pad28[0x34]; };
struct Logger;
struct LoggerVTable { void* pad[5]; void (__cdecl *log)(Logger*, int, const char*, ...); };
struct Logger { LoggerVTable* vtable; };
extern Logger* DAT_00C1D9E8;
typedef struct {
    char pad0[0x2c];
    Transaction* first;
    Transaction* last;
public:
    void FUN_00429F00(Transaction*, int);
    void FUN_0042E390(int);
} FeslContext;
// Cancels transactions associated with the deleted object.

extern unsigned int DAT_00AE12A0[];
extern unsigned int DAT_00AE16A0[];
unsigned int* LowerBoundU32(unsigned int*, unsigned int*, const unsigned int&);
struct Result { bool unk0; unsigned int unk4; };
// Updates a capacity and reports whether a larger size was selected.

extern "C" int __cdecl printf(const char*, ...);
struct Node { Node* left; Node* right; };
struct Allocator { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void deallocate(void*, int); };
extern Allocator* DAT_00c1d9e0;
class Unnamed_0042E5A0 {
public:
    char pad0[0x18];
    Node* unk18;
    char pad1c[4];
    Node* unk20;
    Node* unk24;
    void FUN_0042E5A0(Node* node);
};
// Recursively releases the left branches and iterates through the right branches.

// From src/ThirdParty_Fesl/0x0042C430_FUN_0042C430.cpp
// FUNCTION: 0x0042C430
void FeslState::FUN_0042C430(unsigned key, int arg) {

    if (unk24) {
        unk28 = unk24->unk8data;
        unk24->unk8(key);
        unk24 = 0;
    }
    unsigned saved = key;
    FeslNode* result[2];
    FeslMap* map = &unk4;
    map->FUN_0042A1B0(result, &saved);
    FeslHandler* handler = result[0] == map->unk4[map->unk8] ? 0 : result[0]->unk4;
    unk24 = handler;
    if (handler) handler->unk4(arg);
}

// From src/ThirdParty_Fesl/0x0042C580_FUN_0042C580.cpp
// FUNCTION: 0x0042C580
void __fastcall FUN_0042C580(void* self, void*, FeslBuf* buf, char* session, Team* team, unsigned* attributes) {
 char* txn = DAT_00BF194C;
 buf->Reset();
 buf->unk18 = 0x6773756d;
 buf->FUN_00424690("TXN", txn);
 buf->FUN_00424690("sessionId", session);
 buf->FUN_00424690("teamId", (char*)team);
 buf->FUN_00424580("numPlayers", team->unk40);
 buf->FUN_00424580("score", team->unk44);
 buf->FUN_00424580("teamPosition", team->unk48);
 FUN_00427C70(self, (void*)attributes[1], buf, "attributes", attributes[1], attributes[0], 0, 0);
}

// From src/ThirdParty_Fesl/0x0042CE70_FUN_0042CE70.cpp
// FUNCTION: 0x0042CE70
void __stdcall FUN_0042CE70(Message* msg, Owner* owners, unsigned count) {
    struct { int data[8]; } key, value;
    msg->FUN_00424580("owners.[]", count);
    if (owners) {
        for (unsigned i = 0; i < count; ++i, ++owners) {
            sprintf((char*)&key, "owners.%d.ownerId", i);
            sprintf((char*)&value, "%I64d", owners->lo, owners->hi);
            msg->FUN_00424690((char*)&key, (char*)&value);
            sprintf((char*)&key, "owners.%d.ownerType", i);
            msg->FUN_00424580((char*)&key, owners->type);
        }
    }
}

// From src/ThirdParty_Fesl/0x0042CF20_FUN_0042CF20.cpp
// FUNCTION: 0x0042CF20
void FeslObject::FUN_0042CF20(FeslObject* object, const void* ownerPtr, const char** values, unsigned count, unsigned period, int past)
{
    int buf[8];
    const FeslOwner* owner = (const FeslOwner*)ownerPtr;
    if (owner) {
        sprintf((char*)buf, "%I64d", owner->unk0);
        object->FUN_00424690("owner", (char*)buf);
        object->FUN_00424580("ownerType", owner->unk8);
    }
    object->FUN_00424580("periodId", FUN_0041E160(period));
    object->FUN_00424580("periodPast", past);
    FUN_00428530(object, values, count);
}

// From src/ThirdParty_Fesl/0x0042D3B0_FUN_0042D3B0.cpp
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

// From src/ThirdParty_Fesl/0x0042D670_FUN_0042D670.cpp
// FUNCTION: 0x0042D670
void __stdcall FUN_0042D670(FeslMsg* msg, __int64 uid, int type)
{
    int buf[8];
    msg->FUN_0041FE20();
    msg->tag = 0x47444154;
    msg->kind = 3;
    sprintf((char*)buf, "%I64d", uid);
    msg->FUN_00424690("UID", (char*)buf);
    switch (type) {
    case 0:
        msg->FUN_00424690("TYPE", "G");
        break;
    case 1:
        msg->FUN_00424690("TYPE", "P");
        break;
    }
}

// From src/ThirdParty_Fesl/0x0042DE80_FUN_0042DE80.cpp
// FUNCTION: 0x0042DE80
void __fastcall FUN_0042DE80(FeslVTable** self, void*, FeslRequest* req, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11) {
    (*self)->unk9C(self, req, a3, a4, a6, a7, a8, a9, a10, a11);
    req->unk20 = -112;
    switch (a5) {
    case 0: req->FUN_00424690("TYPE", "G"); break;
    case 1: req->FUN_00424690("TYPE", "P"); break;
    }
}

// From src/ThirdParty_Fesl/0x0042DF00_FUN_0042DF00.cpp
// FUNCTION: 0x0042DF00
void __stdcall FUN_0042DF00(FeslTypeObject* object, int type)
{
    object->FUN_0041FE20();
    object->unk18 = 0x5247414d;
    object->unk28 = 3;
    switch (type) {
    case 0: object->FUN_00424690(DAT_00AE39A0, DAT_00AE4044); break;
    case 1: object->FUN_00424690(DAT_00AE39A0, DAT_00AE4048); break;
    }
}

// From src/ThirdParty_Fesl/0x0042DF60_FUN_0042DF60.cpp
// FUNCTION: 0x0042DF60
void __stdcall FUN_0042DF60(DaoObj* param_1, int param_2, int param_3, int param_4)
{
    param_1->FUN_0041FE20();
    param_1->tag18 = 0x484c5354;
    param_1->val28 = 3;
    param_1->FUN_00424580("LID", param_2);
    param_1->FUN_00424580("GID", param_3);
    param_1->FUN_00424580("HPID", param_4);
}

// From src/ThirdParty_Fesl/0x0042E390_FUN_0042E390.cpp
// FUNCTION: 0x0042E390
void FeslContext::FUN_0042E390(int object)
{
    int count = last - first;
    if (count) {
        for (int i = 0; i != count; ++i) {
            Transaction* transaction = (Transaction*)((char*)first + i * 0x5c);
            if (transaction->unk24 == object) {
                DAT_00C1D9E8->vtable->log(DAT_00C1D9E8, 0x100, "canceling transaction %i due to object deletion.\n", transaction->id);
                FUN_00429F00(transaction, -104);
            }
        }
    }
}

// From src/ThirdParty_Fesl/0x0042E400_FUN_0042E400.cpp
// FUNCTION: 0x0042E400
void __fastcall FUN_0042E400(float* self, void*, Result* __restrict result, unsigned int count, float a, float b)
{
    unsigned int total = (unsigned int&)b + (unsigned int&)a;
    if (total > *(unsigned int*)(self + 2)) {
        if (count == 1) count = 0;
        float& needed = b;
        needed = (float)total / self[0];
        float current = (float)count;
        if (needed > current) {
            current *= self[1];
            needed = *(needed < current ? &current : &needed);
            float chosen = needed;
            unsigned int selected = *LowerBoundU32(DAT_00AE12A0, DAT_00AE16A0, (unsigned int)chosen);
            float size = (float)selected * self[0];
            *(unsigned int*)(self + 2) = (unsigned int)(float)ceil(size);
            result->unk4 = selected;
            result->unk0 = true;
            return;
        }
        float size = current * self[0];
        *(unsigned int*)(self + 2) = (unsigned int)(float)ceil(size);
    }
    result->unk4 = 0;
    result->unk0 = false;
}

// From src/ThirdParty_Fesl/0x0042E5A0_FUN_0042E5A0.cpp
// FUNCTION: 0x0042E5A0
void Unnamed_0042E5A0::FUN_0042E5A0(Node* node) {
    while (node) {
        FUN_0042E5A0(node->left);
        Node* next = node->right;
        if (node >= unk20 && node < unk24) {
            node->left = unk18;
            unk18 = node;
        } else {
            if (!DAT_00c1d9e0) printf("no FESL allocator defined\n");
            if (DAT_00c1d9e0) DAT_00c1d9e0->deallocate(node, 0);
            else free(node);
        }
        node = next;
    }
}
