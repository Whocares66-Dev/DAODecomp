// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <intrin.h>
#include <stdlib.h>
#include "Fesl/Allocator.h"

struct FeslPair
{
    const char *key;
    const char *value;
};
class FeslBuf
{
  public:
    void Reset();
    char pad[0x18];
    unsigned type;
};
class FeslObject : public FeslBuf
{
  public:
    void FUN_00424580(const char *, unsigned);
    void FUN_00424690(const char *, const char *);
    void FUN_0042C620(FeslObject *, const char *, struct LocalData *, unsigned *);
    void FUN_00427C70(FeslObject *, const char *, unsigned, unsigned, FeslPair *, unsigned);
};
struct LocalData
{
    __int64 user;
    __int64 clan;
    char host, invite, playNow, pad;
    unsigned position, finish, start, score;
    char team[64];
    char outcome[32];
};
extern const char *DAT_00BF1958;
extern const char *DAT_00BF12AC;
void __stdcall FUN_00427C70(FeslObject *, const char *, unsigned, unsigned, FeslPair *, unsigned);
// Serializes match details and attributes into a Fesl object.

// Sets a tag and two named values on an object (the LID and GID slots).

struct Param
{
    int unk00;
    char pad04[0x58];
};
struct FeslOwner
{
    char pad0[0x2c];
    Param *first;
    Param *last;
    void FUN_00429F00(Param *, int);
    void FUN_0042E340(int);
    __forceinline Param *Find(int value)
    {
        unsigned count = last - first;
        unsigned i = 0;
        if (count)
        {
            Param *start = *(Param *volatile *)&first;

            do
            {
                Param *p = start + i;
                if (p->unk00 == value)
                    return p;
                ++i;
            } while (i < count);
        }
        return 0;
    }
};
// Finds a request by its identifier and reports a timeout.

struct Pair12
{
    unsigned a;
    int b;
    Pair12 *next;
};
struct FeslResultRec
{
    Pair12 *node;
    Pair12 **bucket;
    bool inserted;
    FeslResultRec()
    {
    }
    FeslResultRec(Pair12 *n, Pair12 **b, bool i)
    {
        node = n;
        inserted = i;
        bucket = b;
    }
};
struct Growth
{
    bool changed;
    unsigned count;
};
struct Policy
{
    void FUN_0042E400(Growth *, unsigned, unsigned, unsigned);
};
struct Table
{
    int unk0;
    Pair12 **buckets;
    unsigned count;
    unsigned size;
    Policy policy;
    Pair12 *FUN_00425990(const Pair12 *);
    void FUN_004259F0(unsigned);
    FeslResultRec FUN_0042E620(const Pair12 *, int);
};

// Inserts a node if its key is absent and returns the node and bucket.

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
// Appends a range of characters to the buffer.

extern "C" int __cdecl printf(const char *, ...);
extern Fesl::Allocator *DAT_00C1D9E0;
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
// Clears a range of Fesl records and releases their allocated buffers.

// Fesl: tags the transaction object a1 with 'tcca' at +0x18, sends it with the
// "TXN" key (value from DAT_00BF15C8), then forwards all 13 stack arguments to
// the wrapper's own method. Stand-in classes: the names of the classes are not
// known from the exe.

extern char *DAT_00BF15C8;

struct FeslTxn
{
    char pad0[0x18];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char *key, char *value);
};

struct FeslNet
{
    void FUN_0042B6D0(FeslTxn *a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11,
                      int a12, int a13);
    void FUN_0042E8D0(FeslTxn *a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11,
                      int a12, int a13);
};

struct FeslData
{
    int data[16];
};
struct FeslFields : FeslData
{
    void *FUN_00424460(unsigned char *, int);
};
void __fastcall FUN_0041F960(FeslData *);
struct A;
struct B;
struct C;
struct D;
struct E;
struct F;
struct G;
struct A
{
    virtual void *f0();
    virtual void f1();
    virtual void f2();
    virtual B *f3();
};
struct B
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
    virtual void f9();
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
    virtual C *f22();
};
struct C
{
    virtual D *f0();
};
struct D
{
    int x, y, type;
};
struct E
{
    virtual void f0();
    virtual F *f1();
    virtual void f2();
    virtual G *f3();
};
struct F
{
    virtual void f0();
    virtual int f1();
    virtual void f2();
    virtual int f3();
};
struct G
{
    virtual void f0();
    virtual int f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual int f7();
};
struct H
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4(FeslFields *, int, int, char *, int, const char *, const char *, int);
};
struct J;
struct I
{
    virtual J *f0();
};
struct J
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4(FeslData *, void (*)(), I *, int);
};
extern E *DAT_00C1DA08;
extern void *DAT_00C1DA20;
char *__fastcall FUN_00431850(void *);
void FUN_0042C2B0();
__forceinline const char *GetPlatform(B *b)
{
    int type = b->f22()->f0()->type;
    const char *platform;
    switch (type)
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
struct K
{
    int pad;
    char flag1, flag2;
    void FUN_0042E9D0(int, int, int);
};
// Handles the connection state and submits a request.

namespace registry_type
{
typedef struct
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void setup(void *, int);
} Type;
} // namespace registry_type
namespace context_type
{
typedef struct
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void reg(void *, void (*)(), void *);
    int pad[0x33bc / 4];
    registry_type::Type *registry;
} Type;
} // namespace context_type
typedef struct
{
    virtual context_type::Type *get();
    int unk04, unk08, unk0c;
} Object;
extern int PTR_DAT_00bf184c, PTR_DAT_00bf1858, PTR_DAT_00bf1870;
void FUN_00427480();
void FUN_00427490();
void FUN_0042c2c0();
// Registers three callbacks with the context returned by the virtual accessor.

