// The original translation unit of the object 0x0064B570..0x0064C3F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#include "Gff4/BlockRef.h"
#include "HostilityRow.h"

void operator delete(void *p) throw();

#include "ECBase/ECDynArray.h"
#include "Gff4/Template.h"
#include <new>
#include "GroupHostility.h"
#include "AIMaster.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CResGFF.h"
#include "Gff4/RootedFile.h"

// Storage stays with the caller if construction throws. VC8 otherwise emits
// an unwind handler for the standard placement delete.

namespace
{
enum InPlace
{
    inPlace
};

} // namespace

__forceinline void *operator new(size_t, void *storage, InPlace) throw()
{
    return storage;
}

template __declspec(noinline) void std::vector<HostilityRow *>::resize(size_type count);

#include "CVirtualMachine.h"
#include "EC/WorldTimer.h"
#include "AIEventList.h"
#include "CCArea.h"
#include "CCModule.h"
#include "CAIEvent.h"
#include "PooledList.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "CSCommandHandler.h"
#include "CSSubActionHandler.h"
#include "EffectsManager.h"
#include "ECBase/ECString.h"
#include "CCObject.h"

// Called out of line in the exe (dev/compiler_tips.md, "Template members called out of line").
template __declspec(noinline) std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

class CVirtualMachineScript;

extern CVirtualMachine *g_pVirtualMachine;

class DeletableObject
{
  public:
    virtual void Release(int freeMemory);
};

class AIEvent;

class AIEvent
{
  public:
    virtual void Release(int freeMemory);
    int dueDay;
    int dueMilliseconds;
    int callerId;
    int objectId;
    int type;
    void **data;
};

namespace Clock
{
unsigned __int64 Microseconds();

}

inline Container12::~Container12()
{
    reinterpret_cast<PooledList *>(this)->~PooledList();
}

__forceinline AIEventList::~AIEventList()
{
}

namespace World_Update
{
extern const int s_phaseBudgetsMicroseconds[5];

}

typedef void(__thiscall *VF)(void *);

// From src/AI/0x0064B570_HostilityRow_HostilityRow.cpp
// FUNCTION: 0x0064B570
HostilityRow::HostilityRow()
{
    groupId = -1;
    groups = 0;
}

// FUNCTION: 0x0064B580 ECBase::ECDynArray<HostilityRow *>::operator[]
template __declspec(noinline) HostilityRow *const &ECBase::ECDynArray<HostilityRow *>::operator[](
    unsigned int index) const;

// From src/AI/0x0064B5B0_HostilityRow_FindGroupIndex.cpp
// FUNCTION: 0x0064B5B0
int HostilityRow::FindGroupIndex(unsigned int group)
{
    if (groups == 0 || groups->empty())
    {
        return -1;
    }
    int lo = -1;
    int hi = groups->size() - 1;
    while (hi - lo > 1)
    {
        int mid = (hi + lo) / 2;
        if (group <= (*groups)[mid])
        {
            hi = mid;
        }
        else
        {
            lo = mid;
        }
    }
    if ((*groups)[hi] == group)
    {
        return hi;
    }
    return -1;
}

// From src/AI/0x0064B690_HostilityRow_Save.cpp
// FUNCTION: 0x0064B690
void HostilityRow::Save(void *saveStruct)
{
    Gff4::BlockRef *block = (Gff4::BlockRef *)saveStruct;
    if (block->block)
    {
        Gff4::BlockRef local;
        saveStruct = (void *)groupId;
        block->SetUInt32(0x4043, &saveStruct);
        block->GetStructFieldRef(&local, 0x4044);
        if (local.block)
        {
            unsigned int count = groups ? groups->size() : 0;
            local.ResizeList(count);
            for (unsigned int i = 0; i < count; ++i)
            {
                saveStruct = (void *)(*groups)[i];
                local.SetListElementDword(i, (int *)&saveStruct);
            }
        }
    }
}

