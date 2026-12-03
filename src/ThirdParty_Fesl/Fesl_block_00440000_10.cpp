// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR
#include "ServiceHubImpl.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/AchievementManagerImpl.h"
#include <string.h>
#include <stddef.h>
#include <Fesl/Allocator.h>
#include <EASTL/string.h>

class Fesl::TxnPacket;
class FeslChunkFlag
{
  public:
    Fesl::TxnPacket *owner;
    int index;
    bool flag;
    FeslChunkFlag(Fesl::TxnPacket *);
    bool FUN_00422120(void *);
};

struct FeslAllocName
{
    FeslAllocName *FUN_0041CE70(const void *);
};

struct FeslAllocator
{
    void *FUN_0041CE80(unsigned, int);
    void FUN_0041CEC0(void *, int);
};

extern const char *DAT_00BF1E14;

struct Range
{
    char *first;
    char *last;
    char *end;
    FeslAllocName alloc;
};

struct FeslBuffer
{
    char *begin;
    char *current;
    char *end;
    FeslAllocName alloc;
    void FUN_00433270(const char *, const char *);
};

struct FeslStringNode
{
    FeslStringNode *next;
    FeslStringNode *prev;
    FeslBuffer buffer;
};

struct FeslVector
{
    char pad[20];
    void *FUN_00441250(const Range *);
};

struct FeslLookup
{
    char pad[0x18];
    char name[32];
    int unk38;
    void FUN_0043C1F0(const char *, const char *);
    bool FUN_00439950(const char *, char *, size_t);
};

struct FeslEnum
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
    virtual int count();
    virtual bool next(int *, char *, int);
    char rest[44];
    void FUN_0041D1B0();
};

struct FeslGroupInfo
{
    char name[32];
    char enumStorage[0x4c];
    void FUN_00422100();
    __forceinline FeslEnum &Enum()
    {
        return *(FeslEnum *)enumStorage;
    }
};

struct FeslFields
{
    int data[16];
    void FUN_00424420();
    void FUN_004244C0();
};

struct Fesl44010Class;
struct Service
{
    virtual Fesl44010Class *request();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void submit(FeslFields *, int *, int, int);
};
struct Manager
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
    virtual Fesl::AchievementManagerImpl *errors();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual Service *service();
};

struct FeslContext;
#pragma pointers_to_members(full_generality, multiple_inheritance)
typedef void (FeslContext::*MemberCallback)(void *, int);
struct Fesl44010Class
{
    void FUN_00433700(FeslFields *, FeslContext *, MemberCallback, int, int);
};

struct FeslContext
{
    char pad[0x48];
    int status;
    int error;
    char pad50[0x90];
    FeslVector records;
    char padF4[12];
    FeslStringNode *list;
    int unk104;
    FeslAllocator allocator;
    void FUN_00441450(void *, int);
    __declspec(noalias) void FUN_00440600(int **, int *);
    void FUN_00441B90(Fesl::TxnPacket *, int);
};

__forceinline void initRange(Range &r, const char *s, FeslAllocName &a, bool clearBlock)
{
    FeslAllocName *ap = a.FUN_0041CE70("EASTL basic_string");
    if (clearBlock)
        memset(&r, 0, 12);
    else
    {
        r.first = 0;
        r.last = 0;
        r.end = 0;
    }
    r.alloc.FUN_0041CE70(ap);
    const char *e = s + strlen(s);
    unsigned n = (unsigned)(e - s) + 1;
    if (n > 1)
    {
        r.last = (char *)((FeslAllocator *)&r.alloc)->FUN_0041CE80(n, 0);
        r.end = r.last + n;
    }
    else
    {
        r.last = reinterpret_cast<char *>(&eastl::gEmptyString);
        r.end = (reinterpret_cast<char *>(&eastl::gEmptyString) + 1);
    }
    r.first = r.last;
    char *p = r.first;
    memmove(p, s, e - s);
    r.last = (char *)(e + (p - s));
    *r.last = 0;
}

__forceinline void freeRange(Range &r)
{
    int n = r.end - r.first;
    if (n > 1 && r.first)
        ((FeslAllocator *)&r.alloc)->FUN_0041CEC0(r.first, n);
}

struct FeslObject
{
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    void FUN_004432C0(void *packet, const unsigned char *data);
    void FUN_00443350(const unsigned char **packets, unsigned count);
};
extern int PTR_FUN_00AE5858;
struct LocalPacket
{
    int vtable;
    int unused;
    int zero1, zero2, seven, zero3;
};

