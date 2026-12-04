// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/Debug.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/HandlerMap.h"
#include "ServiceHubImpl.h"
#include "Fesl/TheaterService.h"
#include "Fesl/TxnPacket.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

// Switches the active handler and invokes its virtual callbacks.

extern char *DAT_00BF194C;
void __fastcall FUN_00427C70(void *, void *, Fesl::TxnPacket *, const char *, unsigned, unsigned, int, int);
// Builds a team message and forwards its attributes.

// Writes the owner count and each owner's ID and type to the message.

int FUN_0041E160(unsigned);
// Writes owner and period fields and forwards the list of values.

#pragma pointers_to_members(full_generality, multiple_inheritance)

struct FeslData
{
    virtual void FUN_00436EF0();
    int unk04;
    short unk08, pad0A;
    char *unk0C;
    int unk10, unk14, unk18, unk1C, unk20, unk24, unk28;
    char unk2C;
    int unk30, unk34, unk38;
    char unk3C;

    FeslData(int *buffer)
    {
        unk0C = (char *)buffer;
        unk04 = 0;
        unk08 = 0;
        unk10 = 256;
        unk14 = 0;
        unk24 = 0;
        unk20 = 0;
        unk1C = 0;
        unk18 = 0;
        *(char *)buffer = 0;
        unk28 = 4;
        unk2C = 0;
        unk34 = 0;
        unk30 = 0;
        unk38 = 1;
        unk3C = 0;
    }
};
void __fastcall Reset(FeslData *);

struct TagFieldOwner;
// The callback's owner and signature come from the matched 0x004236F0.
struct Interface
{
    void FUN_004236F0(TagFieldOwner *, int);
};
typedef void (Interface::*Method)(TagFieldOwner *, int);
struct FeslTagCallback;
void FUN_00431FA0(FeslTagCallback *, TagFieldOwner *, int);

struct MethodStorage
{
    int pad0[2];
    int data[4];
    MethodStorage(Method method)
    {
        memset(data, 0, sizeof(data));
        memcpy(data, &method, sizeof(method));
    }
};
struct FeslTagCallback
{
    void (*fn)(FeslTagCallback *, TagFieldOwner *, int);
    Interface *self;
    int data[4];
    FeslTagCallback(Interface *owner, Method method)
    {
        MethodStorage storage(method);
        fn = FUN_00431FA0;
        self = owner;
        memcpy(data, storage.data, sizeof(data));
    }
};
struct Request
{
    virtual void f0();
    virtual void f1();
    virtual void f2(FeslData *, const FeslTagCallback &, int, int);
};
struct Service
{
    virtual Request *f0();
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
    virtual void f13(FeslData *);
};
struct Manager
{
    virtual void f0();
    virtual Service *f1();
};

// Initializes a temporary message and submits a request with a telemetry
// callback.

// Fills a Fesl TAGD-style message: UID (64-bit decimal) and TYPE ("G" or "P").

// Forwards the request and sets its status and type.

// Sets a tag and three named values on a Fesl object.
struct Transaction
{
    int id;
    char pad04[0x20];
    int unk24;
    char pad28[0x34];
};
struct Logger;
struct LoggerVTable
{
    void *pad[5];
    void(__cdecl *log)(Logger *, int, const char *, ...);
};
struct Logger
{
    LoggerVTable *vtable;
};
typedef struct
{
    char pad0[0x2c];
    Transaction *first;
    Transaction *last;

  public:
    void FUN_00429F00(Transaction *, int);
    void CancelByOwner(int);
} FeslContext;
// Cancels transactions associated with the deleted object.

