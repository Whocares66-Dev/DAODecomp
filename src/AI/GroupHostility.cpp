#include <new>
#include "GroupHostility.h"

#include "AIMaster.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CResGFF.h"
#include "Gff4/BlockRef.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "HostilityRow.h"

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

// These template members are called out of line in the executable.
template <> void std::vector<HostilityRow *>::push_back(HostilityRow *const &value);
template <> void std::vector<HostilityRow *>::resize(size_type count);
// FUNCTION: 0x0064B580 ECBase::ECDynArray<HostilityRow *>::operator[]
template __declspec(noinline) HostilityRow *const &ECBase::ECDynArray<HostilityRow *>::operator[](unsigned int index) const;
template <> ECBase::ECDynArray<HostilityRow *>::~ECDynArray();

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

// FUNCTION: 0x0064BB40
int GroupHostility::ForScript_IsObjectHostile(unsigned int a, unsigned int b)
{
    CCCreature *first = g_clientExoApp->GetCreatureById(a);
    CCCreature *second = g_clientExoApp->GetCreatureById(b);
    return IsCreatureHostile(first, second);
}

static __forceinline HostilityRow *CreateDefaultHostilityRow()
{
    HostilityRow *storage = static_cast<HostilityRow *>(::operator new(sizeof(HostilityRow)));
    HostilityRow *row = storage ? ::new (storage, inPlace) HostilityRow : 0;
    row->unk0 = 0;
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
    row->unk0 = group;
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
        if (group < e->unk0)
        {
            idx = mid;
        }
        else if (group > e->unk0)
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
    if (e->unk0 < group)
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
                made->unk0 = source->ReadFieldDWORD(&elem, "GroupID", &ok, 0);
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
    reinterpret_cast<void(__cdecl *)(void *, Gff4::RootedFile *)>(&HostilityRow::DefineSaveStruct)(&local, file);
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

// From src/AI/0x0064B830_GroupHostility_FindHostilityRow.cpp
#include "GroupHostility.h"
#include "HostilityRow.h"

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
        if (group <= GetRow(hostility, mid)->unk0)
        {
            hi = mid;
        }
        else
        {
            lo = mid;
        }
    }
    HostilityRow *row = GetRow(hostility, hi);
    if (row != 0 && row->unk0 == group)
    {
        return row;
    }
    return 0;
}
