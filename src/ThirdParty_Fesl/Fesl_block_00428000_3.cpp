#include <string.h>
#include <stdlib.h>
#include "Fesl/Debug.h"
#include "Fesl/FeslUnknown_0041D1C0.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00427EC0.h"
#include "Fesl/FeslUnknown_00428480.h"
#include "Fesl/FeslUnknown_00428B40.h"
#include "DirtySDK/SocketLookup.h"
#include "ServiceHubImpl.h"

extern Fesl::Debug *DAT_00C1D9E8;
extern const char *DAT_00BF1AF0;

// Finishes completed hostname lookups: reports each result and frees the slot.
// FUNCTION: 0x00428290
void Fesl::FeslUnknown_00427EC0::Idle(int)
{
    for (int i = 0; i < 4; ++i)
    {
        Entry &entry = entries[i];
        if ((entry.callbacks.callback || entry.callbacks.payload.fallback) && entry.lookup &&
            entry.lookup->done(entry.lookup))
        {
            --count;
            if (count < 1)
                hub->RemoveListener(this);
            unsigned address = entry.lookup->address;
            int port = entry.port;
            if (entry.callbacks.callback)
                entry.callbacks.callback(&entry.callbacks, port, address);
            else if (entry.callbacks.payload.fallback)
                entry.callbacks.payload.fallback(port, address);
            Fesl::Debug *logger = DAT_00C1D9E8;
            logger->Printf(0x100, "name: %s,port: %d,address: %d\n", entry.lookup->name, entry.port,
                           entry.lookup->address);
            entry.lookup->release(entry.lookup);
            entry.callbacks.Clear();
            entry.port = 0;
            entry.lookup = 0;
        }
    }
}

// FUNCTION: 0x00428730
void Fesl::FeslUnknown_00428480::FUN_00428730(FeslUnknown_0041F960 *request, const char *key, int minRank, int maxRank,
                                              unsigned periodId, int periodPast, int rankOrder)
{
    const char *txn = DAT_00BF1AF0;
    request->FUN_0041FE20();
    request->SetMessageType(0x72616e6b);
    request->FUN_00424690("TXN", txn);
    FUN_00428640(request, key, 1, minRank, maxRank, periodId, periodPast, rankOrder);
    request->FUN_00424580("includeUser", 1);
}

// Builds a MAGU request with LID, GID, NAME, optional B-U- attributes, JOIN status, and optional RT.
// FUNCTION: 0x00428F80
void Fesl::FeslUnknown_00428B40::FUN_00428F80(FeslUnknown_0041F960 *fields, unsigned lid, unsigned gid,
                                              const char *name, FeslUnknown_0041D1C0 *attrs, int status, const char *rt)
{
    fields->FUN_0041FE20();
    fields->SetMessageType(0x5547414d);
    fields->SetUnk28(3);
    fields->FUN_00424580("LID", lid);
    fields->FUN_00424580("GID", gid);
    fields->FUN_00424690("NAME", name);
    if (attrs)
        attrs->vf58(fields, "B-U-", "");
    FUN_00428E90(fields, status);
    if (rt)
        fields->FUN_00424690("RT", rt);
}

// FUNCTION: 0x00429020
void Fesl::FeslUnknown_00428B40::FUN_00429020(FeslUnknown_0041F960 *fields, int lid, int gid,
                                              FeslUnknown_0041D1C0 *attrs)
{
    fields->FUN_0041FE20();
    fields->SetMessageType(0x55474445);
    fields->SetUnk28(3);
    fields->FUN_00424580("LID", lid);
    fields->FUN_00424580("GID", gid);
    attrs->vf58(fields, "D-", "");
}

// FUNCTION: 0x00429080
void Fesl::FeslUnknown_00428B40::FUN_00429080(FeslUnknown_0041F960 *fields, int lid, int gid, int pid,
                                              FeslUnknown_0041D1C0 *attrs, int hostMode)
{
    fields->FUN_0041FE20();
    fields->SetMessageType(0x55504c41);
    fields->SetUnk28(3);
    fields->FUN_00424580("LID", lid);
    fields->FUN_00424580("GID", gid);
    fields->FUN_00424580("PID", pid);
    fields->FUN_00424580("HMO", hostMode);
    attrs->vf58(fields, "P-", "");
}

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

extern Provider *DAT_00C1DA08;
extern Manager *DAT_00C1DA20;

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

    Connection *connection = DAT_00C1DA08->vf0C();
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

    const char *locale = DAT_00C1DA20->FUN_00431850() + 0x44A;
    method = &FeslObject::FUN_00423460;
    service->vf08(connection->vf04(), locale, Environment(connection->mode), port,
                  Callback(this, &method, sizeof(method)));
}

const char *DAT_00BF1AF0;
