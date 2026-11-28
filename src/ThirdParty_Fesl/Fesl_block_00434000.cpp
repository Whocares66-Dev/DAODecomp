// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "Stub.h"
#include <stddef.h>
#include <new>
#include <string.h>
#include <intrin.h>
#include "Fesl/Allocator.h"

typedef void(__thiscall *Callback)(void *);
void __fastcall FUN_00437B70(void *, void *);
void __fastcall FUN_00437B80(void *, void *);

struct Item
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
    virtual int v10();
    virtual void v11();
    virtual int v12();
    void FUN_00437B80();
};
struct List
{
    int unk0;
    Item **first;
    Item **last;
    char pad[0x38 - 12];
    Item *unk38;
    int unk3C;
};
struct FUN_00433B10_Class
{
    virtual void v0();
    virtual void v1(int, int);
    char pad[0x30 - 4];
    List list;
    List *unk70;
    int unk74;
    int unk78;
    void FUN_00433B10(int, int, int, char *);
};
struct Collection
{
    int data[16];
    void FUN_00433210(Callback);
    unsigned FUN_00433250();
};
struct Manager
{
    char pad[0x48];
    Collection list;
};
extern Manager *DAT_00C1DA20;
struct FUN_004340E0_Class
{
    int unk0;
    FUN_00433B10_Class *unk4;
    void FUN_004340E0(int);
};
// Updates the state after checking the pending items.

struct CallbackTarget
{
    virtual void f0();
    virtual void f1(int, void *);
};
struct Context
{
    char pad0[0x30];
    int unk30;
    char pad34[0x3c];
    int *unk70;
};
struct State
{
    char pad0[4];
    CallbackTarget *target;
    char pad8[0x10];
    char unk18[0x80];
    char unk98[0x20];
    char unkB8[0x400];
    unsigned char unk4B8;
};
struct Buffer
{
    int data[298];
};
int FUN_0041E7E0(int, int, int);
void __fastcall FUN_004320C0(Buffer *, void *, char *, char *, char *, unsigned char);
void FUN_00437BA0();
void __fastcall FUN_004380E0(int *, void *, void (*)(), int, int, int);
// Handles an error response or constructs and dispatches a request.

namespace DirtySDK
{
int NetConnConnect(int, int, int);
}
struct NetConnection
{
    void SendError(int, int, int, const char *);
};

struct FeslConnection
{
    int pad0;
    NetConnection *connection;
    int pad8[2];
    unsigned char connected;

    void Run(int);
};

extern char *g_localeCodes[];
extern int DAT_00AE5394, DAT_00AE5494;
void *FUN_0041E210(size_t);
struct Thing
{
    char data[0x340];
    Thing() throw();
};

// Initializes locale, service objects, and buffers.

namespace FESL
{
void Free(void *, unsigned);
}
struct FESLSub
{
    void FUN_00433890();
};
struct FESLObject
{
    void *Dispose(unsigned char flags);
};

extern int DAT_00AE1A8C, DAT_00AE54AC, DAT_00AE54A4, DAT_00AE52EC;
struct Fesl_Buffer
{
    char data[0x34];
    Fesl_Buffer *Reset();
};
struct FeslObject
{
    void *unk0;
    char pad04[0x28];
    void *volatile unk2C;
    void *unk30;
    Fesl_Buffer buf;
    int unk68, unk6C, unk70, unk74, unk78;
    void *unk7C;
    int unk80;
    char unk84;
    char pad85[0x7f];
    char unk104;
    char pad105[0x1f];
    int unk124;
    char unk128, unk129, unk12A, pad12B;
    int unk12C, unk130;
    char unk134;
    char pad135[0x7f];
    char unk1B4;
    FeslObject();
    FeslObject *FUN_00435190(int, int);
    FeslObject *FUN_00435070();
};
// Initializes the object and its buffer and allocates its associated state.

