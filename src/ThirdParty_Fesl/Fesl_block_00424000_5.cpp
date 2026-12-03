// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AllocatorImpl.h"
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
    int unk4;
    short unk8;
    char padA[6];
    unsigned unk10;
    char pad14[4];
    int unk18;
    int unk1C;
    int Find(const char *);
};
namespace DirtySDK
{
void TagFieldGetString(int, char *, unsigned, const char *);
void Base64Decode(unsigned, const char *, void *);
} // namespace DirtySDK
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
extern int DAT_00AE19D0;
struct FeslResultRec
{
    int a, b;
    char *data;
    unsigned size;
    char flag;
    int *text;
    int id;
    short type;
};
struct FeslContext
{
    char pad0[4];
    Handler handler;
    char pad[0x20];
    Source *source;
    bool FUN_00424CE0(TagFieldOwner *, Request *);
};

// Candidate for 0x00426370 FUN_00426370. Check: python tools/daocheck.py <this
// file> Initializes the Fesl object's embedded polymorphic subobject and state
// fields.
extern void *DAT_00AE1A28;

class FeslObject
{
  public:
    FeslObject();
    unsigned char b0;
    char pad1[0x1f];
    int m20;
    unsigned char m24;
    char pad2[0x1f];
    void *v44;
    int m48;
    unsigned char m4c;
    char pad3[0x1f];
    unsigned char m6c;
    char pad4[0x1f];
    int m8c;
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
        void *p = reinterpret_cast<Allocator *>(DAT_00C1D9E0) ? reinterpret_cast<Allocator *>(DAT_00C1D9E0)->Alloc(12, 0) : malloc(12);
        b = p ? new (p) FeslBuffer : 0;
        req->buffer = b;
        b->size = source->GetSize(msg);
        if (!reinterpret_cast<Allocator *>(DAT_00C1D9E0))
            printf("no FESL allocator defined\n");
        b->data = (char *)reinterpret_cast<Allocator *>(DAT_00C1D9E0)->Alloc(b->size + 4, 1);
    }
    if (!reinterpret_cast<Allocator *>(DAT_00C1D9E0))
        printf("no FESL allocator defined\n");
    unsigned capacity = msg->unk10;
    char *text = (char *)reinterpret_cast<Allocator *>(DAT_00C1D9E0)->Alloc(capacity, 0);
    capacity = *(volatile unsigned *)&msg->unk10;
    int field = msg->Find("data");
    if (field)
        DirtySDK::TagFieldGetString(field, text, capacity, "");
    else
        *text = 0;
    unsigned len = strlen(text);
    DirtySDK::Base64Decode(len, text, b->data + b->used);
    b->used += (len >> 2) * 3;
    if (!reinterpret_cast<Allocator *>(DAT_00C1D9E0))
        printf("no FESL allocator defined\n");
    reinterpret_cast<Allocator *>(DAT_00C1D9E0)->Free(text, 0);
    if (b->used < b->size)
        return false;
    FeslResultRec result;
    result.a = msg->unk18;
    result.b = msg->unk1C & 0xdfffffff;
    result.data = 0;
    result.size = 0;
    result.id = 0;
    result.type = 0;
    result.flag = 0;
    result.text = &DAT_00AE19D0;
    result.data = b->data;
    result.size = b->size;
    result.id = msg->unk4;
    result.type = msg->unk8;
    handler.Handle(&result);
    return true;
}

// From src/ThirdParty_Fesl/0x00426370_FUN_00426370.cpp
// FUNCTION: 0x00426370
FeslObject::FeslObject()
{
    v44 = &DAT_00AE1A28;
    m4c = 0;
    m6c = 0;
    m8c = 0;
    m48 = 0;
    b0 = 0;
    m20 = -1;
    m24 = 0;
}

int DAT_00AE19D0 = 4419312;
