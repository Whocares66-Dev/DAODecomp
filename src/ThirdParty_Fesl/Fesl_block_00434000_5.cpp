#include <string.h>
#include <intrin.h>
#include <stddef.h>
#include "Fesl/Allocator.h"

struct Stub
{
    unsigned GetDword_0x20();
    bool FUN_0041FDE0(const char *, void *, int);
    __int64 FUN_00424630(const char *, __int64);
};
bool __stdcall FUN_0041FDE0(const char *, void *, int);
int FUN_0041E7E0(int, int, int);
typedef void(__thiscall *Callback)(void *, int);
struct Dispatcher
{
    void FUN_00438090(Callback, int);
};
void FUN_00431FF0(void *, int);
struct FUN_00431A30
{
    virtual void vf0();
    virtual void vf4(int, int);
    char pad04[0x6c];
    Dispatcher *unk70;
    char pad74[8];
    char *unk7C;
    void run(const char *, int, __int64);
    __forceinline Dispatcher *GetDispatcher()
    {
        if (unk70)
            return unk70;
        return (Dispatcher *)((char *)this + 0x30);
    }
};
struct Fn
{
    int unk0;
    FUN_00431A30 *target;
    char pad08[12];
    int unk14;
    char pad18[8];
    char unk20[64];
    bool Run(unsigned);
    void FUN_00434950(Stub *, int);
};
// Processes the response and forwards its login data or error.

#pragma pointers_to_members(full_generality, multiple_inheritance)
struct FeslFields
{
    int data[16];
    void *FUN_00424460(unsigned char *, int);
    void FUN_004244C0();
};
struct OnlineFeatures;
typedef void (OnlineFeatures::*MemberCallback)(void *, int);
struct FUN_00433700_Class
{
    void FUN_00433700(FeslFields *, OnlineFeatures *, MemberCallback, int, int);
};
struct Requester
{
    virtual FUN_00433700_Class *Send() = 0;
};
struct Handler
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void Make(FeslFields *, const char *, const char *, const char *, const char *, int);
};
struct Service
{
    virtual void v0();
    virtual Requester *GetRequester();
    char pad[0x68];
    Handler *handler;
};
struct Context
{
    char pad[0x80];
    Service *service;
};
struct Buffer
{
    int data[0x12a];
    const char *FUN_004320C0(const char *, const char *, const char *, const char *);
};
struct Storage
{
    int data[0x100];
};
struct String
{
    void FUN_004311F0(const char *);
};
struct OnlineFeatures
{
    char pad0[4];
    Context *context;
    char pad8[8];
    String str;
    char pad14[0x4a4];
    int pending;
    void FUN_004341F0(void *, int);
    void FUN_00435360(const char *, const char *, const char *, const char *, int);
};
// Builds and sends a request and stores its pending identifier.

namespace Physics
{
struct MemoryReadStream
{
    void vfunction8(const char *);
};
} // namespace Physics
struct FeslVector
{
    int unk0, unk4, unk8;
    Physics::MemoryReadStream unkC;
    void FUN_00434E40(int);
};
struct FeslState
{
    FeslVector *unk0;
    void FUN_00433890();
    void FUN_00436160(int);
};
// Initializes the vector if needed and reserves the requested capacity.

// Stand-in for the object's +0x48 sub-object; its method accepts one stack
// argument.
class FeslSubObject
{
  public:
    void FUN_00440390(int p);
};

class FeslObject
{
  public:
    int pad0[18];
    FeslSubObject sub;
    void FUN_004362B0(int p);
};

class FeslBuffer
{
  public:
    int unk0;
    unsigned char *data;
    int pad8[256];
    unsigned int limit;
    int unk40c;
    unsigned int offset;
    int error;
    void Write(void *src, size_t count);
};
class FeslBufferOwner
{
  public:
    int unk0;
    FeslBuffer *unk4;
    void FUN_00436C50(unsigned int &count);
    __forceinline unsigned int FetchLength()
    {
        unsigned int n = 0;
        FUN_00436C50(n);
        return n;
    }
    void FUN_00436DE0(char *destination, int maximum);
};
// Reads a length, checks the buffer limit, copies data and terminates the
// destination.

struct FeslUnknown_00437630
{
    char pad00[0x44];
    int unk44;
    int FUN_00437630();
};

// Returns unk44 * 0x60 + 0x80 when nonzero, else 0.