namespace
{
struct CreatureIdIterator
{
    const void *container;
    unsigned int *ptr;
    __forceinline CreatureIdIterator(unsigned int *p, const void *v) : ptr(p), container(v)
    {
    }
    __forceinline CreatureIdIterator &operator+=(int n)
    {
        ptr += n;
        return *this;
    }
    __forceinline CreatureIdIterator operator+(int n) const
    {
        CreatureIdIterator t = *this;
        return t += n;
    }
};

} // namespace

static __forceinline unsigned int &CreatureIdAt(ECBase::ECDynArray<unsigned int> *v, unsigned int i)
{
    if (i < v->InlineSize())
    {
        if (!(i < v->InlineSize()))
            _invalid_parameter_noinfo();
        return *(CreatureIdIterator(v->RawFirst(), v) + i).ptr;
    }
    return ECBase::ECDynArray<unsigned int>::s_default;
}

// FUNCTION: 0x0064B750
void AIMaster::RefreshPerceptionForGroupChange(unsigned int groupA, unsigned int groupB)
{
    if (g_clientExoApp->GetControlledCreature() != 0)
    {
        CCArea *area = g_clientExoApp->GetAreaById(g_clientExoApp->GetControlledCreature()->areaId);
        if (area != 0)
        {
            ECBase::ECDynArray<unsigned int> *v = &area->creatures;
            unsigned int i = 0;
            if (v->size() > 0)
            {
                do
                {
                    CCCreature *c = g_clientExoApp->GetCreatureById(CreatureIdAt(v, i));
                    if (c != 0)
                    {
                        if (c->groupId == groupA)
                        {
                            c->QueuePerceivedOfGroup(groupB);
                        }
                        else if (c->groupId == groupB)
                        {
                            c->QueuePerceivedOfGroup(groupA);
                        }
                    }
                    ++i;
                } while (i < v->size());
            }
        }
    }
}

namespace World_Update
{

}

// From src/AI/0x0064B810_HostilityRow_IsHostileTo.cpp
// FUNCTION: 0x0064B810
int HostilityRow::IsHostileTo(unsigned int group)
{
    return FindGroupIndex(group) != -1;
}

// From src/AI/0x0064B830_GroupHostility_FindHostilityRow.cpp

static __forceinline HostilityRow *&GetRow(ECBase::ECDynArray<HostilityRow *> *v, int pos)
{
    return pos < v->InlineSize() ? (*v)[pos] : ECBase::ECDynArray<HostilityRow *>::s_default;
}

// FUNCTION: 0x0064B830
HostilityRow *GroupHostility::FindHostilityRow(volatile unsigned int group)
{
    if (hostility == 0 || hostility->empty())
    {
        return 0;
    }
    int lo = -1;
    int hi = hostility->size() - 1;
    while (hi - lo > 1)
    {
        int mid = (hi + lo) / 2;
        if (group <= GetRow(hostility, mid)->groupId)
        {
            hi = mid;
        }
        else
        {
            lo = mid;
        }
    }
    HostilityRow *row = GetRow(hostility, hi);
    if (row != 0 && row->groupId == group)
    {
        return row;
    }
    return 0;
}

static __forceinline void AddFieldInline(Gff4::Template *parent, unsigned int id, unsigned int value)
{
    parent->AddField(id, Gff4::FieldType(value));
}

// FUNCTION: 0x0064B900
int GroupHostility::IsCreatureHostile(void *firstObject, void *secondObject)
{
    CCCreature *first = static_cast<CCCreature *>(firstObject);
    CCCreature *second = static_cast<CCCreature *>(secondObject);
    if (!first || !second)
    {
        return 0;
    }
    unsigned int firstGroup = first->groupId;
    unsigned int secondGroup = second->groupId;
    unsigned int hi, lo;
    if (firstGroup > secondGroup)
    {
        hi = firstGroup;
        lo = secondGroup;
    }
    else
    {
        hi = secondGroup;
        lo = firstGroup;
    }
    if ((first->reactionOverrideSet == 1 || second->reactionOverrideSet == 1) && hi != lo)
    {
        if (!(first->reactionOverrideValue == 1 || second->reactionOverrideValue == 1))
        {
            return 0;
        }
    }
    else
    {
        HostilityRow *row = FindHostilityRow(hi);
        if (!(row && row->IsHostileTo(lo)))
        {
            return 0;
        }
    }
    return 1;
}