namespace GraphicsStructures
{
class ModelHierarchyReader
{
  public:
    int pad0[9]; // 0x00-0x23, unused by this function
    bool FinishBlueprint(void *modelBlueprint);
    bool FinishOwnBlueprint();
};
} // namespace GraphicsStructures

int FUN_0041E7E0(int, int, int);
unsigned int __fastcall FUN_004346A0(void *, void *, Stub *);
void FUN_00432020();
struct Request
{
    int type;
    int first[32];
    int second[8];
    int rest[256];
    int flag;
};
// This anonymous interface records only the observed slot layout, not a class
// name.
typedef union {
    int *words;
    struct
    {
        virtual void vf0();
        virtual void vf4(int, Request *);
    } *object;
} DispatchTarget;
// Handles an account response and dispatches its result.

namespace Physics
{
class MemoryReadStream
{
  public:
    void vfunction8(const char *);
};
} // namespace Physics
typedef struct
{
    int a, b, c;
    Physics::MemoryReadStream name;
    void FUN_00434E40(int);
} FeslVectorData;
void __fastcall FUN_00433800(void *);
// Initializes the vector storage and reserves space when requested.

namespace Fesl
{
class FeslDate
{
  public:
    ~FeslDate();
    FeslDate *vfunction3(unsigned char flags);
};
} // namespace Fesl
namespace FESL
{
void Free(void *p, int size);
}

class FUN_00436140_Obj
{
  public:
    void FUN_00435730(int);
    void FUN_00436140(int a);
    char pad[0x18];
    int field18;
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

namespace Fesl
{
class FeslUnknown_00435840
{
  public:
    void FUN_00435840(char *text);
    virtual void FUN_00436150(char *text);
};
} // namespace Fesl

namespace Fesl
{
class FeslUnknown_004362D0
{
  public:
    void FUN_004362D0();
    virtual void FUN_00436370();
};
} // namespace Fesl

typedef void (*FeslCallback)();
void FUN_00432090();

struct FeslCallbackList
{
    void FUN_00438090(FeslCallback callback, int arg);
};

struct FeslSubInfo
{
    char pad0[0x0C];
    int unkC;
};

struct FeslOwner
{
    char pad0[0x30];
    FeslCallbackList unk30;
    char pad31[0x70 - 0x31];
    FeslCallbackList *unk70;
    char pad74[8];
    FeslSubInfo *unk7C;
};

struct FeslInitNode
{
    int kind;
    int unk4;
    char unk8;
    unsigned char unk9;
};

class FeslUnknown_00436020
{
  public:
    int unk0;
    FeslOwner *unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    char unk18;
    void FUN_00436020(int arg, unsigned char flag);
    void FUN_00436380(FeslInitNode *node);
};

namespace Fesl
{
class FeslUnknown_00436020
{
  public:
    void FUN_00436020(void *input, bool flag);
    virtual void FUN_00436400(void *input, bool flag);
};
} // namespace Fesl

struct FUN_004244C0_Class
{
    void Init();
};
struct FeslFields
{
    int data[16];
    void *FUN_00424460(unsigned char *, int);
    void Init();
};
struct FeslState
{
    virtual void f0();
    virtual void f4();
    virtual int f8();
};
FeslState *FUN_0041E260();
struct FeslOutput
{
    virtual void f0();
    virtual void f4();
    virtual void f8();
    virtual void fC(FeslFields *);
};
struct FeslService
{
    virtual FeslOutput *f0();
    virtual void f4();
    virtual void f8();
    virtual void fC();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2C();
    virtual void f30();
    virtual void f34(FeslFields *, void *, void **, int);
};
struct FeslManager
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2C();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3C();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4C();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5C();
    virtual FeslService *f60();
};
extern FeslManager *DAT_00C1D9E4;
struct FUN_00436FA0_Class
{
    char pad[0x24];
    char unk24[0x24];
    char unk48[1];
    void FUN_00436FA0();
};

namespace Fesl
{
class FeslUnknown_00437910
{
  public:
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
    virtual void vf60(int a, int b, int c);
    virtual void FUN_00437910(int a, int b, int c);
};
} // namespace Fesl

