#include "CreatureProperties.h"

#include <intrin.h>

#include "CRules.h"
#include "ECBase/ECString.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Field.h"
#include "CreatureProperty.h"

template __declspec(noinline) __declspec(nothrow) void std::vector<unsigned short>::_Tidy();
template <> __forceinline ECBase::ECDynArray<unsigned short>::~ECDynArray()
{
}

// Save schema templates destroy the field array inline and call the vector
// cleanup out of line.
template __declspec(noinline) __declspec(nothrow) void std::vector<Gff4::Field>::_Tidy();
template <> __forceinline ECBase::ECDynArray<Gff4::Field>::~ECDynArray()
{
}

#include "CreaturePropertyDepletable.h"
#include "Gff4/RootedFile.h"
#include "Gff4/FieldIds.h"
#include "ECBase/ECDynArrayOps.h"

#pragma intrinsic(_ReadWriteBarrier)

extern CRules *g_rules;
extern const double DAT_00ADE210;

static __forceinline void AddSaveField(Gff4::Template *saveTemplate, unsigned int id)
{
    saveTemplate->AddField(id, Gff4::FieldType(0xa000ffff));
}

// The out-of-line element accessor (ECDynArray<CreatureProperty*>::At
// 0x00642E20), dereferenced.
static __forceinline CreatureProperty *PropertyAt(ECBase::ECDynArray<CreatureProperty *> &properties,
                                                  unsigned int index)
{
    return *static_cast<CreatureProperty **>(properties.At(index));
}

// FUNCTION: 0x00642E20 ECBase::ECDynArray<CreatureProperty*>::At
template void *ECBase::ECDynArray<CreatureProperty *>::At(unsigned int n);

// FUNCTION: 0x006436B0
float CreatureProperties::GetBase(unsigned int id)
{
    if (id < 1000 && id < InlineSize() && (*this)[id])
    {
        return PropertyAt(*this, id)->GetBase();
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.InlineSize() &&
             PropertyAt(heroicProperties, id - 1000))
    {
        return PropertyAt(heroicProperties, id - 1000)->GetBase();
    }
    else if (id >= 2000 && id - 2000 < s_partyProperties.InlineSize() && s_partyProperties[id - 2000])
    {
        return PropertyAt(s_partyProperties, id - 2000)->GetBase();
    }
    return 0.0f;
}

// FUNCTION: 0x006437A0
float CreatureProperties::GetCurrent(unsigned int id)
{
    if (id < 1000 && id < InlineSize() && (*this)[id])
    {
        return PropertyAt(*this, id)->GetCurrent();
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.InlineSize() &&
             PropertyAt(heroicProperties, id - 1000))
    {
        return PropertyAt(heroicProperties, id - 1000)->GetCurrent();
    }
    else if (id >= 2000 && id - 2000 < s_partyProperties.InlineSize() && s_partyProperties[id - 2000])
    {
        return PropertyAt(s_partyProperties, id - 2000)->GetCurrent();
    }
    return 0.0f;
}

// FUNCTION: 0x00643890
float CreatureProperties::GetModifier(unsigned int id)
{
    if (id < 1000 && id < InlineSize() && (*this)[id])
    {
        return PropertyAt(*this, id)->GetModifier();
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.InlineSize() &&
             PropertyAt(heroicProperties, id - 1000))
    {
        return PropertyAt(heroicProperties, id - 1000)->GetModifier();
    }
    else if (id >= 2000 && id - 2000 < s_partyProperties.InlineSize() && s_partyProperties[id - 2000])
    {
        return PropertyAt(s_partyProperties, id - 2000)->GetModifier();
    }
    return 0.0f;
}

// FUNCTION: 0x0066C870
void CreatureProperties::SetBase(unsigned int id, float value)
{
    if (id < 1000 && id < InlineSize() && (*this)[id])
    {
        PropertyAt(*this, id)->SetBase(value);
        return;
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.InlineSize() &&
             PropertyAt(heroicProperties, id - 1000))
    {
        PropertyAt(heroicProperties, id - 1000)->SetBase(value);
        return;
    }
    else if (id >= 2000 && id - 2000 < s_partyProperties.InlineSize() && s_partyProperties[id - 2000])
    {
        PropertyAt(s_partyProperties, id - 2000)->SetBase(value);
        return;
    }
    dirty = true;
}

