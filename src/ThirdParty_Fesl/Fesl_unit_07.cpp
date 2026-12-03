// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AllocatorImpl.h"
#include "DirtySDK/NetConn.h"
#include "ServiceHubImpl.h"
#include "Fesl/FeslUnknown_00429F00.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/TagFieldReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/TheaterService.h"
#include "Fesl/GameManagerParametersImpl.h"
#include "Fesl/TitleParametersImpl.h"
#include <stdio.h>
#include <string.h>
#include <new>

namespace Fesl
{
static __forceinline FeslUnknown_00429F00 *Transactions()
{
    AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
    return service ? reinterpret_cast<FeslUnknown_00429F00 *>(service->vf00()) : 0;
}

__forceinline FeslUnknown_00436F30::FeslUnknown_00436F30()
{
    key[0] = 0;
    name[0] = 0;
    count = 0;
}

__forceinline FeslUnknown_00436F30::~FeslUnknown_00436F30()
{
    if (Transactions())
        Transactions()->FUN_0042E390(this);
}
} // namespace Fesl

struct List
{
    List *next;
    List *prev;
    void FUN_0043A8C0();
    void *FUN_0041CE80(unsigned, int);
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
__forceinline Fesl::AchievementService::Owner stamp(Interface *p)
{
    return Fesl::AchievementService::Owner(((__int64(__thiscall *)(Interface *))p->table[2])(p));
}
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
                Fesl::FeslUnknown_00436F30 data;
                if (!entry->name)
                    data.key[0] = 0;
                else
                    strncpy(data.key, (char *)entry->name, 32);
                if (!entry->name2)
                    data.name[0] = 0;
                else
                    strncpy(data.name, (char *)entry->name2, 32);
                data.count = entry->value;
                if (FUN_0041E260() && (kind(FUN_0041E260()) == 5 || kind(FUN_0041E260()) == 4))
                {
                    Interface *p = get(get(reinterpret_cast<Interface *>(DAT_00C1D9E4), 18), 10);
                    data.owner = stamp(p);
                }
                if (&entry->date)
                    data.date = entry->date;
                List *node = (List *)(list + 1)->FUN_0041CE80(0x80, 0);
                if (&node[1])
                    new (&node[1]) Fesl::FeslUnknown_00436F30(data);
                node->next = list;
                node->prev = list->prev;
                list->prev->next = node;
                list->prev = node;
                ++entry;
            }
        }
    }
}
