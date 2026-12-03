// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "DirtySDK/TelemApi.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ConnectionStateNotifier.h"
#include "Fesl/SessionSettings.h"
#include "Fesl/SystemService.h"
#include "Fesl/TitleParametersImpl.h"
#include "Fesl/TxnPacket.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <intrin.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct PendingEntry
{
    int id;
    char pad04[0x58];
};
struct FeslOwner
{
    char pad0[0x2c];
    PendingEntry *first;
    PendingEntry *last;
    void FUN_00429F00(PendingEntry *, int);
    void FUN_0042E340(int);
    __forceinline PendingEntry *Find(int value)
    {
        unsigned count = last - first;
        unsigned i = 0;
        if (count)
        {
            PendingEntry *start = *(PendingEntry *volatile *)&first;

            do
            {
                PendingEntry *p = start + i;
                if (p->id == value)
                    return p;
                ++i;
            } while (i < count);
        }
        return 0;
    }
};

void *__stdcall FUN_00421550(size_t);
void __fastcall FUN_004215A0(void *, void *, void *, int);
typedef void *(__thiscall *Allocate)(char **, size_t);
typedef void(__thiscall *Deallocate)(char **, void *, int);
template <class T> __forceinline const T &maxval(const T &a, const T &b)
{
    return a < b ? b : a;
}
__forceinline char *copyRange(const char *first, const char *last, char *out)
{
    memmove(out, first, last - first);
    return out + (last - first);
}

extern "C" int __cdecl printf(const char *, ...);
struct Quad
{
    int a, b, c, d;
};
struct FeslBlock
{
    int a;
    int b;
    void *c;
};
struct FeslItem
{
    int x[21];
    FeslBlock *block;
    int last;
};

struct FeslObject;
struct FeslHandler;
void __cdecl FUN_00427480(void *value, Fesl::SystemService *context);
void __cdecl FUN_00427490(void *value, FeslObject *object);
void __cdecl FUN_0042C2B0(void *arg, FeslHandler *object);
void __cdecl FUN_0042C2C0(void *value, void *userData);

namespace Fesl
{
extern LegacyCommand g_fsysCmdPing;
extern LegacyCommand g_fsysCmdGoodbye;
extern LegacyCommand g_fsysCmdMemCheck;
} // namespace Fesl

struct Wrapper
{
    void FUN_0042E6E0(const char *, const char *);
    void FUN_0042ECE0(const char *);
};

struct FeslRecord
{
    int data[23];
};
struct FeslArray
{
    FeslRecord *first;
    FeslRecord *last;
    FeslRecord *end;
    FeslRecord *FUN_0042A2D0(unsigned);
    void FUN_0042E7F0(FeslRecord *, FeslRecord *);
    void FUN_004215A0(FeslRecord *, int);
    void FUN_0042ED70(unsigned);
};
FeslRecord **__cdecl FUN_00425BC0(FeslRecord **, FeslRecord *, FeslRecord *, FeslRecord *, unsigned);

// From src/ThirdParty_Fesl/0x0042E340_FUN_0042E340.cpp
// FUNCTION: 0x0042E340
void FeslOwner::FUN_0042E340(int value)
{
    FUN_00429F00(Find(value), -0x68);
}

// From src/ThirdParty_Fesl/0x0042E6E0_FUN_0042E6E0.cpp
// FUNCTION: 0x0042E6E0
char **__fastcall FUN_0042E6E0(char **self, void *, const char *first, const char *last)
{
    if (first != last)
    {
        size_t count = last - first;
        size_t length = self[1] - self[0];
        size_t capacity = self[2] - self[0] - 1;
        if (length + count > capacity)
        {
            size_t needed = length + count;
            size_t grown = capacity > 8 ? capacity * 2 : 8;
            size_t n = maxval(grown, needed) + 1;
            char *dst = (char *)((Allocate)FUN_00421550)(self, n);
            char *end = copyRange(self[0], self[1], dst);
            end = copyRange(first, last, end);
            *end = 0;
            int oldcapacity = self[2] - self[0];
            if (oldcapacity > 1)
                ((Deallocate)FUN_004215A0)(self, self[0], oldcapacity);
            self[0] = dst;
            self[1] = end;
            self[2] = dst + n;
        }
        else
        {
            copyRange(first + 1, last, self[1] + 1);
            self[1][count] = 0;
            *self[1] = *first;
            self[1] += count;
        }
    }
    return self;
}

