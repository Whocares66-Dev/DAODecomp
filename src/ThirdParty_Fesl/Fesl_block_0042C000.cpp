// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <stdio.h>
#include <string.h>
#include "Fesl/FeslDateTime.h"

class TagFieldOwner
{
  public:
    char pad[0x20];
    int error;
};
struct FeslConnectContext
{
    TagFieldOwner *owner;
    int theaterIp[16], messengerIp[16], addressRemapping[256];
    int theaterPort, messengerPort, timeout;
    Fesl::FeslDateTime date;
    FeslConnectContext(TagFieldOwner *);
};
FeslConnectContext *__fastcall FUN_004227E0(FeslConnectContext *, void *, TagFieldOwner *);
void __fastcall FUN_00422E30(char *, void *, const char *);
void FUN_00422CF0(char *, TagFieldOwner *);
struct FeslWrapper
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void *f3();
    void FUN_00433E30(int, int, int, const char *);
};
struct FeslTime
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void format(char *, int);
};
struct FeslService
{
    virtual void f00();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual void f05();
    virtual void f06();
    virtual void f07();
    virtual void f08();
    virtual void f09();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual FeslTime *f28();
    virtual FeslTime *f29();
    virtual __int64 f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35(void *);
    void FUN_00433E30(int, int, int, const char *);
};
extern FeslService *DAT_00C1DA20;
struct Log
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void __cdecl f5(int, const char *, ...);
};
extern Log *DAT_00C1D9E8;
struct FeslConnection
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5(char *, int);
    virtual void f6(char *, int);
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10(char *);
};
struct FeslTimer
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6(int);
};
struct FeslState
{
    char pad0[4];
    FeslConnection *connection;
    char pad8[0xd4];
    FeslTimer *timer;
};
struct FeslManager
{
    virtual void f0();
    virtual void f1();
    virtual void f2(int, int);
};
__forceinline void Notify(FeslManager *m)
{
    m->f2(4, 0);
}
struct FeslRoot
{
    char pad[0x33c0];
    FeslManager *manager;
};
struct FeslHandler
{
    virtual FeslRoot *f0();
    FeslWrapper wrapper;
    char pad[8];
    bool initialized, enabled;
    void FUN_0042C050(TagFieldOwner *);
};
#pragma pack(push, 1)
struct TimeBuffer
{
    char first;
    int a, b, c, d, e, f, g;
    short h;
    char last;
};
struct DiffBuffer
{
    char first;
    int data[16];
};
struct RemapBuffer
{
    int data[25];
    void FUN_00422E30(const char *);
};
#pragma pack(pop)
// Applies connection settings from a successful hello transaction.

// Forwards one argument to the hello-response handler.

class CallbackTarget
{
  public:
    void Forward(void *value);
};

class FeslObject
{
  public:
    void FUN_00424580(unsigned, unsigned);
    void FUN_00424690(const char *, const char *);
};
class FeslContext;
void FUN_004277E0(FeslContext *, const char *, unsigned);
struct FeslTelemetryEntry
{
    unsigned ut, pt;
    const char *k;
    float v;
    const char *t;
};
// Serializes a list of entries with indexed keys.

class FeslBuf
{
  public:
    char pad[0x18];
    int unk18;
    void Reset();
    void FUN_00424690(const char *, const char *);
    void FUN_00424580(const char *, int);
};
extern char *DAT_00BF1940;
void __fastcall FUN_00427C70(void *, void *, FeslBuf *, const char *, unsigned, unsigned, int, int);
// Builds a game message and forwards its attributes.

struct FeslOwnerId
{
    unsigned lo, hi, type;
};
struct Message
{
    char pad[0x18];
    int tag;
    void FUN_0041FE20();
    void FUN_00424690(const char *, const char *);
    void FUN_00424580(const char *, unsigned);
};
extern char *DAT_00BF197C;
extern void __cdecl FUN_0042C2E0(Message *, const char *, int, int);
extern char DAT_00ADFF52[];
// Builds a message with session and owner information and sends it.