namespace Physics
{
class Fesl44010MemoryReadStream
{
  public:
    int vfunction8(int);
};
} // namespace Physics
class FeslState
{
  public:
    FeslState();
    FeslState *FUN_00443450();
    int pad[0x39];
    int unkE4[4];
    int unkF4;
    Physics::Fesl44010MemoryReadStream stream;
};
void FUN_00425500();

// From src/ThirdParty_Fesl/0x00441B90_FUN_00441B90.cpp
// Reads achievement definitions and submits the resulting request.
// FUNCTION: 0x00441B90
void FeslContext::FUN_00441B90(Fesl::TxnPacket *input, int unused)
{
    if (!input->HasError())
    {
        FeslChunkFlag iter((Fesl::TxnPacket *)input);
        struct
        {
            char pad[2];
            FeslAllocName a, b;
        } tmps;
        FeslGroupInfo info;
        info.FUN_00422100();
        char attribute[32];
        char value[32];
        int count;
        while (iter.FUN_00422120(&info))
        {
            Range key;
            initRange(key, info.name, tmps.a, true);
            FeslLookup *lookup = (FeslLookup *)records.FUN_00441250(&key);
            freeRange(key);
            strncpy(lookup->name, info.name, 32);
            count = info.Enum().count();
            while (info.Enum().next(&count, value, 32))
                lookup->FUN_0043C1F0(value, attribute);
            lookup->FUN_00439950(const_cast<char *>(DAT_00BF1E14), attribute, 32);
            Range text;
            initRange(text, attribute, tmps.b, false);
            FeslStringNode *head = list;
            FeslStringNode *node = (FeslStringNode *)allocator.FUN_0041CE80(0x18, 0);
            if (&node->buffer)
            {
                FeslBuffer *buffer = &node->buffer;
                buffer->begin = 0;
                buffer->current = 0;
                buffer->end = 0;
                buffer->alloc.FUN_0041CE70(&text.alloc);
                buffer->FUN_00433270(text.first, text.last);
            }
            node->next = head;
            node->prev = head->prev;
            head->prev->next = node;
            head->prev = node;
            lookup->unk38 = (int)&list->buffer;
            freeRange(text);
        }
        count = 0;
        int *out = 0;
        FUN_00440600(&out, &count);
        FeslFields fields;
        fields.FUN_00424420();
        Service *firstService = reinterpret_cast<Manager *>(DAT_00C1D9E4)->service();
        firstService->submit(&fields, out, count, 0);
        MemberCallback callback = &FeslContext::FUN_00441450;
        Service *service = reinterpret_cast<Manager *>(DAT_00C1D9E4)->service();
        service->request()->FUN_00433700(&fields, this, callback, 0, 10000);
        Fesl::Allocator::GetInstance()->vf08_Free(out, 2);
        fields.FUN_004244C0();
        info.Enum().FUN_0041D1B0();
    }
    else
    {
        status = 5;
        unsigned code = input->GetStatus();
        Fesl::AchievementManagerImpl *errors = reinterpret_cast<Manager *>(DAT_00C1D9E4)->errors();
        error = errors->FUN_00437650(code);
    }
}

// From src/ThirdParty_Fesl/0x00443350_FUN_00443350.cpp
// FUNCTION: 0x00443350
void FeslObject::FUN_00443350(const unsigned char **packets, unsigned count)
{
    if (packets)
    {
        for (unsigned i = 0; i < count; ++i)
        {
            LocalPacket local;
            local.vtable = (int)&PTR_FUN_00AE5858;
            local.zero1 = 0;
            local.zero2 = 0;
            local.seven = 7;
            local.zero3 = 0;
            FUN_004432C0(&local, packets[i]);
        }
    }
}

// From src/ThirdParty_Fesl/0x00443450_FUN_00443450.cpp
// FUNCTION: 0x00443450
FeslState *FeslState::FUN_00443450()
{
    FUN_00425500();
    Physics::Fesl44010MemoryReadStream local;
    int value = local.vfunction8(0x00ae585c);
    memset(unkE4, 0, 16);
    unkF4 = 0;
    stream.vfunction8(value);
    unkE4[1] = (int)&unkE4[0];
    unkE4[0] = (int)&unkE4[0];
    unkE4[2] = 0;
    *(unsigned char *)&unkE4[3] = 0;
    unkF4 = 0;
    return this;
}