unsigned int DAT_00AE12A0[257] = {
    2u,          3u,          5u,          7u,          11u,         13u,         17u,         19u,         23u,
    29u,         31u,         37u,         41u,         43u,         47u,         53u,         59u,         61u,
    67u,         71u,         73u,         79u,         83u,         89u,         97u,         103u,        109u,
    113u,        127u,        137u,        139u,        149u,        157u,        167u,        179u,        193u,
    199u,        211u,        227u,        241u,        257u,        277u,        293u,        313u,        337u,
    359u,        383u,        409u,        439u,        467u,        503u,        541u,        577u,        619u,
    661u,        709u,        761u,        823u,        887u,        953u,        1031u,       1109u,       1193u,
    1289u,       1381u,       1493u,       1613u,       1741u,       1879u,       2029u,       2179u,       2357u,
    2549u,       2753u,       2971u,       3209u,       3469u,       3739u,       4027u,       4349u,       4703u,
    5087u,       5503u,       5953u,       6427u,       6949u,       7517u,       8123u,       8783u,       9497u,
    10273u,      11113u,      12011u,      12983u,      14033u,      15173u,      16411u,      17749u,      19183u,
    20753u,      22447u,      24281u,      26267u,      28411u,      30727u,      33223u,      35933u,      38873u,
    42043u,      45481u,      49201u,      53201u,      57557u,      62233u,      67307u,      72817u,      78779u,
    85229u,      92203u,      99733u,      107897u,     116731u,     126271u,     136607u,     147793u,     159871u,
    172933u,     187091u,     202409u,     218971u,     236897u,     256279u,     277261u,     299951u,     324503u,
    351061u,     379787u,     410857u,     444487u,     480881u,     520241u,     562841u,     608903u,     658753u,
    712697u,     771049u,     834181u,     902483u,     976369u,     1056323u,    1142821u,    1236397u,    1337629u,
    1447153u,    1565659u,    1693859u,    1832561u,    1982627u,    2144977u,    2320627u,    2510653u,    2716249u,
    2938679u,    3179303u,    3439651u,    3721303u,    4026031u,    4355707u,    4712381u,    5098259u,    5515729u,
    5967347u,    6456007u,    6984629u,    7556579u,    8175383u,    8844859u,    9569143u,    10352717u,   11200489u,
    12117689u,   13109983u,   14183539u,   15345007u,   16601593u,   17961079u,   19431899u,   21023161u,   22744717u,
    24607243u,   26622317u,   28802401u,   31160981u,   33712729u,   36473443u,   39460231u,   42691603u,   46187573u,
    49969847u,   54061849u,   58488943u,   63278561u,   68460391u,   74066549u,   80131819u,   86693767u,   93793069u,
    101473717u,  109783337u,  118773397u,  128499677u,  139022417u,  150406843u,  162723577u,  176048909u,  190465427u,
    206062531u,  222936881u,  241193053u,  260944219u,  282312799u,  305431229u,  330442829u,  357502601u,  386778277u,
    418451333u,  452718089u,  489790921u,  529899637u,  573292817u,  620239453u,  671030513u,  725980837u,  785430967u,
    849749479u,  919334987u,  994618837u,  1076067617u, 1164186217u, 1259520799u, 1362662261u, 1474249943u, 1594975441u,
    1725587117u, 1866894511u, 2019773507u, 2185171673u, 2364114217u, 2557710269u, 2767159799u, 2993761039u, 3238918481u,
    3504151727u, 3791104843u, 4101556399u, 4294967291u, 4294967291u,
};
unsigned int *LowerBoundU32(unsigned int *, unsigned int *, const unsigned int &);
// Updates a capacity and reports whether a larger size was selected.

extern "C" int __cdecl printf(const char *, ...);
struct FeslPoolNode
{
    FeslPoolNode *left;
    FeslPoolNode *right;
};
class FeslNodePool
{
  public:
    char pad0[0x18];
    FeslPoolNode *unk18;
    char pad1c[4];
    FeslPoolNode *unk20;
    FeslPoolNode *unk24;
    void FUN_0042E5A0(FeslPoolNode *node);
};
// Recursively releases the left branches and iterates through the right
// branches.

// From src/ThirdParty_Fesl/0x0042E400_FUN_0042E400.cpp
// NONMATCHING: 2 bytes differ; uint32-to-float fild temp uses dead parameter slot [esp+0x18] instead of [esp+0x1c]
// FUNCTION: 0x0042E400
void Fesl::HandlerMap::GrowthPolicy::CalculateBucketCount(Result *result, unsigned int count, unsigned int a,
                                                          unsigned int b)
{
    float *self = reinterpret_cast<float *>(this);
    Result *__restrict out = result;
    unsigned int total = b + a;
    if (total > *(unsigned int *)(self + 2))
    {
        if (count == 1)
            count = 0;
        float &needed = reinterpret_cast<float &>(b);
        needed = (float)total / self[0];
        float current = (float)count;
        if (needed > current)
        {
            current *= self[1];
            needed = *(needed < current ? &current : &needed);
            float chosen = needed;
            unsigned int selected = *LowerBoundU32(DAT_00AE12A0, DAT_00AE12A0 + 256, (unsigned int)chosen);
            float size = (float)selected * self[0];
            *(unsigned int *)(self + 2) = (unsigned int)(float)ceil(size);
            out->count = selected;
            out->changed = true;
            return;
        }
        float size = current * self[0];
        *(unsigned int *)(self + 2) = (unsigned int)(float)ceil(size);
    }
    out->count = 0;
    out->changed = false;
}

// From src/ThirdParty_Fesl/0x0042E5A0_FUN_0042E5A0.cpp
// FUNCTION: 0x0042E5A0
void FeslNodePool::FUN_0042E5A0(FeslPoolNode *node)
{
    while (node)
    {
        FUN_0042E5A0(node->left);
        FeslPoolNode *next = node->right;
        if (node >= unk20 && node < unk24)
        {
            node->left = unk18;
            unk18 = node;
        }
        else
        {
            if (!DAT_00C1D9E0)
                printf("no FESL allocator defined\n");
            if (DAT_00C1D9E0)
                DAT_00C1D9E0->vf08_Free(node, 0);
            else
                free(node);
        }
        node = next;
    }
}