namespace Fesl
{
class FeslDate
{
  public:
    virtual void f();
    unsigned char a, b;
    unsigned short c;
    __forceinline FeslDate(const FeslDate &x) : a(x.a), b(x.b), c(x.c)
    {
    }
};
class FeslDateTime : public FeslDate
{
  public:
    unsigned char d, e, f;
    void *FUN_00437920(const void *src);
    __forceinline FeslDateTime(const FeslDateTime &x) : FeslDate(x), d(x.d), e(x.e), f(x.f)
    {
    }
};
} // namespace Fesl
// Copies a record containing two dates and two 32-byte fields.

struct FeslDateTime
{
    int year, month, day;
    FeslDateTime &operator=(const FeslDateTime &rhs);
};

struct FeslPacketHeader
{
    unsigned a, b, c, d;
};

struct FeslPacketCopy
{
    FeslPacketHeader hdr;
    FeslDateTime date1;
    FeslDateTime date2;
    unsigned value;
    unsigned char first[32];
    unsigned char second[32];
    FeslPacketCopy *copy(const FeslPacketCopy &source);
};

typedef struct
{
    int unk[28];
} FeslValue;
extern int(__cdecl *DAT_00BF1E0C)(const FeslValue *, const FeslValue *);
// Compares two values using the registered comparator.

// Less-than on two 0x60-byte values passed by value: calls the global compare
// function pointer.
struct Key60
{
    int d[24];
};
extern int (*PTR_FUN_00bf1e10)(const Key60 *, const Key60 *);

struct Entry
{
    char pad0[0x70];
    int key;
    char pad74[0x14];
};
struct Container
{
    char pad0[0x40];
    Entry *first;
    Entry *last;
    void *FUN_00437BF0(int key);
};
// Searches the entry range for a matching key and returns its object at +0x10.

// From src/ThirdParty_Fesl/0x00434950_FUN_00434950.cpp
// FUNCTION: 0x00434950
void Fn::FUN_00434950(Stub *response, int unused)
{
    unk14 = 0;
    unsigned error = response->GetDword_0x20();
    if (!error)
    {
        struct Local
        {
            Stub *response;
            int buf[32];
            __int64 id;
        } local;
        local.response = response;
        response->FUN_0041FDE0("lkey", local.buf, 128);
        local.id = local.response->FUN_00424630("userId", 0);
        char *src = unk20;
        char *dst = target->unk7C + 0x86c;
        if (!src)
            *dst = 0;
        else
            strncpy(dst, src, 64);
        target->run((char *)local.buf, (int)src, local.id);
        target->vf4(14, 0);
    }
    else if (!Run(response->GetDword_0x20()))
    {
        FUN_00431A30 *t = target;
        if (error == 0xa0 || error == 0xa3)
            FUN_0041E7E0(0x41434354, 0x45525252, error);
        Dispatcher *p = t->GetDispatcher();
        p->FUN_00438090((Callback)FUN_00431FF0, error);
    }
}

// From src/ThirdParty_Fesl/0x00435360_FUN_00435360.cpp
// FUNCTION: 0x00435360
void OnlineFeatures::FUN_00435360(const char *a, const char *b, const char *c, const char *d, int e)
{
    if (!pending)
    {
        FeslFields fields;
        Storage data;
        Buffer buf;
        fields.FUN_00424460((unsigned char *)&data, 0x400);
        bool hasText = false;
        if (c)
        {
            hasText = *c != 0;
            _ReadWriteBarrier();
        }
        if (c && hasText)
            context->service->handler->Make(&fields, 0, 0, d, c, e);
        else
            context->service->handler->Make(&fields, a, b, d, 0, e);
        context->service->GetRequester()->Send()->FUN_00433700(&fields, this, &OnlineFeatures::FUN_004341F0, 0, 20000);
        pending = fields.data[9];
        str.FUN_004311F0(buf.FUN_004320C0(a, b, c, d));
        fields.FUN_004244C0();
    }
}

// From src/ThirdParty_Fesl/0x00436160_FUN_00436160.cpp
// FUNCTION: 0x00436160
void FeslState::FUN_00436160(int n)
{
    FUN_00433890();
    if (!unk0)
    {
        unk0 = (FeslVector *)Fesl::Allocator::GetInstance()->vf07_Allocate(16, 0);
        FeslVector *p = unk0;
        if (p)
        {
            p->unk0 = 0;
            p->unk4 = 0;
            p->unk8 = 0;
            p->unkC.vfunction8("EASTL vector");
        }
    }
    if (n > 0)
        unk0->FUN_00434E40(n);
}