struct FeslDateTime
{
    int data[3];
    FeslDateTime &operator=(const FeslDateTime &);
};
struct FeslRecord
{
    int a, b, c, d;
    FeslDateTime date;
    int e;
    unsigned char bytes20[0x20];
    unsigned char bytes40[0x20];
    FeslRecord &operator=(const FeslRecord &rhs);
};

struct Entry
{
    char pad[0x70];
    int unk70;
    int unk74;
    char tail[0x10];
};
struct Group
{
    char pad[0x50];
    Entry *unk50;
    Entry *unk54;
    char tail[0xc];
};
struct FeslData
{
    char pad[0x48];
    int unk48;
    char pad4c[0x94];
    Group *unkE0;
    Group *unkE4;
};

namespace Fesl
{
struct FeslDateTime
{
    int data[28];
    FeslDateTime(const FeslDateTime &);
};
} // namespace Fesl
struct FeslPacketCopy
{
    int data[28];
    FeslPacketCopy *copy(const FeslPacketCopy &);
};
struct Node
{
    Node *next;
    Node *prev;
    Fesl::FeslDateTime value;
};

// From src/ThirdParty_Fesl/0x004340E0_FUN_004340E0.cpp
// FUNCTION: 0x004340E0
void FUN_004340E0_Class::FUN_004340E0(int unused)
{
    unk4->unk78 = 1;
    DAT_00C1DA20->list.FUN_00433210((Callback)FUN_00437B70);
    Collection *list = &DAT_00C1DA20->list;
    bool ok = true;
    unsigned i = 0;
    while (ok && i < list->FUN_00433250())
    {
        Item *p = ((Item **)list->data[1])[i];
        int state = p->v10();
        if (state == 5)
        {
            FUN_00433B10_Class *target = unk4;
            int value = p->v12();
            target->FUN_00433B10(value, 3, 5, "");
            return;
        }
        ok = state == 0 || state == 3;
        ++i;
    }
    if (ok)
    {
        unk4->unk78 = 2;
        FUN_00433B10_Class *owner = unk4;
        List *l = owner->unk70 ? owner->unk70 : &owner->list;
        Item **p = l->first;
        Item **end = l->last;
        ++l->unk3C;
        while (p != end)
        {
            if (*p)
                (*p)->FUN_00437B80();
            ++p;
        }
        if (l->unk38)
            l->unk38->FUN_00437B80();
        --l->unk3C;
        unk4->v1(0x11, 0);
    }
}

// From src/ThirdParty_Fesl/0x00434480_FUN_00434480.cpp
// FUNCTION: 0x00434480
void __fastcall FUN_00434480(State *self, void *, Stub *response, int unused)
{
    if (response->IsDwordSet_0x20())
    {
        Context *context = (Context *)self->target;
        unsigned code = response->GetDword_0x20();
        if (code == 0xa0 || code == 0xa3)
            FUN_0041E7E0(0x41434354, 0x45525252, code);
        int *p = context->unk70 ? context->unk70 : &context->unk30;
        ((void(__thiscall *)(int *, void (*)(), int, int, int))FUN_004380E0)(p, FUN_00437BA0, code, 0, 0);
    }
    else
    {
        Buffer buffer;
        ((void(__thiscall *)(Buffer *, char *, char *, char *, unsigned char))FUN_004320C0)(
            &buffer, self->unk18, self->unk98, self->unkB8, self->unk4B8);
        self->target->f1(7, &buffer);
    }
}

// From src/ThirdParty_Fesl/0x00434D90_FUN_00434D90.cpp
// FUNCTION: 0x00434D90
void FeslConnection::Run(int)
{
    *(int *)((char *)connection + 0x74) = 1;
    bool success = DirtySDK::NetConnConnect(0, 0, 0) >= 0;
    connected = success;
    if (!success)
    {
        connected = success;
        connection->SendError(0xffffff37, 2, 5, "");
    }
}