// FUNCTION: 0x0064B9A0
int GroupHostility::ForScript_GetGroupHostility(unsigned int a, unsigned int b)
{
    if (a != b)
    {
        unsigned int group = a;
        if (a <= b)
            group = b;
        HostilityRow *row = FindHostilityRow(group);
        if (row != 0)
        {
            if (!(a < b))
                a = b;
            return row->IsHostileTo(a);
        }
    }
    return 0;
}

// FUNCTION: 0x0064B9E0
int GroupHostility::IsCreatureHostileToGroup(unsigned int group, CCCreature *creature)
{
    if (creature == 0)
    {
        return 0;
    }
    unsigned int groupId = creature->groupId;
    int result = 0;
    if (group == groupId)
    {
        return 0;
    }
    unsigned int hi = group;
    if (group > groupId)
    {
        hi = group;
    }
    else
    {
        hi = groupId;
    }
    HostilityRow *row = FindHostilityRow(hi);
    if (row != 0)
    {
        if (group < groupId)
        {
            groupId = group;
        }
        result = row->IsHostileTo(groupId);
    }
    if (creature->reactionOverrideSet != 0)
    {
        result = creature->reactionOverrideValue;
    }
    return result;
}

// FUNCTION: 0x0064BA50
void GroupHostility::SaveHostility(Gff4::BlockRef *saveStruct)
{
    ECBase::ECDynArray<HostilityRow *> *v;
    Gff4::BlockRef local;
    Gff4::BlockRef elem;
    if (saveStruct->block != 0)
    {
        saveStruct->GetStructListField(&local, 0x4042);
        if (local.block != 0)
        {
            v = hostility;
            if (v == 0)
            {
                local.ResizeList(0);
                return;
            }
            unsigned int n = v->size();
            local.ResizeList(n);
            for (unsigned int index = 0; index < n; ++index)
            {
                HostilityRow *row = (*v)[index];
                local.GetStructListElement(&elem, index);
                row->Save(&elem);
            }
        }
    }
}