// FUNCTION: 0x0066C960
void CreatureProperties::SetCurrent(unsigned int id, float value)
{
    if (id < 1000)
    {
        if (id < InlineSize() && (*this)[id])
        {
            PropertyAt(*this, id)->SetCurrent(value);
            goto done;
        }
    }
    else if (id < 2000)
    {
        unsigned int n = heroicProperties.InlineSize();
        unsigned int idx = id - 1000;
        if (idx < n && PropertyAt(heroicProperties, idx))
        {
            PropertyAt(heroicProperties, idx)->SetCurrent(value);
            goto done;
        }
    }
    if (id >= 2000)
    {
        unsigned int n = s_partyProperties.InlineSize();
        unsigned int idx = id - 2000;
        if (idx < n && s_partyProperties[idx])
        {
            PropertyAt(s_partyProperties, idx)->SetCurrent(value);
        }
    }
done:
    dirty = true;
}

// FUNCTION: 0x0071A620
void CreatureProperties::SetModifier(unsigned int id, float value)
{
    if (id < 1000 && id < InlineSize() && (*this)[id])
    {
        PropertyAt(*this, id)->SetModifier(value);
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.InlineSize() &&
             PropertyAt(heroicProperties, id - 1000))
    {
        PropertyAt(heroicProperties, id - 1000)->SetModifier(value);
    }
    else if (id >= 2000 && id - 2000 < s_partyProperties.InlineSize() && s_partyProperties[id - 2000])
    {
        PropertyAt(s_partyProperties, id - 2000)->SetModifier(value);
    }
    dirty = true;
}

// FUNCTION: 0x0071A710
void CreatureProperties::AddCurrent(unsigned int id, float value)
{
    if (id < 1000 && id < InlineSize() && (*this)[id])
    {
        PropertyAt(*this, id)->AddCurrent(value);
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.InlineSize() &&
             PropertyAt(heroicProperties, id - 1000))
    {
        PropertyAt(heroicProperties, id - 1000)->AddCurrent(value);
    }
    else if (id >= 2000 && id - 2000 < s_partyProperties.InlineSize() && s_partyProperties[id - 2000])
    {
        PropertyAt(s_partyProperties, id - 2000)->AddCurrent(value);
    }
    dirty = true;
}

// FUNCTION: 0x0071A800
void CreatureProperties::AddModifier(unsigned int id, float value)
{
    if (id < 1000 && id < InlineSize() && (*this)[id])
    {
        PropertyAt(*this, id)->AddModifier(value);
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.InlineSize() &&
             PropertyAt(heroicProperties, id - 1000))
    {
        PropertyAt(heroicProperties, id - 1000)->AddModifier(value);
    }
    else if (id >= 2000 && id - 2000 < s_partyProperties.InlineSize() && s_partyProperties[id - 2000])
    {
        PropertyAt(s_partyProperties, id - 2000)->AddModifier(value);
    }
    dirty = true;
}

// FUNCTION: 0x00795BA0
void CreatureProperties::RegenerateAll(int elapsed)
{
    for (unsigned int i = 0; i < s_defaultProperties.InlineSize(); ++i)
    {
        (*this)[i]->Regenerate(elapsed);
    }
}

// ResetToDefaults calls vector::size out of line while still inlining indexed
// access.
#pragma inline_depth(0)
// FUNCTION: 0x00795C10
void CreatureProperties::ResetToDefaults()
{
    unsigned int i = 0;
    unsigned int n = size();
    if (n > 0)
    {
        do
        {
            float v1 = ((*this)[i]->minimum < DAT_00ADE210 ? 0.0f : (*this)[i]->minimum);
            float v = v1 < (*this)[i]->maximum ? ((*this)[i]->minimum < DAT_00ADE210 ? 0.0f : (*this)[i]->minimum)
                                               : (*this)[i]->maximum;
            (*this)[i]->SetBase(v);
            (*this)[i]->SetCurrent(v);
            ++i;
            n = size();
        } while (i < n);
    }
}

#pragma inline_depth()