namespace DirtySDK
{
struct TelemApiRef;
void TelemApiStop(TelemApiRef *);
} // namespace DirtySDK
struct FeslResult
{
    void FUN_0042E390(void *);
};
struct FeslService
{
    virtual FeslResult *Get();
};
struct FeslManager
{
    virtual void unused();
    virtual FeslService *Get();
};
extern FeslManager *DAT_00C1D9E4;
struct FeslState
{
    int unk0;
    DirtySDK::TelemApiRef *unk4;
    int unk8;
};
// Stops telemetry and updates its state after notifying the service.

struct Wrapper
{
    void FUN_0042E6E0(const char *, const char *);
    void FUN_0042ECE0(const char *);
};
// Scans the string and forwards its bounds.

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
// Reserves space for a range of 92-byte records.

// From src/ThirdParty_Fesl/0x0042C620_FUN_0042C620.cpp
// FUNCTION: 0x0042C620
void FeslObject::FUN_0042C620(FeslObject *obj, const char *session, LocalData *data, unsigned *attributes)
{
    int storage[8];
    int storage2[8];
    char *buf = (char *)storage;
    char *time = (char *)storage2;
    FeslPair pair;
    const char *txn = DAT_00BF1958;
    obj->Reset();
    obj->type = 0x6773756d;
    obj->FUN_00424690("TXN", txn);
    obj->FUN_00424690("sessionId", session);
    sprintf(buf, "%I64d", data->user);
    obj->FUN_00424690("userId", buf);
    obj->FUN_00424690("teamId", data->team);
    sprintf(buf, "%I64d", data->clan);
    obj->FUN_00424690("clanId", buf);
    obj->FUN_00424580("host", data->host != 0);
    obj->FUN_00424580("playNow", data->playNow != 0);
    obj->FUN_00424580("invite", data->invite != 0);
    obj->FUN_00424580("playerPosition", data->position);
    obj->FUN_00424580("disconnectPoint", 0);
    obj->FUN_00424580("score", data->score);
    obj->FUN_00424580("timePlayed", data->finish - data->start);
    obj->FUN_00424690("outcome", data->outcome);
    const char *key = DAT_00BF12AC;
    sprintf(time, "%u", data->finish);
    pair.key = key;
    pair.value = time;
    FUN_00427C70(obj, "attributes", attributes[1], attributes[0], &pair, 1);
}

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
// FUNCTION: 0x0042E9D0
void K::FUN_0042E9D0(int state, int, int)
{
    if (state == 3)
    {
        int buffer[64];
        FeslFields fields;
        fields.FUN_00424460((unsigned char *)buffer, 256);
        B *b = ((A *)((char *)this - 8))->f3();
        flag1 = 0;
        flag2 = 0;
        F *f = DAT_00C1DA08->f1();
        int x = DAT_00C1DA08->f3()->f1();
        int y = DAT_00C1DA08->f3()->f7();
        char *z = FUN_00431850(DAT_00C1DA20) + 0x44a;
        const char *platform = GetPlatform(b);
        ((H *)((char *)this - 12))->f4(&fields, x, f->f3(), z, f->f1(), "4.3.7.1.1", platform, y);
        ((I *)((char *)this - 12))->f0()->f4(&fields, FUN_0042C2B0, (I *)((char *)this - 12), 10000);
        FUN_0041F960(&fields);
    }
}

// From src/ThirdParty_Fesl/0x0042EB10_FUN_0042EB10.cpp
// FUNCTION: 0x0042EB10
void __fastcall FUN_0042EB10(Object *self)
{
    context_type::Type *p = self->get();
    p->registry->setup(&self->unk0c, 0);
    p->reg(&PTR_DAT_00bf184c, FUN_00427480, self);
    p->reg(&PTR_DAT_00bf1858, FUN_00427490, self);
    p->reg(&PTR_DAT_00bf1870, FUN_0042c2c0, self);
}

// From src/ThirdParty_Fesl/0x0042EC30_FUN_0042EC30.cpp
// FUNCTION: 0x0042EC30
void __fastcall FUN_0042EC30(FeslState *state)
{
    DirtySDK::TelemApiStop(state->unk4);
    if (DAT_00C1D9E4->Get() && DAT_00C1D9E4->Get()->Get())
    {
        DAT_00C1D9E4->Get()->Get()->FUN_0042E390((char *)state - 8);
    }
    state->unk8 = 2;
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

const char *DAT_00BF1958;
const char *DAT_00BF12AC = "finishTime";
