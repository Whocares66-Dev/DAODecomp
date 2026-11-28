#include "CreatureProperties.h"

#include <intrin.h>

#include "CRules.h"
#include "ECBase/ECString.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Field.h"

// Save schema templates destroy the field array inline and call the vector
// cleanup out of line.
template <> __declspec(nothrow) void std::vector<Gff4::Field>::_Tidy();
template <> __forceinline ECBase::ECDynArray<Gff4::Field>::~ECDynArray()
{
}

#include "CreaturePropertyDepletable.h"
#include "Gff4/RootedFile.h"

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
    saveStruct->GetGenericListField(&v.list, 0x3fde);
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
                    unsigned short idx = v.sub.GetUInt16(0x3fe1, (short *)&v.def);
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
    if (saveStruct->HasField(0x3fdf))
    {
        v.list = *saveStruct->GetGenericListField(&v.tmp, 0x3fdf);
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
                        unsigned short idx = v.sub.GetUInt16(0x3fe1, (short *)&v.def);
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
    if (saveStruct->HasField(0x3fe0) && isHero == true)
    {
        v.list = *saveStruct->GetGenericListField(&v.tmp, 0x3fe0);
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
                        unsigned short idx = v.sub.GetUInt16(0x3fe1, (short *)&v.def);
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
    AddSaveField(saveTemplate, 0x3fde);
    AddSaveField(saveTemplate, 0x3fdf);
    AddSaveField(saveTemplate, 0x3fe0);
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
    blk->GetGenericListField(&local, 0x3fde);
    WriteToSaveList(&local, this);
    if (blk->HasField(0x3fdf))
    {
        Gff4::BlockRef tmp;
        Gff4::BlockRef *src = blk->GetGenericListField(&tmp, 0x3fdf);
        local = *src;
        WriteToSaveList(&local, &heroicProperties);
    }
    if (blk->HasField(0x3fe0) && isHero)
    {
        Gff4::BlockRef tmp;
        Gff4::BlockRef *src = blk->GetGenericListField(&tmp, 0x3fe0);
        local = *src;
        WriteToSaveList(&local, &s_partyProperties);
    }
}