// FUNCTION: 0x00795DA0
void CreatureProperties::ClearAllModified()
{
    unsigned int length;
    if (RawFirst() == 0)
    {
        length = 0;
    }
    else
    {
        length = RawLast() - RawFirst();
    }
    _ReadWriteBarrier();
    unsigned short n = static_cast<unsigned short>(length);
    if (n > 0)
    {
        unsigned i = 0;
        unsigned count = n;
        do
        {
            if ((*this)[i] != 0)
            {
                CreatureProperty **property = &(*this)[i];
                (*property)->ClearModified();
            }
            ++i;
            --count;
        } while (count != 0);
    }
}

// FUNCTION: 0x00795E20
void CreatureProperties::ResetToDefaultsFromTemplate(void *templateStruct, void *context)
{
    ResetToDefaults();
}

// A save list element: its tag word, then the reference GetGenericListElement
// fills from the second word.
struct CreaturePropertySaveElem
{
    unsigned int tag;
    Gff4::BlockRef ref;
};

// FUNCTION: 0x00795E30
void CreatureProperties::Load(void *saveStructPtr, bool isHero)
{
    Gff4::BlockRef *saveStruct = static_cast<Gff4::BlockRef *>(saveStructPtr);
    unsigned int count;
    struct Locals
    {
        int def;
        CreaturePropertySaveElem e;
        Gff4::BlockRef sub;
        Gff4::BlockRef list;
        Gff4::BlockRef tmp;
    };
    __declspec(align(8)) Locals v;
    saveStruct->GetGenericListField(&v.list, Gff4::FieldId::SavegameStatList);
    v.e.tag = 0;
    v.sub.block = 0;
    v.sub.blockOffset = 0;
    v.sub.offset = 0;
    count = v.list.GetListCount();
    unsigned int i = 0;
    if (i < count)
    {
        do
        {
            unsigned int *p = (unsigned int *)v.list.GetGenericListElement(&v.e.ref.blockOffset, i);
            v.e.tag = p[0];
            v.e.ref.block = (Gff4::Block *)p[1];
            if (v.e.tag != 0)
            {
                v.sub = *(Gff4::BlockRef *)((Gff4::BlockRef *)&v.e)->ResolveStruct((Gff4::Handle *)&v.tmp);
                if (v.sub.block != 0)
                {
                    v.def = 0xffff;
                    unsigned short idx = v.sub.GetUInt16(Gff4::FieldId::SavegameStatPropertyIndex, (short *)&v.def);
                    if (idx < reinterpret_cast<std::vector<unsigned int> *>(this)->size())
                    {
                        CreatureProperty **slot = &(*this)[idx];
                        (*slot)->ReadFromSave(&v.sub);
                    }
                }
            }
            ++i;
        } while (i < count);
    }
    if (saveStruct->HasField(Gff4::FieldId::SavegameHeroicStatList))
    {
        v.list = *saveStruct->GetGenericListField(&v.tmp, Gff4::FieldId::SavegameHeroicStatList);
        count = v.list.GetListCount();
        i = 0;
        if (i < count)
        {
            do
            {
                unsigned int *p = (unsigned int *)v.list.GetGenericListElement(&v.e.ref.blockOffset, i);
                v.e.tag = p[0];
                v.e.ref.block = (Gff4::Block *)p[1];
                if (v.e.tag != 0)
                {
                    v.sub = *(Gff4::BlockRef *)((Gff4::BlockRef *)&v.e)->ResolveStruct((Gff4::Handle *)&v.tmp);
                    if (v.sub.block != 0)
                    {
                        v.def = 0xffff;
                        unsigned short idx = v.sub.GetUInt16(Gff4::FieldId::SavegameStatPropertyIndex, (short *)&v.def);
                        if (idx < heroicProperties.InlineSize())
                        {
                            CreatureProperty **slot = &heroicProperties[idx];
                            (*slot)->ReadFromSave(&v.sub);
                        }
                    }
                }
                ++i;
            } while (i < count);
        }
    }
    if (saveStruct->HasField(Gff4::FieldId::SavegameHeroicPartyStatList) && isHero == true)
    {
        v.list = *saveStruct->GetGenericListField(&v.tmp, Gff4::FieldId::SavegameHeroicPartyStatList);
        count = v.list.GetListCount();
        i = 0;
        if (i < count)
        {
            do
            {
                unsigned int *p = (unsigned int *)v.list.GetGenericListElement(&v.e.ref.blockOffset, i);
                v.e.tag = p[0];
                v.e.ref.block = (Gff4::Block *)p[1];
                if (v.e.tag != 0)
                {
                    v.sub = *(Gff4::BlockRef *)((Gff4::BlockRef *)&v.e)->ResolveStruct((Gff4::Handle *)&v.tmp);
                    if (v.sub.block != 0)
                    {
                        v.def = 0xffff;
                        unsigned short idx = v.sub.GetUInt16(Gff4::FieldId::SavegameStatPropertyIndex, (short *)&v.def);
                        if (idx < s_partyProperties.InlineSize())
                        {
                            CreatureProperty **slot = &s_partyProperties[idx];
                            (*slot)->ReadFromSave(&v.sub);
                        }
                    }
                }
                ++i;
            } while (i < count);
        }
    }
}

