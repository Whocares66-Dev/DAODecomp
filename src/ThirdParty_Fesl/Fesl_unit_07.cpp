#include <stdio.h>
#include <string.h>
class FeslBuf
{
  public:
    char pad[0x18];
    int unk18;
    char pad1[0xc];
    int unk28;
    void Reset();
};
class FeslObject
{
  public:
    char pad[0x18];
    int unk18;
    char pad1[0xc];
    int unk28;
    void FUN_00424580(unsigned, unsigned);
    void FUN_00424690(const char *, const char *);
};
// Unidentified interface: only the observed virtual slots are declared.
namespace layout_Interface1
{
typedef struct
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
    virtual int f17();
} Interface1;
} // namespace layout_Interface1
using layout_Interface1::Interface1;
// Unidentified interface: only the observed virtual slots are declared.
namespace layout_Interface2
{
typedef struct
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
    virtual Interface1 *f13();
} Interface2;
} // namespace layout_Interface2
using layout_Interface2::Interface2;
// Unidentified interface: only the observed virtual slots are declared.
namespace layout_Interface3
{
typedef struct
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
    virtual void f22(FeslObject *, const char *, const char *);
} Interface3;
} // namespace layout_Interface3
using layout_Interface3::Interface3;
// Unidentified interface: only the observed virtual slots are declared.
namespace layout_Allocator
{
typedef struct
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual char *alloc(unsigned, int);
    virtual void free(void *, int);
} Allocator;
} // namespace layout_Allocator
using layout_Allocator::Allocator;
extern char DAT_00ADFF52;
extern Interface2 *DAT_00C1DA08;
extern Allocator *DAT_00C1D9E0;
namespace DirtySDK
{
int __cdecl NetConnStatus(int, int, void *, int);
}
// Anonymous input record; offsets and field meanings follow the original
// accesses.
typedef struct
{
    char pad0[4];
    char version[0x80];
    unsigned lid, qlen;
    char reserveHost;
    char name[0x83];
    int type;
    unsigned intPort;
    char password;
    char pad119[3];
    Interface3 *unk11C;
    __int64 *ids;
    unsigned count, timeout;
    char ugid[0x40];
    char secret[0x80];
    int sgPort;
    char sid[0x20];
    int xlspPort;
    char xlspName[0x40];
    char rt[0x80];
    int join;
    char pad2D8[8];
    char hxfr;
    char pad2E1[3];
    int httype;
    unsigned maxPlayers, maxObservers;
    char disable;
} Params;
// Builds game session fields in a FESL object.
// From src/ThirdParty_Fesl/0x0042D700_FUN_0042D700.cpp
// FUNCTION: 0x0042D700
void __stdcall FUN_0042D700(FeslObject *out, Params *p, unsigned port)
{
    ((FeslBuf *)out)->Reset();
    out->unk18 = 0x4347414d;
    out->unk28 = 3;
    out->FUN_00424580((unsigned)"LID", p->lid);
    out->FUN_00424580((unsigned)"RESERVE-HOST", p->reserveHost != 0);
    out->FUN_00424690("NAME", p->name);
    out->FUN_00424580((unsigned)"PORT", port);
    switch (DAT_00C1DA08->f13()->f17())
    {
    case 2:
        out->FUN_00424580((unsigned)"SG-PORT", p->sgPort);
        out->FUN_00424690("SID", p->sid);
        break;
    case 3:
        out->FUN_00424580((unsigned)"XLSP-PORT", p->xlspPort);
        out->FUN_00424690("XLSP-NAME", p->xlspName);
        break;
    }
    out->FUN_00424690("HTTYPE", p->httype == 0 ? "A" : "D");
    switch (p->type)
    {
    case 0:
        out->FUN_00424690("TYPE", "G");
        break;
    case 1:
        out->FUN_00424690("TYPE", "P");
        break;
    }
    out->FUN_00424580((unsigned)"QLEN", p->qlen);
    out->FUN_00424580((unsigned)"DISABLE-AUTO-DEQUEUE", p->disable != 0);
    out->FUN_00424580((unsigned)"HXFR", p->hxfr != 0);
    unsigned ip = DirtySDK::NetConnStatus('addr', 0, 0, 0);
    int storage[16];
    char *buf = (char *)storage;
    if (ip)
    {
        sprintf(buf, "%hu.%hu.%hu.%hu", ip >> 24, (unsigned char)(ip >> 16), (unsigned char)(ip >> 8),
                (unsigned char)ip);
        out->FUN_00424580((unsigned)"INT-PORT", p->intPort);
        out->FUN_00424690("INT-IP", buf);
    }
    out->FUN_00424580((unsigned)"MAX-PLAYERS", p->maxPlayers);
    out->FUN_00424580((unsigned)"B-maxObservers", p->maxObservers);
    out->FUN_00424580((unsigned)"B-numObservers", 0);
    if (p->password)
        out->FUN_00424580((unsigned)"PASSWORD", 1);
    if (p->ugid)
    {
        out->FUN_00424690("UGID", p->ugid);
        out->FUN_00424690("SECRET", p->secret);
    }
    p->unk11C->f22(out, "B-U-", &DAT_00ADFF52);
    out->FUN_00424690("B-version", p->version);
    unsigned count = p->count;
    __int64 *ids = p->ids;
    if (ids && count)
    {
        char *temp = buf;
        unsigned size = count * 35;
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        char *result = DAT_00C1D9E0->alloc(size, 0);
        result[0] = 0;
        for (unsigned i = 0; i < count; i++)
        {
            sprintf(temp, "%I64d", ids[i]);
            strcat(result, temp);
            strcat(result, "-");
            sprintf(temp, "%d", i + 1);
            strcat(result, temp);
            if (i < count - 1)
                strcat(result, ";");
        }
        out->FUN_00424690("RESERVE-IDS", result);
        out->FUN_00424580((unsigned)"RESERVE-TIMEOUT", p->timeout);
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->free(result, 0);
    }
    switch (p->join)
    {
    case 0:
        out->FUN_00424690("JOIN", "O");
        break;
    case 1:
        out->FUN_00424690("JOIN", "W");
        break;
    case 2:
        out->FUN_00424690("JOIN", "C");
        break;
    }
    if (p->rt)
        out->FUN_00424690("RT", p->rt);
}