struct FeslMsg
{
    char pad0[0x18];
    int type;
    void FUN_0041FE20();
    void FUN_00424690(const char *key, const char *value);
    void FUN_00424580(const char *key, int value);
};

extern char *DAT_00BF19B8;

// Builds a Fesl request message: TXN, gameId, userId (64-bit as text),
// includeStats.

extern char *DAT_00BF1AB4;
struct TxnObject
{
    int pad[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char *, char *);
    void FUN_0042CF20(void *, int, unsigned, int, int, int);
    void FUN_0042CFC0(void *, int, unsigned, int, int, int);
};
// Initializes a transaction and forwards it with five parameters.

struct Thing
{
    int pad[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char *, const char *);
};
struct Thing2
{
    void FUN_0042CF20(Thing *, void *, int, unsigned, int, int);
    void FUN_0042D1D0(Thing *, void *, int, unsigned, int, int);
};
extern char *DAT_00BF1AC0;
// Initializes a transaction and forwards it with the supplied arguments.

struct ClockVtable
{
    void *unk0;
    void *unk4;
    unsigned(__thiscall *time)(void *);
    void(__thiscall *begin)(void *);
    void *unk10;
    void(__thiscall *end)(void *);
};
struct FeslClock
{
    ClockVtable *vtable;
};
extern FeslClock PTR_PTR_00bf1dd4;
struct LoggerVtable
{
    void *unk0[5];
    void(__cdecl *log)(void *, int, const char *, ...);
};
struct Logger
{
    LoggerVtable *vtable;
};
extern Logger *DAT_00c1d9e8;
struct Service
{
    virtual void unk0();
    virtual void idle(unsigned);
};
void __fastcall FUN_00428900(void *);
class ServiceHubImpl
{
  public:
    char pad0[8];
    Service *services[16];
    char pad48[0x20];
    unsigned unk68;
    void Idle();
};

// Sets a tag and adds the USER and TYPE values to the object.

struct FeslRequest
{
    void FUN_00424690(const char *, const char *);
};
struct FeslVTable
{
    int pad[39];
    void(__thiscall *unk9C)(void *, FeslRequest *, int, int, int, const char *, int, int, int, int);
};
// Forwards the request and adds user and type fields.

// From src/ThirdParty_Fesl/0x0042C050_FUN_0042C050.cpp
// FUNCTION: 0x0042C050
void FeslHandler::FUN_0042C050(TagFieldOwner *fields)
{
    FeslState *state = (FeslState *)wrapper.f3();
    if (fields->error == 0)
    {
        FeslConnectContext context(fields);
        DAT_00C1DA20->f35(&context.date);
        FeslConnection *connection = state->connection;
        connection->f5((char *)context.theaterIp, context.theaterPort);
        connection->f6((char *)context.messengerIp, context.messengerPort);
        RemapBuffer remapBuf;
        char *remap = (char *)remapBuf.data;
        remap[0] = 0;
        remap[33] = 0;
        remap[66] = 0;
        remapBuf.FUN_00422E30("");
        FUN_00422CF0(remap, fields);
        state->connection->f10(remap);
        state->timer->f6(context.timeout * 1000);
        if (enabled && !initialized)
        {
            FeslRoot *root = f0();
            FeslManager *m = root->manager;
            m->f2(4, 0);
        }
        TimeBuffer local;
        TimeBuffer utc;
        memset(&local.a, 0, 31);
        memset(&utc.a, 0, 31);
        local.first = 0;
        utc.first = 0;
        DiffBuffer diffBuf;
        diffBuf.first = 0;
        memset(diffBuf.data, 0, 64);
        char *diff = (char *)&diffBuf;
        DAT_00C1DA20->f29()->format((char *)&local, 32);
        DAT_00C1DA20->f28()->format((char *)&utc, 32);
        sprintf(diff, "%I64d", DAT_00C1DA20->f30());
        DAT_00C1D9E8->f5(128, "Adjusted Local Time (Local Timezone): %s\n", &local);
        DAT_00C1D9E8->f5(128, "Adjusted Local Time (Server Timezone, UTC): %s\n", &utc);
        DAT_00C1D9E8->f5(128, "Time Difference (Seconds): %s\n", diff);
        initialized = true;
    }
    else
        DAT_00C1DA20->FUN_00433E30(fields->error, 2, 5, "Hello txn is in error.");
}