// FUNCTION: 0x00796170
void CreatureProperties::CloneDefaultProperties()
{
    ReserveIfAboveSize(s_defaultProperties.size());
    for (unsigned int i = 0; i < s_defaultProperties.size(); ++i)
    {
        push_back(static_cast<CreatureProperty *>((*s_defaultProperties.GetOrDefault(i))->Clone(this)));
    }
}

// The default property by row, inline with the count's null-start-first form
// (Count) in both tests; the class's operator[] (InlineSize) allocates the
// registers of LoadDefinitions' second loop differently.
static __forceinline CreatureProperty **DefaultPropertyAt(unsigned int row)
{
    ECBase::ECDynArray<CreatureProperty *> &properties = CreatureProperties::s_defaultProperties;
    if (row < properties.Count())
    {
        if (!(row < properties.Count()))
            _invalid_parameter_noinfo();
        return properties.RawFirst() + row;
    }
    return &ECBase::ECDynArray<CreatureProperty *>::s_default;
}

// FUNCTION: 0x007964F0
void __cdecl CreatureProperties::LoadDefinitions()
{
    int value;
    int row;
    C2DASource *table = g_rules->gdaStore->FindTable(0x62);
    int count = table->vf14();
    s_defaultPropertyCount = count;
    s_defaultProperties.ReserveIfAboveSize(count);
    for (row = 0; row < count; ++row)
    {
        std::wstring name;
        table->GetStringByRowIndex(row, 0x1f872a59, &name);
        ECBase::ECString type;
        table->GetStringByRowIndex(row, 0x12a02374, &type);
        table->GetIntByRowIndex(row, 0x106ccdd5, &value);
        CreatureProperty *p = CreatureProperty::Create(&type, &name, &s_defaultProperties, 0, value);
        if (p)
        {
            p->SetLimitsFromRow(table, row);
        }
    }
    for (row = 0; row < count; ++row)
    {
        int a = 0;
        int b = 0;
        table->GetIntByRowIndex(row, 0x7a3df160, &a);
        table->GetIntByRowIndex(row, 0xe24b074d, &b);
        if (b != 0 || a != 0)
        {
            _ReadWriteBarrier();
            CreatureProperty *p = *DefaultPropertyAt(row);
            if (p != 0)
            {
                p->SetRegenerationParameter(0, a);
                p->SetRegenerationParameter(1, b);
            }
        }
    }
}