// From src/ThirdParty_Fesl/0x00435070_FUN_00435070.cpp
// FUNCTION: 0x00435070
char *__fastcall FUN_00435070(char *p)
{
    char *src = g_localeCodes[0];
    *(int *)(p + 0x10) = 2;
    *(int *)(p + 0x14) = 0;
    p[0x18] = 0;
    p[0x418] = 0;
    *(volatile char *)(p + 0x458) = 0;
    *(volatile char *)(p + 0x459) = 0;
    p[0x45a] = 0;
    if (!src)
        p[0x45a] = 0;
    else
        strncpy((p + 0x45a), src, 16);
    int *a = (int *)FUN_0041E210(8);
    if (a)
    {
        a[1] = 0;
        a[0] = (int)&DAT_00AE5394;
    }
    else
        a = 0;
    *(int **)(p + 0) = a;
    a = (int *)FUN_0041E210(8);
    if (a)
    {
        a[1] = 0;
        a[0] = (int)&DAT_00AE5494;
    }
    else
        a = 0;
    *(int **)(p + 4) = a;
    a = (int *)FUN_0041E210(8);
    if (a)
    {
        a[1] = 0;
        a[0] = (int)&DAT_00AE5494;
    }
    else
        a = 0;
    *(int **)(p + 8) = a;
    void *mem = ::operator new(0x340);
    *(Thing **)(p + 0xc) = mem ? new (mem) Thing : 0;
    p[0x46c] = 0;
    p[0x86c] = 0;
    *(int *)(p + 0x92c) = 0;
    return p;
}

// From src/ThirdParty_Fesl/0x00435150_FUN_00435150.cpp
// FUNCTION: 0x00435150
void *FESLObject::Dispose(unsigned char flags)
{
    FESLSub *sub = this ? (FESLSub *)((char *)this + 4) : 0;
    sub->FUN_00433890();
    *(int *)this = 0x00AE4B7C;
    if (flags & 1)
        FESL::Free(this, 8);
    return this;
}

// From src/ThirdParty_Fesl/0x00435190_FUN_00435190.cpp
// FUNCTION: 0x00435190
FeslObject *FeslObject::FUN_00435190(int a, int b)
{
    this->FeslObject::FeslObject();
    unk2C = &DAT_00AE1A8C;
    unk0 = &DAT_00AE54AC;
    unk2C = &DAT_00AE54A4;
    _ReadWriteBarrier();
    unk30 = &DAT_00AE52EC;
    buf.Reset();
    int x = *(volatile int *)&a;
    int y = *(volatile int *)&b;
    unk68 = 0;
    unk6C = 0;
    _ReadWriteBarrier();
    unk70 = 0;
    unk74 = 0;
    unk78 = 0;
    unk80 = x;
    unk124 = 0;
    unk128 = 0;
    unk129 = 0;
    unk12A = 0;
    unk12C = y;
    unk130 = 0;
    unk1B4 = 0;
    unk84 = 0;
    void *p = FUN_0041E210(0x930);
    unk7C = p ? ((FeslObject *)p)->FUN_00435070() : 0;
    unk134 = 0;
    unk104 = 0;
    return this;
}

// From src/ThirdParty_Fesl/0x00435610_FUN_00435610.cpp
// FUNCTION: 0x00435610
bool GraphicsStructures::ModelHierarchyReader::FinishOwnBlueprint()
{
    return FinishBlueprint((char *)this + 0x4c0);
}