// From src/ThirdParty_Fesl/0x0042C2B0_FUN_0042C2B0.cpp
// FUNCTION: 0x0042C2B0
void __cdecl FUN_0042C2B0(void *arg, FeslHandler *object)
{
    object->FUN_0042C050((TagFieldOwner *)arg);
}

// From src/ThirdParty_Fesl/0x0042C2C0_FUN_0042C2C0.cpp
// FUNCTION: 0x0042C2C0
void __cdecl FUN_0042C2C0(void *value, void *userData)
{
    ((CallbackTarget *)userData)->Forward(value);
}

// From src/ThirdParty_Fesl/0x0042C2E0_FUN_0042C2E0.cpp
// FUNCTION: 0x0042C2E0
void FUN_0042C2E0(FeslObject *object, const char *prefix, FeslTelemetryEntry *entries, unsigned count)
{
    struct Buffer
    {
        int words[16];
    } keybuf, valuebuf;
    char *key = (char *)&keybuf;
    char *value = (char *)&valuebuf;
    sprintf(key, "%ss.[]", prefix);
    object->FUN_00424580((unsigned)key, count);
    for (unsigned i = 0; i < count; ++i)
    {
        sprintf(key, "%ss.%d.ut", prefix, i);
        object->FUN_00424580((unsigned)key, entries[i].ut);
        sprintf(key, "%ss.%d.k", prefix, i);
        object->FUN_00424690(key, entries[i].k);
        sprintf(key, "%ss.%d.v", prefix, i);
        sprintf(value, "%.4f", (double)entries[i].v);
        object->FUN_00424690(key, value);
        sprintf(key, "%ss.%d.t", prefix, i);
        object->FUN_00424690(key, entries[i].t);
        sprintf(key, "%ss.%d.pt", prefix, i);
        FUN_004277E0((FeslContext *)object, key, entries[i].pt);
    }
}

// From src/ThirdParty_Fesl/0x0042C4A0_FUN_0042C4A0.cpp
// FUNCTION: 0x0042C4A0
void __fastcall FUN_0042C4A0(void *self, void *, FeslBuf *buf, char *session, char *game, unsigned *attributes)
{
    char *txn = DAT_00BF1940;
    buf->Reset();
    buf->unk18 = 0x6773756d;
    buf->FUN_00424690("TXN", txn);
    buf->FUN_00424690("sessionId", session);
    buf->FUN_00424580("ranked", game[0] != 0);
    buf->FUN_00424580("clan", game[1] != 0);
    buf->FUN_00424580("rounds", 1);
    buf->FUN_00424580("secondsPerRound", *(int *)(game + 4));
    buf->FUN_00424580("gameDuration", *(int *)(game + 8));
    buf->FUN_00424690("venueId", game + 12);
    buf->FUN_00424690("gameMode", game + 0x4c);
    unsigned first = *(volatile unsigned *)attributes;
    unsigned second = *(volatile unsigned *)(attributes + 1);
    FUN_00427C70(self, (void *)second, buf, "attributes", second, first, 0, 0);
}

// From src/ThirdParty_Fesl/0x0042C910_FUN_0042C910.cpp
// FUNCTION: 0x0042C910
void __stdcall FUN_0042C910(Message *msg, char *session, FeslOwnerId *owner, int a, int b)
{
    struct
    {
        int data[8];
    } buffer;
    char *txn = DAT_00BF197C;
    msg->FUN_0041FE20();
    msg->tag = 0x6773756d;
    msg->FUN_00424690("TXN", txn);
    msg->FUN_00424690("sessionId", session);
    msg->FUN_00424580("ownerType", owner->type);
    sprintf((char *)&buffer, "%I64d", *(__int64 *)&owner->lo);
    msg->FUN_00424690("ownerId", (char *)&buffer);
    FUN_0042C2E0(msg, DAT_00ADFF52, a, b);
}