// FUNCTION: 0x007966D0
void CreatureProperties::LoadHeroicDefinitions(bool isHero)
{
    C2DASource *table = g_rules->gdaStore->FindTable(0x10d);
    if (table != 0)
    {
        int n = table->vf14();
        heroicProperties.ReserveIfAboveSize(n);
        for (int i = 0; i < n; ++i)
        {
            std::wstring name;
            table->GetStringByRowIndex(i, 0x1f872a59, &name);
            ECBase::ECString label;
            table->GetStringByRowIndex(i, 0x12a02374, &label);
            int value;
            table->GetIntByRowIndex(i, 0x106ccdd5, &value);
            CreatureProperty *p = CreatureProperty::Create(&label, &name, &heroicProperties, this, value);
            if (p != 0)
            {
                p->SetLimitsFromRow(table, i);
            }
        }
    }
    if (isHero == true)
    {
        table = g_rules->gdaStore->FindTable(0x10e);
        if (table != 0)
        {
            int n = table->vf14();
            s_partyProperties.ReserveIfAboveSize(n);
            for (int i = 0; i < n; ++i)
            {
                std::wstring name;
                table->GetStringByRowIndex(i, 0x1f872a59, &name);
                ECBase::ECString label;
                table->GetStringByRowIndex(i, 0x12a02374, &label);
                int value;
                table->GetIntByRowIndex(i, 0x106ccdd5, &value);
                CreatureProperty *p = CreatureProperty::Create(&label, &name, &s_partyProperties, 0, value);
                if (p != 0)
                {
                    p->SetLimitsFromRow(table, i);
                }
            }
        }
    }
}

// FUNCTION: 0x00796A50
CreatureProperties::~CreatureProperties()
{
    DeleteAllVirtual(false);
    s_instanceCount = s_instanceCount - 1;
    if (s_instanceCount == 0)
    {
        s_defaultProperties.DeleteAllVirtual(false);
        s_partyProperties.DeleteAllVirtual(false);
    }
}

// FUNCTION: 0x00796AD0
CreatureProperties::CreatureProperties()
{
    dirty = true;
    if (s_instanceCount == 0)
    {
        LoadDefinitions();
    }
    s_instanceCount = s_instanceCount + 1;
    CloneDefaultProperties();
}

// FUNCTION: 0x00796B50
void CreatureProperties::RegisterSaveStructs(void *templ, void *registry)
{
    Gff4::Template *saveTemplate = static_cast<Gff4::Template *>(templ);
    Gff4::RootedFile *file = static_cast<Gff4::RootedFile *>(registry);
    Gff4::Template simple(0x4c504d53);
    CreaturePropertySimple::DefineSaveStruct(&simple, file);
    CreaturePropertySimple::s_saveTemplate = file->AddTemplate(&simple);
    Gff4::Template attr(0x52545441);
    CreaturePropertyAttribute::DefineSaveStruct(&attr, file);
    CreaturePropertyAttribute::s_saveTemplate = file->AddTemplate(&attr);
    Gff4::Template depl(0x544c5044);
    CreaturePropertyDepletable::DefineSaveStruct(&depl, file);
    CreaturePropertyDepletable::s_saveTemplate = file->AddTemplate(&depl);
    AddSaveField(saveTemplate, Gff4::FieldId::SavegameStatList);
    AddSaveField(saveTemplate, Gff4::FieldId::SavegameHeroicStatList);
    AddSaveField(saveTemplate, Gff4::FieldId::SavegameHeroicPartyStatList);
}

struct SaveListElementSlot
{
    Gff4::RefOut current;
    Gff4::Block *resultBlock;
    unsigned int resultOffset;
};

static __forceinline void ReadSaveListElement(SaveListElementSlot &slot, Gff4::BlockRef &list, unsigned int index)
{
    const Gff4::RefOut &result = *static_cast<Gff4::RefOut *>(list.GetGenericListElement(&slot.resultBlock, index));
    slot.current.block = result.block;
    slot.current.offset = result.offset;
}

static __forceinline Gff4::BlockRef &AsBlockRef(Gff4::RefOut &ref)
{
    return *reinterpret_cast<Gff4::BlockRef *>(&ref);
}

static __forceinline void ResolveSaveStruct(Gff4::BlockRef &target, Gff4::RefOut &element, Gff4::Handle &resolved)
{
    const Gff4::Handle &handle = *AsBlockRef(element).ResolveStruct(&resolved);
    target.block = handle.block;
    target.blockOffset = handle.blockOffset;
    target.offset = handle.typeWord.value;
}

struct CreaturePropertySaveList
{
    Gff4::BlockRef target;
    Gff4::Handle resolved;
    __declspec(align(8)) ECBase::ECDynArray<unsigned short> pending;