// From src/ThirdParty_Fesl/0x00435620_FUN_00435620.cpp
// FUNCTION: 0x00435620
void __fastcall FUN_00435620(int *self, void *, Stub *arg, int unused)
{
    int *context = (int *)self[1];
    self[4] = 0;
    char *src = *(char **)(context[31] + 12);
    unsigned int result = arg->GetDword_0x20();
    if (result == 0)
    {
        char flag = *((char *)self + 0x1a);
        char *src2 = src + 0x80;
        Request req;
        req.type = 2;
        if (src)
            strncpy((char *)req.first, src, 0x80);
        else
            *(char *)req.first = 0;
        if (src2)
            strncpy((char *)req.second, src2, 0x20);
        else
            *(char *)req.second = 0;
        DispatchTarget target;
        *(char *)req.rest = 0;
        *(char *)&req.flag = flag;
        target.words = (int *)self[1];
        target.object->vf4(7, &req);
        return;
    }
    if (result == 0x15)
    {
        result = ((unsigned int(__thiscall *)(void *, Stub *))FUN_004346A0)(self, arg);
        if (result == 0x15)
            return;
    }
    context = (int *)self[1];
    if (result == 0xa0 || result == 0xa3)
        FUN_0041E7E0(0x41434354, 0x45525252, result);
    ((void(__thiscall *)(int *, void (*)(), int, int, int))FUN_004380E0)(
        context[28] ? (int *)context[28] : context + 12, FUN_00432020, result, 0, 0);
}

// From src/ThirdParty_Fesl/0x00435990_FUN_00435990.cpp
// FUNCTION: 0x00435990
void __fastcall FUN_00435990(FeslVectorData **self, void *, int count)
{
    FUN_00433800(self);
    if (!*self)
    {
        FeslVectorData *p = (FeslVectorData *)Fesl::Allocator::GetInstance()->vf07_Allocate(16, 0);
        *self = p;
        if (p)
        {
            p->a = 0;
            p->b = 0;
            p->c = 0;
            p->name.vfunction8("EASTL vector");
        }
    }
    if (count > 0)
        (*self)->FUN_00434E40(count);
}

// From src/ThirdParty_Fesl/0x00435C30_FUN_00435C30.cpp
// FUNCTION: 0x00435C30
Fesl::FeslDate *Fesl::FeslDate::vfunction3(unsigned char flags)
{
    this->~FeslDate();
    if ((flags & 1) != 0)
        FESL::Free(this, 0x1b8);
    return this;
}

// From src/ThirdParty_Fesl/0x00436140_FUN_00436140.cpp
// FUNCTION: 0x00436140
void FUN_00436140_Obj::FUN_00436140(int a)
{
    if (field18 == 0)
    {
        return FUN_00435730(a);
    }
}

// From src/ThirdParty_Fesl/0x00436150_FUN_00436150.cpp
// Virtual thunk forwarding to FeslUnknown_00435840::FUN_00435840.
// FUNCTION: 0x00436150
void Fesl::FeslUnknown_00435840::FUN_00436150(char *text)
{
    FUN_00435840(text);
}

// From src/ThirdParty_Fesl/0x00436370_FUN_00436370.cpp
// Virtual thunk forwarding to FeslUnknown_004362D0::FUN_004362D0.
// FUNCTION: 0x00436370
void Fesl::FeslUnknown_004362D0::FUN_00436370()
{
    FUN_004362D0();
}

// From src/ThirdParty_Fesl/0x00436380_FUN_00436380.cpp
// Initialises from an optional kind-5 node, either starting a request or
// deferring via callback list.
// FUNCTION: 0x00436380
void FeslUnknown_00436020::FUN_00436380(FeslInitNode *node)
{
    unk10 = 0;
    unk18 = 0;
    FeslInitNode *p = node ? (node->kind == 5 ? node : 0) : 0;
    FeslOwner *owner = unk4;
    int arg = owner->unk7C->unkC;
    if (p)
    {
        unk14 = p->unk4;
        if (p->unk8)
        {
            FUN_00436020(arg, p->unk9);
            return;
        }
    }
    else
    {
        unk14 = 0;
    }
    (owner->unk70 ? owner->unk70 : &owner->unk30)->FUN_00438090(FUN_00432090, arg);
}

// From src/ThirdParty_Fesl/0x00436400_FUN_00436400.cpp
// Virtual thunk forwarding to FeslUnknown_00436020::FUN_00436020.
// FUNCTION: 0x00436400
void Fesl::FeslUnknown_00436020::FUN_00436400(void *input, bool flag)
{
    FUN_00436020(input, flag);
}

