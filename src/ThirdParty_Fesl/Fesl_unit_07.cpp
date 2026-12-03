// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/TagFieldReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/TheaterService.h"
#include "Fesl/GameManagerParametersImpl.h"
#include "Fesl/TitleParametersImpl.h"
#include <stdio.h>
#include <string.h>
extern Fesl::AllocatorImpl *DAT_00C1D9E0;
extern Fesl::TitleParametersImpl *DAT_00C1DA08;
namespace DirtySDK
{
int __cdecl NetConnStatus(int, int, void *, int);
}
// Builds game session fields in a FESL object.
// From src/ThirdParty_Fesl/0x0042D700_FUN_0042D700.cpp
// FUNCTION: 0x0042D700
void Fesl::TheaterService::FUN_0042D700(TxnPacket *out, const GameRequest *p, unsigned port)
{
    out->Clear();
    out->SetMessageType(0x4347414d);
    out->SetUnk28(3);
    out->SetNumber("LID", p->lid);
    out->SetNumber("RESERVE-HOST", p->reserveHost != 0);
    out->SetString("NAME", p->name);
    out->SetNumber("PORT", port);
    switch (static_cast<GameManagerParametersImpl *>(DAT_00C1DA08->GetGameManagerParameters())->GetDedicatedServerType())
    {
    case 2:
        out->SetNumber("SG-PORT", p->sgPort);
        out->SetString("SID", p->sid);
        break;
    case 3:
        out->SetNumber("XLSP-PORT", p->xlspPort);
        out->SetString("XLSP-NAME", p->xlspName);
        break;
    }
    out->SetString("HTTYPE", p->httype == 0 ? "A" : "D");
    switch (p->type)
    {
    case 0:
        out->SetString("TYPE", "G");
        break;
    case 1:
        out->SetString("TYPE", "P");
        break;
    }
    out->SetNumber("QLEN", p->qlen);
    out->SetNumber("DISABLE-AUTO-DEQUEUE", p->disable != 0);
    out->SetNumber("HXFR", p->hxfr != 0);
    unsigned ip = DirtySDK::NetConnStatus('addr', 0, 0, 0);
    int storage[16];
    char *buf = (char *)storage;
    if (ip)
    {
        sprintf(buf, "%hu.%hu.%hu.%hu", ip >> 24, (unsigned char)(ip >> 16), (unsigned char)(ip >> 8),
                (unsigned char)ip);
        out->SetNumber("INT-PORT", p->intPort);
        out->SetString("INT-IP", buf);
    }
    out->SetNumber("MAX-PLAYERS", p->maxPlayers);
    out->SetNumber("B-maxObservers", p->maxObservers);
    out->SetNumber("B-numObservers", 0);
    if (p->password)
        out->SetNumber("PASSWORD", 1);
    if (p->ugid)
    {
        out->SetString("UGID", p->ugid);
        out->SetString("SECRET", p->secret);
    }
    p->attrs->vf58(out, "B-U-", "");
    out->SetString("B-version", p->version);
    unsigned count = p->count;
    __int64 *ids = p->ids;
    if (ids && count)
    {
        char *temp = buf;
        unsigned size = count * 35;
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        char *result = static_cast<char *>(DAT_00C1D9E0->vf07_Allocate(size, 0));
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
        out->SetString("RESERVE-IDS", result);
        out->SetNumber("RESERVE-TIMEOUT", p->timeout);
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(result, 0);
    }
    switch (p->join)
    {
    case 0:
        out->SetString("JOIN", "O");
        break;
    case 1:
        out->SetString("JOIN", "W");
        break;
    case 2:
        out->SetString("JOIN", "C");
        break;
    }
    if (p->rt)
        out->SetString("RT", p->rt);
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
                    Interface *p = get(get(DAT_00C1D9E4, 18), 10);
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
                    ((CleanupNode *)old)->date2.Fesl::FeslDateTime::~FeslDateTime();
                    _WriteBarrier();
                    ((CleanupNode *)old)->date1.Fesl::FeslDateTime::~FeslDateTime();
                    data.allocator.FUN_0041CEC0(old, 0x78);
                }
            }
        }
    }
}
