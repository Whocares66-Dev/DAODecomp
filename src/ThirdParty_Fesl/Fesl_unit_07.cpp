// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AllocatorImpl.h"
#include "ServiceHubImpl.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/TagFieldReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/TheaterService.h"
#include "Fesl/GameManagerParametersImpl.h"
#include "Fesl/TitleParametersImpl.h"
#include <stdio.h>
#include <string.h>
namespace DirtySDK
{
int __cdecl NetConnStatus(int, int, void *, int);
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
struct CleanupNode
{
    List links;
    int pad8[4];
    Fesl::FeslDateTime date1, date2;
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
                ((Fesl::FeslDateTime *)data.date)->Fesl::FeslDateTime::FeslDateTime();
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
                    Interface *p = get(get(reinterpret_cast<Interface *>(DAT_00C1D9E4), 18), 10);
                    data.stamp = stamp(p);
                }
                if (&entry->date)
                    *(Fesl::FeslDateTime *)data.date = entry->date;
                List *node = (List *)(list + 1)->FUN_0041CE80(0x80, 0);
                if (&node[1])
                    ((Fesl::FeslUnknown_00436F30 *)&node[1])
                        ->Fesl::FeslUnknown_00436F30::FeslUnknown_00436F30(*(Fesl::FeslUnknown_00436F30 *)&data);
                node->next = list;
                node->prev = list->prev;
                list->prev->next = node;
                list->prev = node;
                data.tag = DAT_00AE5684;
                ++entry;
                Interface *p = get(reinterpret_cast<Interface *>(DAT_00C1D9E4), 24);
                if ((p ? get(p, 0) : 0) != 0)
                {
                    p = get(reinterpret_cast<Interface *>(DAT_00C1D9E4), 24);
                    ((FeslContext *)(p ? get(p, 0) : 0))->FUN_0042E390((int)&data);
                }
                data.listTag = DAT_00AE5664;
                List *n = data.list.next;
                while (n != &data.list)
                {
                    List *old = n;
                    n = n->next;
                    ((CleanupNode *)old)->date2.Fesl::FeslDateTime::~FeslDateTime();
                    _WriteBarrier();
                    ((CleanupNode *)old)->date1.Fesl::FeslDateTime::~FeslDateTime();
                    data.allocator.FUN_0041CEC0(old, 0x78);
                }
            }
        }
    }
}