// From src/ThirdParty_Fesl/0x00436A50_FUN_00436A50.cpp
// FUNCTION: 0x00436A50
void FeslBuffer::Write(void *src, size_t count)
{
    if (count != 0)
    {
        if (offset + count > limit)
        {
            error = -1004;
            return;
        }
        memcpy(src, data + offset, count);
        offset += count;
    }
}

// From src/ThirdParty_Fesl/0x00436FA0_FUN_00436FA0.cpp
// Serializes the two fields and submits them when the service is in state 4
// or 5.
// FUNCTION: 0x00436FA0
void FUN_00436FA0_Class::FUN_00436FA0()
{
    if (FUN_0041E260() && (FUN_0041E260()->f8() == 5 || FUN_0041E260()->f8() == 4))
    {
        int buffer[64];
        FeslFields fields;
        fields.FUN_00424460((unsigned char *)buffer, 256);
        void *p = unk24;
        DAT_00C1D9E4->f60()->f34(&fields, unk48, &p, 1);
        DAT_00C1D9E4->f60()->f0()->fC(&fields);
        ((FUN_004244C0_Class *)&fields)->Init();
    }
}

// From src/ThirdParty_Fesl/0x00437910_FUN_00437910.cpp
// Virtual method forwarding to vftable slot 24 (+0x60) on this.
// FUNCTION: 0x00437910
void Fesl::FeslUnknown_00437910::FUN_00437910(int a, int b, int c)
{
    vf60(a, b, c);
}

// From src/ThirdParty_Fesl/0x00437AD0_FUN_00437AD0.cpp
// FUNCTION: 0x00437AD0
FeslRecord &FeslRecord::operator=(const FeslRecord &rhs)
{
    a = rhs.a;
    b = rhs.b;
    volatile int *dstc = &c;
    *dstc = rhs.c;
    int dcopy = rhs.d;
    d = dcopy;
    date = rhs.date;
    e = rhs.e;
    for (int i = 0; i < 0x20; ++i)
        bytes20[i] = rhs.bytes20[i];
    for (int j = 0; j < 0x20; ++j)
        bytes40[j] = rhs.bytes40[j];
    return *this;
}

// From src/ThirdParty_Fesl/0x00437C20_FUN_00437C20.cpp
// Clears entry fields in each group unless the state is 3.
// FUNCTION: 0x00437C20
void __fastcall FUN_00437C20(FeslData *self, void *, int unused)
{
    if (self->unk48 != 3)
    {
        Group *group = self->unkE0;
        Group *end = self->unkE4;
        Group *cursor = group;
        for (; group != end; ++group, ++cursor)
        {
            Entry *entry = cursor->unk50;
            Entry *endEntry = cursor->unk54;
            Entry *cursorEntry = entry;
            for (; entry != endEntry; ++entry, ++cursorEntry)
            {
                cursorEntry->unk70 = -1;
                cursorEntry->unk74 = 0;
            }
        }
    }
}

// From src/ThirdParty_Fesl/0x00437E70_FUN_00437E70.cpp
// Sorts records in a linked range using the supplied comparison.
// FUNCTION: 0x00437E70
void FUN_00437E70(Node *first, Node *last, bool(__cdecl *compare)(Fesl::FeslDateTime, Fesl::FeslDateTime))
{
    if (first != last)
    {
        for (Node *i = first->next; i != last; i = i->next)
        {
            Fesl::FeslDateTime value(i->value);
            Node *previous = i->prev;
            Node *current = i;
            while (current != first)
            {
                if (!compare(value, previous->value))
                    break;
                ((FeslPacketCopy *)&current->value)->copy(*(FeslPacketCopy *)&previous->value);
                current = current->prev;
                previous = previous->prev;
            }
            ((FeslPacketCopy *)&current->value)->copy(*(FeslPacketCopy *)&value);
        }
    }
}