// From src/ThirdParty_Fesl/0x004362B0_FUN_004362B0.cpp
// FUNCTION: 0x004362B0
void FeslObject::FUN_004362B0(int p)
{
    if (p != 0)
        sub.FUN_00440390(p);
}

// From src/ThirdParty_Fesl/0x00436DE0_FUN_00436DE0.cpp
// FUNCTION: 0x00436DE0
void FeslBufferOwner::FUN_00436DE0(char *destination, int maximum)
{
    unsigned int local_4 = FetchLength();
    FeslBuffer *buffer = unk4;
    if (buffer->offset + local_4 > buffer->limit)
    {
        buffer->error = -1004;
        return;
    }
    unsigned int sVar1 = local_4;
    if (local_4 > 0)
    {
        buffer->Write(destination, local_4);
    }
    if ((int)sVar1 >= maximum)
    {
        sVar1 = maximum;
    }
    destination[sVar1] = 0;
}

// From src/ThirdParty_Fesl/0x00437630_FUN_00437630.cpp
// FUNCTION: 0x00437630
int FeslUnknown_00437630::FUN_00437630()
{
    int size = unk44 * 0x60;
    if (size != 0)
        return size + 0x80;
    return 0;
}

// From src/ThirdParty_Fesl/0x00437650_FUN_00437650.cpp
// FUNCTION: 0x00437650
int __fastcall FUN_00437650(int *self, int, int code)
{
    int result;
    switch (code)
    {
    case 0:
        result = 0;
        break;
    case -102:
        result = -102;
        break;
    case -109:
    case -105:
    case -104:
    case -103:
    case -100:
    case 20:
        result = -702;
        break;
    case 99:
        result = -701;
        break;
    case 19052:
        result = -722;
        break;
    case 19042:
        result = -709;
        break;
    case 19001:
        result = -721;
        break;
    case 19020:
    case 19021:
    case 19023:
        result = -717;
        break;
    default:
        result = code;
        break;
    }
    self[14] = code;
    return result;
}

// From src/ThirdParty_Fesl/0x00437920_FUN_00437920.cpp
// FUNCTION: 0x00437920
void *Fesl::FeslDateTime::FUN_00437920(const void *src)
{
    void *out = this;
    int *a = (int *)out;
    const int *b = (const int *)src;
    a[0] = b[0];
    a[1] = b[1];
    a[2] = b[2];
    a[3] = b[3];
    ((Fesl::FeslDateTime *)(a + 4))->FeslDateTime::FeslDateTime(*(const Fesl::FeslDateTime *)(b + 4));
    ((Fesl::FeslDateTime *)(a + 7))->FeslDateTime::FeslDateTime(*(const Fesl::FeslDateTime *)(b + 7));
    a[10] = b[10];
    memcpy(a + 11, b + 11, 32);
    memcpy(a + 19, b + 19, 32);
    return out;
}

// From src/ThirdParty_Fesl/0x004379D0_FUN_004379D0.cpp
// FUNCTION: 0x004379D0
FeslPacketCopy *FeslPacketCopy::copy(const FeslPacketCopy &src)
{
    FeslPacketCopy *self = this;
    this->hdr = src.hdr;
    this->date1 = src.date1;
    this->date2 = src.date2;
    this->value = src.value;
    for (int i = 0; i != 32; ++i)
        this->first[i] = src.first[i];
    for (int j = 0; j != 32; ++j)
        this->second[j] = src.second[j];
    return self;
}

// From src/ThirdParty_Fesl/0x00437BB0_FUN_00437BB0.cpp
// FUNCTION: 0x00437BB0
char __cdecl FUN_00437BB0(FeslValue a, FeslValue b)
{
    return DAT_00BF1E0C(&a, &b) < 0;
}

// From src/ThirdParty_Fesl/0x00437BD0_FUN_00437BD0.cpp
// FUNCTION: 0x00437BD0
char FUN_00437BD0(Key60 a, Key60 b)
{
    return PTR_FUN_00bf1e10(&a, &b) < 0;
}

// From src/ThirdParty_Fesl/0x00437BF0_FUN_00437BF0.cpp
// FUNCTION: 0x00437BF0
void *Container::FUN_00437BF0(int key)
{
    Entry *p = first;
    Entry *end = last;
    while (p != end)
    {
        void *result = (char *)p + 0x10;
        if (p->key == key)
            return result;
        ++p;
    }
    return 0;
}