// From src/AI/0x0064BB10_HostilityRow_RemoveHostileGroup.cpp
// FUNCTION: 0x0064BB10
int HostilityRow::RemoveHostileGroup(unsigned int group)
{
    if (groups != 0)
    {
        int index = FindGroupIndex(group);
        if (index != -1)
        {
            groups->RemoveAt(index);
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x0064BB40
int GroupHostility::ForScript_IsObjectHostile(unsigned int a, unsigned int b)
{
    CCCreature *first = g_clientExoApp->GetCreatureById(a);
    CCCreature *second = g_clientExoApp->GetCreatureById(b);
    return IsCreatureHostile(first, second);
}

// From src/AI/0x0064BB80_HostilityRow_Clear.cpp
// FUNCTION: 0x0064BB80
void HostilityRow::Clear()
{
    if (groups != 0)
    {
        while (!groups->empty())
        {
            RemoveHostileGroup((*groups)[0]);
        }
        delete groups;
        groups = 0;
    }
}

// From src/AI/0x0064BC00_HostilityRow_AddHostileGroup.cpp
// FUNCTION: 0x0064BC00
int HostilityRow::AddHostileGroup(unsigned long group)
{
    unsigned int index = 0;
    if (!groups)
        groups = new ECBase::ECDynArray<unsigned long>(0);
    if (!groups->size())
    {
        groups->push_back(group);
        return 1;
    }
    {
        unsigned long value = group;
        while (index < (unsigned int)groups->size())
        {
            if (value == (*groups)[index])
                return 0;
            if (value < (*groups)[index])
            {
                groups->InsertAt(group, index);
                return 1;
            }
            ++index;
        }
    }
    groups->push_back(group);
    return 1;
}

// From src/AI/0x0064BD20_HostilityRow_Load.cpp
// FUNCTION: 0x0064BD20
void HostilityRow::Load(void *saveStruct)
{
    Gff4::BlockRef *r = (Gff4::BlockRef *)saveStruct;
    if (*(int *)saveStruct != 0)
    {
        unsigned int tmp = (unsigned int)groupId;
        groupId = (int)r->GetRawDword(0x4043, &tmp);
        int sub[3];
        r->GetStructFieldRef(sub, 0x4044);
        if (sub[0] != 0)
        {
            Gff4::BlockRef *list = (Gff4::BlockRef *)sub;
            unsigned int count = list->GetListCount();
            unsigned int n = 0;
            if (count > 0)
            {
                do
                {
                    unsigned int group = list->GetListElementDword(n);
                    AddHostileGroup(group);
                    n = n + 1;
                } while (n < count);
            }
        }
    }
}

// From src/AI/0x0064BDA0_HostilityRow_DefineSaveStruct.cpp
// FUNCTION: 0x0064BDA0
void HostilityRow::DefineSaveStruct(Gff4::Template *schema, Gff4::RootedFile * /*file*/)
{
    schema->AddField(0x4043, Gff4::FieldType(4));
    schema->AddField(0x4044, Gff4::FieldType(0x80000004));
}

static __forceinline HostilityRow *CreateDefaultHostilityRow()
{
    HostilityRow *storage = static_cast<HostilityRow *>(::operator new(sizeof(HostilityRow)));
    HostilityRow *row = storage ? ::new (storage, inPlace) HostilityRow : 0;
    row->groupId = 0;
    return row;
}

// FUNCTION: 0x0064BDE0
GroupHostility::GroupHostility()
{
    hostility = new ECBase::ECDynArray<HostilityRow *>(0);
    hostility->push_back(CreateDefaultHostilityRow());
}

// FUNCTION: 0x0064BE80
void GroupHostility::ClearHostility()
{
    if (hostility)
    {
        int count = hostility->size();
        for (int i = count - 1; i >= 0; --i)
        {
            HostilityRow *row = (*hostility)[i];
            if (row)
            {
                row->Clear();
                delete row;
            }
            hostility->RemoveAt(i);
        }
        hostility->resize(0);
    }
}

// FUNCTION: 0x0064BF00
HostilityRow *GroupHostility::FindOrCreateHostilityRow(unsigned int group)
{
    HostilityRow *row = 0;
    if (hostility == 0)
    {
        return 0;
    }
    HostilityRow *storage = static_cast<HostilityRow *>(::operator new(sizeof(HostilityRow)));
    row = storage ? ::new (storage, inPlace) HostilityRow : 0;
    HostilityRow *elem = row;
    if (row == 0)
    {
        return 0;
    }
    row->groupId = group;
    if (hostility->empty())
    {
        hostility->push_back(elem);
        return row;
    }
    int lo = -1;
    int idx = hostility->size() - 1;

    while (idx - lo > 1)
    {
        int mid = (idx + lo) / 2;
        HostilityRow *e = (*hostility)[mid];
        if (group < e->groupId)
        {
            idx = mid;
        }
        else if (group > e->groupId)
        {
            lo = mid;
        }
        else
        {
            row->Clear();
            delete row;
            return e;
        }
    }
    const ECBase::ECDynArray<HostilityRow *> &rows = *hostility;
    HostilityRow *e = rows[idx];
    if (e->groupId < group)
    {
        hostility->push_back(elem);
    }
    else
    {
        hostility->InsertAt(elem, idx);
    }
    return row;
}

// FUNCTION: 0x0064C060
int GroupHostility::ForScript_SetGroupHostility(unsigned int a, unsigned int b, int c)
{
    AIMaster *master = reinterpret_cast<AIMaster *>(this);
    if (a == b)
    {
        return 0;
    }
    if (ForScript_GetGroupHostility(a, b) == c)
    {
        return 0;
    }
    HostilityRow *row;
    if (a > b)
    {
        row = FindHostilityRow(a);
        if (row == 0)
        {
            row = FindOrCreateHostilityRow(a);
            if (row == 0)
            {
                goto done;
            }
        }
        if (c == 1)
        {
            row->AddHostileGroup(b);
        }
        else
        {
            row->RemoveHostileGroup(b);
        }
    }
    else
    {
        if (b <= a)
        {
            goto done;
        }
        row = FindHostilityRow(b);
        if (row == 0)
        {
            row = FindOrCreateHostilityRow(b);
            if (row == 0)
            {
                goto done;
            }
        }
        if (c == 1)
        {
            row->AddHostileGroup(a);
        }
        else
        {
            row->RemoveHostileGroup(a);
        }
    }
done:
    master->RefreshPerceptionForGroupChange(a, b);
    return 1;
}

// FUNCTION: 0x0064C100
int GroupHostility::LoadMasterlist(CResGFF *source)
{
    unsigned int elem;
    int i;
    ECBase::ECDynArray<HostilityRow *> *rows = hostility;
    int ok;
    int count;
    unsigned int root;
    HostilityRow *row;
    int masterList[5];
    source->GetRootStruct(&root);
    if (source->GetList(masterList, &root, "GroupMasterlist") != 0)
    {
        ClearHostility();
        count = source->GetListCount(masterList);
        i = 0;
        if (count > 0)
        {
            do
            {
                HostilityRow *storage = static_cast<HostilityRow *>(::operator new(sizeof(HostilityRow)));
                HostilityRow *made = storage ? ::new (storage, inPlace) HostilityRow : 0;
                row = made;
                source->GetListElement(&elem, masterList, i);
                made->groupId = source->ReadFieldDWORD(&elem, "GroupID", &ok, 0);
                rows->push_back(row);
                char hostileGroups[20];
                if (source->GetList(hostileGroups, &elem, "GroupList") != 0)
                {
                    int n2 = source->GetListCount(hostileGroups);
                    int j = 0;
                    if (n2 > 0)
                    {
                        do
                        {
                            source->GetListElement(&elem, hostileGroups, j);
                            unsigned int g = source->ReadFieldDWORD(&elem, "GroupHostile", &ok, 0);
                            made->AddHostileGroup(g);
                            j = j + 1;
                        } while (j < n2);
                    }
                }
                i = i + 1;
            } while (i < count);
        }
    }
    return 1;
}

// FUNCTION: 0x0064C260
void GroupHostility::Save(Gff4::Template *parent, Gff4::RootedFile *file)
{
    Gff4::Template local(0x31474d47);
    HostilityRow::DefineSaveStruct(&local, file);
    AddFieldInline(parent, 0x4042, file->AddTemplate(&local) | 0xc0000000);
}

// FUNCTION: 0x0064C310
void GroupHostility::Load(const Gff4::BlockRef &saveReader)
{
    if (saveReader.block != 0)
    {
        Gff4::BlockRef local;
        const_cast<Gff4::BlockRef &>(saveReader).GetStructListField(&local, 0x4042);
        if (local.block != 0)
        {
            ECBase::ECDynArray<HostilityRow *> *v = hostility;
            if (v != 0)
            {
                ClearHostility();
                unsigned int count = local.GetListCount();
                unsigned int index = 0;
                if (count > 0)
                {
                    do
                    {
                        Gff4::BlockRef elem;
                        local.GetStructListElement(&elem, index);
                        if (elem.block != 0)
                        {
                            HostilityRow *storage = static_cast<HostilityRow *>(::operator new(sizeof(HostilityRow)));
                            HostilityRow *made = storage ? ::new (storage, inPlace) HostilityRow : 0;
                            HostilityRow *row = made;
                            if (row != 0)
                            {
                                row->Load(&elem);
                                v->push_back(row);
                            }
                        }
                        index = index + 1;
                    } while (index < count);
                }
            }
        }
    }
}

// FUNCTION: 0x0064C3C0
GroupHostility::~GroupHostility()
{
    ClearHostility();
    ECBase::ECDynArray<HostilityRow *> *v = hostility;
    if (v != 0)
    {
        delete v;
        hostility = 0;
    }
}