// From src/ThirdParty_Fesl/0x0042CCB0_FUN_0042CCB0.cpp
// FUNCTION: 0x0042CCB0
void __stdcall FUN_0042CCB0(FeslMsg *msg, const char *gameId, __int64 userId, bool includeStats)
{
    int b[8];
    char *buf = (char *)b;
    char *txn = DAT_00BF19B8;
    msg->FUN_0041FE20();
    msg->type = 0x6773756d;
    msg->FUN_00424690("TXN", txn);
    msg->FUN_00424690("gameId", gameId);
    sprintf(buf, "%I64d", userId);
    msg->FUN_00424690("userId", buf);
    msg->FUN_00424580("includeStats", includeStats ? 1 : 0);
}

// From src/ThirdParty_Fesl/0x0042CFC0_FUN_0042CFC0.cpp
// FUNCTION: 0x0042CFC0
void TxnObject::FUN_0042CFC0(void *a, int b, unsigned c, int d, int e, int f)
{
    char *value = DAT_00BF1AB4;
    TxnObject *txn = (TxnObject *)a;
    txn->FUN_0041FE20();
    (txn->unk18 = 0x72616e6b, txn)->FUN_00424690("TXN", value);
    FUN_0042CF20(a, b, c, d, e, f);
}

// From src/ThirdParty_Fesl/0x0042D1D0_FUN_0042D1D0.cpp
// FUNCTION: 0x0042D1D0
void Thing2::FUN_0042D1D0(Thing *txn, void *arg2, int arg3, unsigned arg4, int arg5, int arg6)
{
    char *value = DAT_00BF1AC0;
    txn->FUN_0041FE20();
    txn->unk18 = 0x72616e6b;
    txn->FUN_00424690("TXN", value);
    FUN_0042CF20(txn, arg2, arg3, arg4, arg5, arg6);
}

// From src/ThirdParty_Fesl/0x0042D310_ServiceHubImpl_Idle.cpp
// FUNCTION: 0x0042D310
void ServiceHubImpl::Idle()
{
    PTR_PTR_00bf1dd4.vtable->begin(&PTR_PTR_00bf1dd4);
    unsigned now = PTR_PTR_00bf1dd4.vtable->time(&PTR_PTR_00bf1dd4);
    unsigned elapsed = now - unk68;
    if (elapsed > 10000 && unk68 > 0)
        DAT_00c1d9e8->vtable->log(DAT_00c1d9e8, 0, "ServiceHubImpl::Idle starved - %d ms\n", elapsed);
    unk68 = now;
    FUN_00428900(this);
    Service **p = services;
    for (int i = 16; i; ++p, --i)
        if (*p)
        {
            unsigned t = PTR_PTR_00bf1dd4.vtable->time(&PTR_PTR_00bf1dd4);
            (*p)->idle(t);
        }
    PTR_PTR_00bf1dd4.vtable->end(&PTR_PTR_00bf1dd4);
}

// From src/ThirdParty_Fesl/0x0042DD20_FUN_0042DD20.cpp
// FUNCTION: 0x0042DD20
void __fastcall FUN_0042DD20(FeslVTable **self, void *, FeslRequest *req, const char *user, int a3, int a4, int type,
                             int a6, const char *a7, int a8, int a9, int a10, int a11)
{
    (*self)->unk9C(self, req, a3, a4, a6, a7, a8, a9, a10, a11);
    req->FUN_00424690("USER", user);
    req->FUN_00424690("R-USER", user);
    switch (type)
    {
    case 0:
        req->FUN_00424690("TYPE", "G");
        break;
    case 1:
        req->FUN_00424690("TYPE", "P");
        break;
    }
}
