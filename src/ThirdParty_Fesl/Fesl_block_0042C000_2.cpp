// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/TheaterService.h"
#include "Fesl/TxnPacket.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

// Switches the active handler and invokes its virtual callbacks.

extern char *DAT_00BF194C;
void __fastcall FUN_00427C70(void *, void *, Fesl::TxnPacket *, const char *, unsigned, unsigned, int, int);
// Builds a team message and forwards its attributes.

// Writes the owner count and each owner's ID and type to the message.

int FUN_0041E160(unsigned);
// Writes owner and period fields and forwards the list of values.

#pragma pointers_to_members(full_generality, multiple_inheritance)

struct FeslData
{
    virtual void FUN_00436EF0();
    int unk04;
    short unk08, pad0A;
    char *unk0C;
    int unk10, unk14, unk18, unk1C, unk20, unk24, unk28;
    char unk2C;
    int unk30, unk34, unk38;
    char unk3C;

    FeslData(int *buffer)
    {
        unk0C = (char *)buffer;
        unk04 = 0;
        unk08 = 0;
        unk10 = 256;
        unk14 = 0;
        unk24 = 0;
        unk20 = 0;
        unk1C = 0;
        unk18 = 0;
        *(char *)buffer = 0;
        unk28 = 4;
        unk2C = 0;
        unk34 = 0;
        unk30 = 0;
        unk38 = 1;
        unk3C = 0;
    }
};
void __fastcall FUN_0041F960(FeslData *);

struct TagFieldOwner;
// The callback's owner and signature come from the matched 0x004236F0.
struct Interface
{
    void FUN_004236F0(TagFieldOwner *, int);
};
typedef void (Interface::*Method)(TagFieldOwner *, int);
struct FeslTagCallback;
void FUN_00431FA0(FeslTagCallback *, TagFieldOwner *, int);

struct MethodStorage
{
    int pad0[2];
    int data[4];
    MethodStorage(Method method)
    {
        memset(data, 0, sizeof(data));
        memcpy(data, &method, sizeof(method));
    }
};
struct FeslTagCallback
{
    void (*fn)(FeslTagCallback *, TagFieldOwner *, int);
    Interface *self;
    int data[4];
    FeslTagCallback(Interface *owner, Method method)
    {
        MethodStorage storage(method);
        fn = FUN_00431FA0;
        self = owner;
        memcpy(data, storage.data, sizeof(data));
    }
};
struct Request
{
    virtual void f0();
    virtual void f1();
    virtual void f2(FeslData *, const FeslTagCallback &, int, int);
};
struct Service
{
    virtual Request *f0();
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
    virtual void f13(FeslData *);
};
struct Manager
{
    virtual void f0();
    virtual Service *f1();
};
extern Manager *DAT_00C1D9E4;

// Initializes a temporary message and submits a request with a telemetry
// callback.

// Fills a Fesl TAGD-style message: UID (64-bit decimal) and TYPE ("G" or "P").

// Forwards the request and sets its status and type.

// Sets a tag and three named values on a Fesl object.
struct Transaction
{
    int id;
    char pad04[0x20];
    int unk24;
    char pad28[0x34];
};
struct Logger;
struct LoggerVTable
{
    void *pad[5];
    void(__cdecl *log)(Logger *, int, const char *, ...);
};
struct Logger
{
    LoggerVTable *vtable;
};
extern Logger *DAT_00C1D9E8;
typedef struct
{
    char pad0[0x2c];
    Transaction *first;
    Transaction *last;

  public:
    void FUN_00429F00(Transaction *, int);
    void FUN_0042E390(int);
} FeslContext;
// Cancels transactions associated with the deleted object.

extern unsigned int DAT_00AE12A0[];
extern unsigned int DAT_00AE16A0[];
unsigned int *LowerBoundU32(unsigned int *, unsigned int *, const unsigned int &);
struct FeslGrowResult
{
    bool unk0;
    unsigned int unk4;
};
// Updates a capacity and reports whether a larger size was selected.

extern "C" int __cdecl printf(const char *, ...);
struct FeslPoolNode
{
    FeslPoolNode *left;
    FeslPoolNode *right;
};
struct Allocator
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void deallocate(void *, int);
};
extern Allocator *DAT_00c1d9e0;
class FeslNodePool
{
  public:
    char pad0[0x18];
    FeslPoolNode *unk18;
    char pad1c[4];
    FeslPoolNode *unk20;
    FeslPoolNode *unk24;
    void FUN_0042E5A0(FeslPoolNode *node);
};
// Recursively releases the left branches and iterates through the right
// branches.

// From src/ThirdParty_Fesl/0x0042D3B0_FUN_0042D3B0.cpp
// FUNCTION: 0x0042D3B0
void __fastcall FUN_0042D3B0(void *self)
{
    int buffer[64];
    FeslData message(buffer);
    DAT_00C1D9E4->f1()->f13(&message);
    Method method = &Interface::FUN_004236F0;
    Request *request = DAT_00C1D9E4->f1()->f0();
    request->f2(&message, FeslTagCallback((Interface *)((char *)self - 8), method), 0, 10000);
    FUN_0041F960(&message);
}

// From src/ThirdParty_Fesl/0x0042E390_FUN_0042E390.cpp
// FUNCTION: 0x0042E390
void FeslContext::FUN_0042E390(int object)
{
    int count = last - first;
    if (count)
    {
        for (int i = 0; i != count; ++i)
        {
            Transaction *transaction = (Transaction *)((char *)first + i * 0x5c);
            if (transaction->unk24 == object)
            {
                DAT_00C1D9E8->vtable->log(DAT_00C1D9E8, 0x100, "canceling transaction %i due to object deletion.\n",
                                          transaction->id);
                FUN_00429F00(transaction, -104);
            }
        }
    }
}

// From src/ThirdParty_Fesl/0x0042E400_FUN_0042E400.cpp
// FUNCTION: 0x0042E400
void __fastcall FUN_0042E400(float *self, void *, FeslGrowResult *__restrict result, unsigned int count, float a,
                             float b)
{
    unsigned int total = (unsigned int &)b + (unsigned int &)a;
    if (total > *(unsigned int *)(self + 2))
    {
        if (count == 1)
            count = 0;
        float &needed = b;
        needed = (float)total / self[0];
        float current = (float)count;
        if (needed > current)
        {
            current *= self[1];
            needed = *(needed < current ? &current : &needed);
            float chosen = needed;
            unsigned int selected = *LowerBoundU32(DAT_00AE12A0, DAT_00AE16A0, (unsigned int)chosen);
            float size = (float)selected * self[0];
            *(unsigned int *)(self + 2) = (unsigned int)(float)ceil(size);
            result->unk4 = selected;
            result->unk0 = true;
            return;
        }
        float size = current * self[0];
        *(unsigned int *)(self + 2) = (unsigned int)(float)ceil(size);
    }
    result->unk4 = 0;
    result->unk0 = false;
}

// From src/ThirdParty_Fesl/0x0042E5A0_FUN_0042E5A0.cpp
// FUNCTION: 0x0042E5A0
void FeslNodePool::FUN_0042E5A0(FeslPoolNode *node)
{
    while (node)
    {
        FUN_0042E5A0(node->left);
        FeslPoolNode *next = node->right;
        if (node >= unk20 && node < unk24)
        {
            node->left = unk18;
            unk18 = node;
        }
        else
        {
            if (!DAT_00c1d9e0)
                printf("no FESL allocator defined\n");
            if (DAT_00c1d9e0)
                DAT_00c1d9e0->deallocate(node, 0);
            else
                free(node);
        }
        node = next;
    }
}
