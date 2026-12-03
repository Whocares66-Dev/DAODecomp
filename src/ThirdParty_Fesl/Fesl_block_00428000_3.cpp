// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/Debug.h"
#include "Fesl/TitleParametersImpl.h"
#include <string.h>
#include <stdlib.h>
#include "Fesl/DebugImpl.h"
#include "Fesl/TagFieldReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/HostResolverImpl.h"
#include "Fesl/RankingService.h"
#include "Fesl/TheaterService.h"
#include "DirtySDK/SocketLookup.h"
#include "ServiceHubImpl.h"
// The SDK's winnt.h and VC8's intrin.h (through the listener lists) declare these two differently.
#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#include "Fesl/ConnectionManagerImpl.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset

extern const char *DAT_00BF1AF0;

// 0x00428940 is ServiceHubImpl's connect step (ecx = the hub; +0x04 lookup manager, +0x48 MAC, +0xE0
// transactor); it stays on its local view until the hub's member-pointer representation is settled.

namespace DirtySDK
{
char *NetConnGetMacAddressString();
}

struct FeslObject;
struct Callback;

void FUN_00431FA0(Callback *, int, int);

struct Callback
{
    void (*invoke)(Callback *, int, int);
    FeslObject *object;
    unsigned words[4];

    __forceinline Callback(FeslObject *target, const void *method, unsigned size)
    {
        memset(words, 0, sizeof(words));
        invoke = FUN_00431FA0;
        object = target;
        memcpy(words, method, size);
    }
};

__forceinline const char *Environment(int mode)
{
    switch (mode)
    {
    case 0:
        return "stest";
    case 1:
        return "";
    case 2:
        return "scert";
    default:
        return "";
    }
}

struct Service
{
    virtual void vf00();
    virtual void vf04(const char *host, int port, const Callback &callback);
    virtual void vf08(const char *, const char *locale, const char *environment, int port, const Callback &callback);
};

struct Connection
{
    virtual void vf00();
    virtual const char *vf04();
    virtual void vf08();
    virtual int vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual const char *vf24();

    char pad4[0x110];
    int mode;
};

struct Provider
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual Connection *vf0C();
};

struct State
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
};

struct Controller
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(int, int *);
};

struct Context
{
    char pad0[0x33C0];
    Controller *controller;
};

struct Manager
{
    char *FUN_00431850();
};


#pragma pointers_to_members(full_generality, multiple_inheritance)
struct FeslObject
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual State *vf6C();

    Service *service;
    char pad8[0x40];
    char mac[0x20];
    char pad68[0x78];
    Context *context;

    void FUN_00423460(short, int);
    void FUN_00428940();
};

// Records the MAC address and starts a connection using the configured host or
// environment.

// From src/ThirdParty_Fesl/0x00428940_FUN_00428940.cpp
// FUNCTION: 0x00428940
void FeslObject::FUN_00428940()
{
    const char *macAddress = DirtySDK::NetConnGetMacAddressString();
    strncpy(mac, macAddress, sizeof(mac) - 1);
    vf6C()->vf0C();
    context->controller->vf08(1, 0);

    Connection *connection = reinterpret_cast<Provider *>(DAT_00C1DA08)->vf0C();
    const char *host = connection->vf24();
    int port = connection->vf0C();

    typedef void (FeslObject::*Method)(short, int);
    Method method;
    if (*host)
    {
        method = &FeslObject::FUN_00423460;
        service->vf04(host, port, Callback(this, &method, sizeof(method)));
        return;
    }

    const char *locale = reinterpret_cast<Manager *>(DAT_00C1DA20)->FUN_00431850() + 0x44A;
    method = &FeslObject::FUN_00423460;
    service->vf08(connection->vf04(), locale, Environment(connection->mode), port,
                  Callback(this, &method, sizeof(method)));
}

const char *DAT_00BF1AF0;