    __forceinline CreaturePropertySaveList(Gff4::BlockRef *list, unsigned int &oldCount)
        : target(0, 0, 0), pending((oldCount = list->GetListCount(), 0))
    {
    }
};

// FUNCTION: 0x00796CD0
void CreatureProperties::WriteToSaveList(Gff4::BlockRef *list, ECBase::ECDynArray<CreatureProperty *> *properties)
{
    const unsigned int propertyIdField = Gff4::FieldId::SavegameStatPropertyIndex;
    // The save field is 16 bits. The writer widens IDs in its stack locals.
    unsigned int listCount;
    __declspec(align(8)) SaveListElementSlot cursor;

    if (!list->block)
        return;

    CreaturePropertySaveList state(list, listCount);
    const unsigned int propertyCount = properties->size();
    for (unsigned short id = 0;; ++id)
    {
        // The append pass runs at the loop's exit, while id is still in scope:
        // id keeps its slot there, so first, count and savedId take the others.
        if (!(id < static_cast<unsigned short>(propertyCount)))
        {
            if (!state.pending.IsEmpty())
            {
                const unsigned int first = list->GetListCount();
                const unsigned int count = state.pending.size();
                list->ResizeList(first + count);
                for (unsigned int i = 0; i < count; ++i)
                {
                    const unsigned int pendingId = state.pending[i];
                    unsigned int savedId = pendingId;
                    ReadSaveListElement(cursor, *list, first + i);
                    AsBlockRef(cursor.current)
                        .NewStructBlock((*properties)[static_cast<unsigned short>(pendingId)]->GetSaveStructType());
                    ResolveSaveStruct(state.target, cursor.current, state.resolved);
                    state.target.SetUInt16(propertyIdField, reinterpret_cast<unsigned short *>(&savedId));
                    (*properties)[static_cast<unsigned short>(pendingId)]->WriteToSave(&state.target);
                }
            }
            break;
        }
        if (!(*properties)[id])
            continue;
        bool saved = false;
        for (unsigned int index = 0; index < listCount; ++index)
        {
            ReadSaveListElement(cursor, *list, index);
            if (cursor.current.block)
            {
                ResolveSaveStruct(state.target, cursor.current, state.resolved);
                if (state.target.block)
                {
                    unsigned int defaultValue = 0xffff;
                    if (state.target.GetUInt16(propertyIdField, reinterpret_cast<short *>(&defaultValue)) == id)
                    {
                        (*properties)[id]->WriteToSave(&state.target);
                        saved = true;
                        break;
                    }
                }
            }
        }
        if (!saved && (*properties)[id]->IsModified())
            state.pending.push_back(id);
    }
}

// FUNCTION: 0x00796FF0
void CreatureProperties::DeleteHeroicStatList()
{
    heroicProperties.DeleteAllVirtual(false);
}

// FUNCTION: 0x00797000
void CreatureProperties::WriteToSave(void *saveStruct, bool isHero)
{
    Gff4::BlockRef *blk = static_cast<Gff4::BlockRef *>(saveStruct);
    Gff4::BlockRef local;
    blk->GetGenericListField(&local, Gff4::FieldId::SavegameStatList);
    WriteToSaveList(&local, this);
    if (blk->HasField(Gff4::FieldId::SavegameHeroicStatList))
    {
        Gff4::BlockRef tmp;
        Gff4::BlockRef *src = blk->GetGenericListField(&tmp, Gff4::FieldId::SavegameHeroicStatList);
        local = *src;
        WriteToSaveList(&local, &heroicProperties);
    }
    if (blk->HasField(Gff4::FieldId::SavegameHeroicPartyStatList) && isHero)
    {
        Gff4::BlockRef tmp;
        Gff4::BlockRef *src = blk->GetGenericListField(&tmp, Gff4::FieldId::SavegameHeroicPartyStatList);
        local = *src;
        WriteToSaveList(&local, &s_partyProperties);
    }
}

int CreatureProperties::s_instanceCount;
unsigned int CreatureProperties::s_defaultPropertyCount;

ECBase::ECDynArray<CreatureProperty *> CreatureProperties::s_defaultProperties(0);
ECBase::ECDynArray<CreatureProperty *> CreatureProperties::s_partyProperties(0);

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