#include <string.h>
#include <intrin.h>
#pragma intrinsic(_WriteBarrier)
struct List
{
    List *next;
    List *prev;
    void FUN_0043A8C0();
    void *FUN_0041CE80(unsigned, int);
};
namespace Fesl
{
struct FeslDateTime
{
    int data[3];
    FeslDateTime();
    FeslDateTime(const FeslDateTime &);
    FeslDateTime &operator=(const FeslDateTime &);
};
} // namespace Fesl
namespace Fesl
{
struct FeslDate
{
    virtual ~FeslDate()
    {
    }
    int unk4, unk8;
};
} // namespace Fesl
struct CleanupNode
{
    List links;
    int pad8[4];
    Fesl::FeslDate date1, date2;
    int tail[18];
};
struct FeslU07Entry
{
    int pad[10];
    int name[9];
    int name2[10];
    int value;
    Fesl::FeslDateTime date;
    int tail;
};
struct Group
{
    int pad[19];
    int kind;
    FeslU07Entry *first;
    FeslU07Entry *last;
    int tail[3];
};
struct FeslContext
{
    void FUN_0042E390(int);
};
void *__stdcall FUN_0041CE80(unsigned, int);
void __stdcall FUN_0041CEC0(void *, int);
extern int DAT_00AE5684[], DAT_00AE5664[], DAT_00AE5518[], DAT_00AE8840[];
namespace Physics
{
struct FeslU07MemoryReadStream
{
    int unk0;
    void vfunction8(int *);
    void FUN_0041CEC0(void *, int);
};
} // namespace Physics
struct Interface
{
    int **table;
};
extern Interface *DAT_00C1D9E4;
Interface *__cdecl FUN_0041E260();
__forceinline int kind(Interface *p)
{
    return ((int(__thiscall *)(Interface *))p->table[2])(p);
}
__forceinline Interface *get(Interface *p, int slot)
{
    return ((Interface * (__thiscall *)(Interface *)) p->table[slot])(p);
}
struct Stamp
{
    __int64 time;
    int flag, extra;
};
__forceinline Stamp stamp(Interface *p)
{
    Stamp s;
    s.time = ((__int64(__thiscall *)(Interface *))p->table[2])(p);
    s.flag = 1;
    return s;
}
struct FeslU07Data
{
    int *tag;
    int name[8];
    int name2[8];
    int value;
    Stamp stamp;
    int date[3];
    int *listTag;
    List list;
    Physics::FeslU07MemoryReadStream allocator;
};
struct FeslU07State
{
    int pad[21];
    List list;
    int pad5c[33];
    Group *first;
    Group *last;
};
// Rebuilds the list from the entries in each group.
// From src/ThirdParty_Fesl/0x0043B390_FUN_0043B390.cpp
// FUNCTION: 0x0043B390
void __fastcall FUN_0043B390(FeslU07State *self)
{
    List *list = &self->list;
    list->FUN_0043A8C0();
    list->next = list;
    list->prev = list;
    for (Group *group = self->first; group != self->last; ++group)
    {
        if (group->kind != 1)
        {
            for (FeslU07Entry *entry = group->first; entry != group->last;)
            {
                FeslU07Data data;
                data.tag = DAT_00AE5684;
                data.stamp.time = 0;
                data.stamp.flag = 0;
                ((Fesl::FeslDateTime *)data.date)->FeslDateTime::FeslDateTime();
                data.listTag = DAT_00AE5664;
                memset(&data.list, 0, 8);
                data.allocator.vfunction8(DAT_00AE5518);
                data.list.next = &data.list;
                data.list.prev = &data.list;
                ((char *)data.name)[0] = 0;
                ((char *)data.name2)[0] = 0;
                data.value = 0;
                if (!entry->name)
                    ((char *)data.name)[0] = 0;
                else
                    strncpy((char *)data.name, (char *)entry->name, 32);
                if (!entry->name2)
                    ((char *)data.name2)[0] = 0;
                else
                    strncpy((char *)data.name2, (char *)entry->name2, 32);
                data.value = entry->value;
                if (FUN_0041E260() && (kind(FUN_0041E260()) == 5 || kind(FUN_0041E260()) == 4))
                {
                    Interface *p = get(get(DAT_00C1D9E4, 18), 10);
                    data.stamp = stamp(p);
                }
                if (&entry->date)
                    *(Fesl::FeslDateTime *)data.date = entry->date;
                List *node = (List *)(list + 1)->FUN_0041CE80(0x80, 0);
                if (&node[1])
                    ((Fesl::FeslDateTime *)&node[1])->FeslDateTime::FeslDateTime(*(Fesl::FeslDateTime *)&data);
                node->next = list;
                node->prev = list->prev;
                list->prev->next = node;
                list->prev = node;
                data.tag = DAT_00AE5684;
                ++entry;
                Interface *p = get(DAT_00C1D9E4, 24);
                if ((p ? get(p, 0) : 0) != 0)
                {
                    p = get(DAT_00C1D9E4, 24);
                    ((FeslContext *)(p ? get(p, 0) : 0))->FUN_0042E390((int)&data);
                }
                data.listTag = DAT_00AE5664;
                List *n = data.list.next;
                while (n != &data.list)
                {
                    List *old = n;
                    n = n->next;
                    ((CleanupNode *)old)->date2.Fesl::FeslDate::~FeslDate();
                    _WriteBarrier();
                    ((CleanupNode *)old)->date1.Fesl::FeslDate::~FeslDate();
                    data.allocator.FUN_0041CEC0(old, 0x78);
                }
            }
        }
    }
}
