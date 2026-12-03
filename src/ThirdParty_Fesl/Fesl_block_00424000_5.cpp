// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslUnknown_0041CD10.h"
#include "Fesl/FeslUnknown_00426370.h"
#include "DirtySDK/TagField.h"
#include "DirtySDK/Util.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <new>
struct Allocator
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void *Alloc(unsigned, int);
    virtual void Free(void *, int);
};
struct TagFieldOwner
{
    char pad[4];
    int address;
    short port;
    char padA[6];
    unsigned capacity;
    char pad14[4];
    int type;
    int flags;
    int Find(const char *);
};
struct FeslBuffer
{
    unsigned size;
    unsigned used;
    char *data;
    FeslBuffer()
    {
        used = 0;
        size = 0;
        data = 0;
    }
};
struct Request
{
    char pad[0x54];
    FeslBuffer *buffer;
};
struct Handler
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void Handle(void *);
};
struct Source
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual unsigned GetSize(TagFieldOwner *);
};
struct FeslResultRec
{
    int a, b;
    char *data;
    unsigned size;
    char flag;
    Fesl::FeslUnknown_0041CD10 id;
    __forceinline FeslResultRec() : data(0), size(0), flag(0)
    {
    }
};
struct FeslContext
{
    char pad0[4];
    Handler handler;
    char pad[0x20];
    Source *source;
    bool FUN_00424CE0(TagFieldOwner *, Request *);
};

// From src/ThirdParty_Fesl/0x00424CE0_FUN_00424CE0.cpp
// Accumulates decoded data and forwards a completed message.
// FUNCTION: 0x00424CE0
bool FeslContext::FUN_00424CE0(TagFieldOwner *msg, Request *req)
{
    FeslBuffer *b = req->buffer;
    if (!b)
    {
        if (!reinterpret_cast<Allocator *>(DAT_00C1D9E0))
            printf("no FESL allocator defined\n");
        void *p = reinterpret_cast<Allocator *>(DAT_00C1D9E0)
                      ? reinterpret_cast<Allocator *>(DAT_00C1D9E0)->Alloc(12, 0)
                      : malloc(12);
        b = p ? new (p) FeslBuffer : 0;
        req->buffer = b;
        b->size = source->GetSize(msg);
        if (!reinterpret_cast<Allocator *>(DAT_00C1D9E0))
            printf("no FESL allocator defined\n");
        b->data = (char *)reinterpret_cast<Allocator *>(DAT_00C1D9E0)->Alloc(b->size + 4, 1);
    }
    if (!reinterpret_cast<Allocator *>(DAT_00C1D9E0))
        printf("no FESL allocator defined\n");
    unsigned capacity = msg->capacity;
    char *text = (char *)reinterpret_cast<Allocator *>(DAT_00C1D9E0)->Alloc(capacity, 0);
    capacity = *(volatile unsigned *)&msg->capacity;
    int field = msg->Find("data");
    if (field)
        DirtySDK::TagFieldGetString((unsigned char *)field, (unsigned char *)text, capacity, (unsigned char *)"");
    else
        *text = 0;
    unsigned len = strlen(text);
    DirtySDK::Base64Decode(len, (const char *)text, (char *)b->data + b->used);
    b->used += (len >> 2) * 3;
    if (!reinterpret_cast<Allocator *>(DAT_00C1D9E0))
        printf("no FESL allocator defined\n");
    reinterpret_cast<Allocator *>(DAT_00C1D9E0)->Free(text, 0);
    if (b->used < b->size)
        return false;
    FeslResultRec result;
    result.a = msg->type;
    result.b = msg->flags & 0xdfffffff;
    result.data = b->data;
    result.size = b->size;
    result.id.address = msg->address;
    result.id.port = msg->port;
    handler.Handle(&result);
    return true;
}

// From src/ThirdParty_Fesl/0x00426370_FUN_00426370.cpp
// FUNCTION: 0x00426370
Fesl::FeslUnknown_00426370::FeslUnknown_00426370()
{
    group[0] = 0;
    id = -1;
    key[0] = 0;
}