// From src/ThirdParty_Fesl/0x0042E7F0_FUN_0042E7F0.cpp
// FUNCTION: 0x0042E7F0
void __stdcall FUN_0042E7F0(FeslItem *first, FeslItem *end)
{
    if (first < end)
    {
        int *p = &first->x[10];
        do
        {
            FeslBlock *b = *(FeslBlock **)(p + 11);
            if (b)
            {
                if (!DAT_00C1D9E0)
                    printf("no FESL allocator defined\n");
                DAT_00C1D9E0->vf08_Free(b->c, 1);
                b->b = 0;
                b->a = 0;
                b->c = 0;
                if (!DAT_00C1D9E0)
                    printf("no FESL allocator defined\n");
                if (DAT_00C1D9E0)
                    DAT_00C1D9E0->vf08_Free(b, 0);
                else
                    free(b);
            }
            p[-9] = 0;
            first->x[0] = 0;
            p[4] = 0;
            p[5] = 0;
            p[10] = 0;
            *(FeslBlock **)(p + 11) = 0;
            p[9] = 0;
            p[-2] = 0;
            p[-1] = 0;
            _ReadWriteBarrier();
            *(Quad *)p = Quad();
            _ReadWriteBarrier();
            p[-8] = 0;
            p[-7] = 0;
            _ReadWriteBarrier();
            *(Quad *)(p - 6) = Quad();
            _ReadWriteBarrier();
            p[12] = 0;
            ++first;
            p += 23;
        } while (first < end);
    }
}

// From src/ThirdParty_Fesl/0x0042E9D0_FUN_0042E9D0.cpp
// The platform name Hello reports for the hub's title.
static __forceinline const char *ClientPlatform(::ServiceHubImpl *hub)
{
    const char *platform;
    switch (static_cast<const Fesl::TitleInfoImpl *>(
                static_cast<const Fesl::TitleParametersImpl *>(hub->GetTitleParameters())->GetTitleInfo())
                ->platformOverride)
    {
    case 0:
        platform = "PC";
        break;
    case 1:
        platform = "XBOX360";
        break;
    case 2:
        platform = "PS3";
        break;
    default:
        platform = "PC";
    }
    return platform;
}

// This unit calls the packet constructor 0x00424460 but expands the destructor.
__forceinline Fesl::TxnPacket::~TxnPacket()
{
    FUN_0041F960();
}

// FUNCTION: 0x0042E9D0
void Fesl::SystemService::OnStateChange(int state, TransactorImpl *, int *)
{
    if (state == 3)
    {
        int buffer[64];
        TxnPacket request(reinterpret_cast<unsigned char *>(buffer), 256);
        ::ServiceHubImpl *hub = GetHub();
        unk10 = false;
        unk11 = false;
        TitleInfoImpl *title = static_cast<TitleInfoImpl *>(DAT_00C1DA08->GetTitleInfo());
        const char *clientString = static_cast<ServerInfoImpl *>(DAT_00C1DA08->GetServerInfo())->GetClientString();
        const char *clientType = static_cast<ServerInfoImpl *>(DAT_00C1DA08->GetServerInfo())->GetUnk30();
        const char *locale = DAT_00C1DA20->FUN_00431850()->locale;
        const char *platform = ClientPlatform(hub);
        Hello(&request, clientString, title->GetSKU(), locale, title->GetClientVersion(), "4.3.7.1.1", platform,
              clientType);
        reinterpret_cast<TransactorImpl *>(vf00())->FUN_00424EC0(
            reinterpret_cast<int>(&request), reinterpret_cast<int>(FUN_0042C2B0), reinterpret_cast<int>(this), 10000);
    }
}

static __forceinline void RegisterSystemCommand(TransactorImpl *p, const Fesl::LegacyCommand *cmd,
                                                void(__cdecl *cb)(void *, void *), void *ctx)
{
    p->FUN_00424F80(cmd, cb, ctx);
}

// From src/ThirdParty_Fesl/0x0042EB10_FUN_0042EB10.cpp
// FUNCTION: 0x0042EB10
void Fesl::SystemService::FUN_0042EB10()
{
    TransactorImpl *p = reinterpret_cast<TransactorImpl *>(vf00());
    p->unk33C0->FUN_00423550(this, 0);
    RegisterSystemCommand(p, &g_fsysCmdPing, reinterpret_cast<void(__cdecl *)(void *, void *)>(FUN_00427480), this);
    RegisterSystemCommand(p, &g_fsysCmdGoodbye, reinterpret_cast<void(__cdecl *)(void *, void *)>(FUN_00427490), this);
    RegisterSystemCommand(p, &g_fsysCmdMemCheck, FUN_0042C2C0, this);
}

// From src/ThirdParty_Fesl/0x0042ECE0_FUN_0042ECE0.cpp
// FUNCTION: 0x0042ECE0
void Wrapper::FUN_0042ECE0(const char *s)
{
    FUN_0042E6E0(s, s + strlen(s));
}

// From src/ThirdParty_Fesl/0x0042ED70_FUN_0042ED70.cpp
// FUNCTION: 0x0042ED70
void FeslArray::FUN_0042ED70(unsigned count)
{
    FeslRecord *oldFirst = first;
    if (count > (unsigned)(end - oldFirst))
    {
        FeslRecord *oldLast = last;
        unsigned capacity = count;
        FeslRecord *dest = FUN_0042A2D0(count);
        FUN_00425BC0((FeslRecord **)&count, oldFirst, oldLast, dest, count);
        FUN_0042E7F0(first, last);
        FUN_004215A0(first, end - first);
        int size = last - first;
        first = dest;
        last = dest + size;
        end = dest + capacity;
    }
}
