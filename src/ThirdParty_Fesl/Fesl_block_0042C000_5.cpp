// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/Debug.h"
#include "DirtySDK/NetConn.h"
#include "DirtySDK/TagField.h"
#include "Fesl/TxnPacket.h"
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <new>
#include <intrin.h>
#include "Fesl/AllocatorImpl.h"
#include "Fesl/AriesConnection.h"
#include "TransactorImpl.h"

extern char *DAT_00BF1988;
// Builds an achievement request in a Fesl object.

// Fills a Fesl SRTH request with LID/GID/PORT and, when the local address is
// known, INT-PORT/INT-IP.
struct Logger
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void output(const char *);
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual bool enabled();
};
extern Fesl::AllocatorImpl *DAT_00C1D9E0;
struct Wrapper
{
    char *begin;
    char *end;
    char *limit;
    char *unkC;
    char *initial;
    void Append(const char *);
};
char **__fastcall FUN_0042E6E0(char **, void *, const char *, const char *);
typedef char **(__thiscall *Append)(Wrapper *, const char *, const char *);
struct Buffers
{
    int lineData[64];
    int tempData[96];
};
// Formats a FESL message for logging.

extern "C" int __cdecl printf(const char *, ...);
int FUN_0042F420(Fesl::TxnPacket *request, const char *direction, Fesl::AriesConnection *transport);

// From src/ThirdParty_Fesl/0x0042F070_FUN_0042F070.cpp
// FUNCTION: 0x0042F070
void FUN_0042F070(Fesl::FeslAriesPacket *packet, const char *prefix)
{
    if (!reinterpret_cast<Logger *>(DAT_00C1D9E8) || !reinterpret_cast<Logger *>(DAT_00C1D9E8)->enabled())
        return;
    struct
    {
        Wrapper w;
        Buffers b;
    } local;
    local.w.initial = ((char *)local.b.lineData);
    local.w.end = ((char *)local.b.lineData);
    local.w.begin = ((char *)local.b.lineData);
    local.w.limit = ((char *)local.b.tempData);
    ((char *)local.b.lineData)[0] = 0;
    if (prefix)
    {
        sprintf(((char *)local.b.tempData), "%s ", prefix);
        ((Append)FUN_0042E6E0)(&local.w, ((char *)local.b.tempData),
                               ((char *)local.b.tempData) + strlen(((char *)local.b.tempData)));
    }
    if (packet->subtype & 0x80000000)
    {
        if (packet->subtype & 0x40000000)
            local.w.Append("req ");
        else
            local.w.Append("res ");
    }
    char a = (char)((int)packet->type >> 24), c = (char)((int)packet->type >> 16), d = (char)((int)packet->type >> 8),
         e = (char)packet->type;
    if (isprint(a) && isprint(c) && isprint(d) && isprint(e))
    {
        sprintf(((char *)local.b.tempData), "%c%c%c%c ", a, c, d, e);
        local.w.Append(((char *)local.b.tempData));
    }
    else
    {
        sprintf(((char *)local.b.tempData), "0x%02x%02x%02x%02x ", a, c, d, e);
        ((Append)FUN_0042E6E0)(&local.w, ((char *)local.b.tempData),
                               ((char *)local.b.tempData) + strlen(((char *)local.b.tempData)));
    }
    if (packet->subtype)
    {
        sprintf(((char *)local.b.tempData), "0x%08x ", packet->subtype);
        ((Append)FUN_0042E6E0)(&local.w, ((char *)local.b.tempData),
                               ((char *)local.b.tempData) + strlen(((char *)local.b.tempData)));
    }
    ((Append)FUN_0042E6E0)(&local.w, "{", "{" + 1);
    unsigned char *p = (unsigned char *)packet->payload;
    unsigned char *value = (unsigned char *)(((char *)local.b.tempData) + 256);
    bool first = true;
    int n = DirtySDK::TagFieldGetDelim(p, value, 128, (unsigned char *)"");
    while (n)
    {
        sprintf(((char *)local.b.tempData), "%s%.127s", first ? "" : ", ", value);
        if ((unsigned)(local.w.end - local.w.begin + strlen(((char *)local.b.tempData))) >=
            (unsigned)(local.w.limit - local.w.begin - 1))
        {
            reinterpret_cast<Logger *>(DAT_00C1D9E8)->output(local.w.begin);
            if (local.w.begin != local.w.end)
            {
                *local.w.begin = 0;
                local.w.end = local.w.begin;
            }
        }
        ((Append)FUN_0042E6E0)(&local.w, ((char *)local.b.tempData),
                               ((char *)local.b.tempData) + strlen(((char *)local.b.tempData)));
        p += n;
        if (*p == '\n')
        {
            ++p;
            first = false;
        }
        else
            first = true;
        n = DirtySDK::TagFieldGetDelim(p, value, 128, (unsigned char *)"");
    }
    ((Append)FUN_0042E6E0)(&local.w, "}\n", "}\n" + 2);
    reinterpret_cast<Logger *>(DAT_00C1D9E8)->output(local.w.begin);
    if (local.w.limit - local.w.begin > 1)
    {
        char *allocated = local.w.begin;
        if (allocated && allocated != local.w.initial)
        {
            if (!DAT_00C1D9E0)
                printf("no FESL allocator defined\n");
            if (DAT_00C1D9E0)
                DAT_00C1D9E0->vf08_Free(allocated, 0);
            else
                free(allocated);
        }
    }
}

// From src/ThirdParty_Fesl/0x0042FB90_FUN_0042FB90.cpp
// FUNCTION: 0x0042FB90
int TransactorImpl::FUN_0042FB90(Fesl::TxnPacket *obj, const char *arg)
{
    if (transactionTransport->vf28(reinterpret_cast<int>(obj)))
    {
        Fesl::FeslAriesPacket data;
        unsigned char allocated = Fesl::FUN_004208C0(&data, obj);
        FUN_0042F070(&data, arg);
        if (allocated)
        {
            if (!DAT_00C1D9E0)
                printf("no FESL allocator defined\n");
            DAT_00C1D9E0->vf08_Free(const_cast<char *>(data.payload), 2);
        }
        return FUN_00429C00(obj);
    }
    if (list.Size())
        return FUN_00424F10(*obj);
    if (FUN_0042F420(obj, arg, transport) < 0)
        return FUN_00424F10(*obj);
    return 0;
}
