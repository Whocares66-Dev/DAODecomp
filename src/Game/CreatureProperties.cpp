#include "CreatureProperties.h"

#include <intrin.h>

#include "CRules.h"
#include "ECBase/ECString.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Field.h"

// Save schema templates destroy the field array inline and call the vector cleanup out of line.
template<> __declspec(nothrow) void std::vector<Gff4::Field>::_Tidy();
template<> __forceinline ECBase::ECDynArray<Gff4::Field>::~ECDynArray() {}

#include "CreaturePropertyDepletable.h"
#include "Gff4/RootedFile.h"

#pragma intrinsic(_ReadWriteBarrier)

extern CRules* g_rules;
extern const double DAT_00ADE210;

static __forceinline void AddSaveField(Gff4::Template* saveTemplate, unsigned int id)
{
    saveTemplate->AddField(id, Gff4::FieldType(0xa000ffff));
}

// FUNCTION: 0x00795BA0
void CreatureProperties::RegenerateAll(int elapsed)
{
    for (unsigned int i = 0; i < s_defaultProperties.InlineSize(); ++i) {
        (*this)[i]->Regenerate(elapsed);
    }
}

// ResetToDefaults calls vector::size out of line while still inlining indexed access.
#pragma inline_depth(0)
// FUNCTION: 0x00795C10
void CreatureProperties::ResetToDefaults()
{
    unsigned int i = 0;
    unsigned int n = size();
    if (n > 0) {
        do {
            float v1 = ((*this)[i]->minimum < DAT_00ADE210 ? 0.0f : (*this)[i]->minimum);
            float v = v1 < (*this)[i]->maximum
                ? ((*this)[i]->minimum < DAT_00ADE210 ? 0.0f : (*this)[i]->minimum)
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
    if (RawFirst() == 0) {
        length = 0;
    } else {
        length = RawLast() - RawFirst();
    }
    _ReadWriteBarrier();
    unsigned short n = static_cast<unsigned short>(length);
    if (n > 0) {
        unsigned i = 0;
        unsigned count = n;
        do {
            if ((*this)[i] != 0) {
                CreatureProperty** property = &(*this)[i];
                (*property)->ClearModified();
            }
            ++i;
            --count;
        } while (count != 0);
    }
}

// FUNCTION: 0x00796170
void CreatureProperties::CloneDefaultProperties()
{
    ReserveIfAboveSize(s_defaultProperties.size());
    for (unsigned int i = 0; i < s_defaultProperties.size(); ++i) {
        push_back(static_cast<CreatureProperty*>((*s_defaultProperties.GetOrDefault(i))->Clone(this)));
    }
}

// FUNCTION: 0x007966D0
void CreatureProperties::LoadHeroicDefinitions(bool isHero)
{
    C2DASource* table = g_rules->gdaStore->FindTable(0x10d);
    if (table != 0) {
        int n = table->vf14();
        heroicProperties.ReserveIfAboveSize(n);
        for (int i = 0; i < n; ++i) {
            std::wstring name;
            table->GetStringByRowIndex(i, 0x1f872a59, &name);
            ECBase::ECString label;
            table->GetStringByRowIndex(i, 0x12a02374, &label);
            int value;
            table->GetIntByRowIndex(i, 0x106ccdd5, &value);
            CreatureProperty* p = CreatureProperty::Create(&label, &name, &heroicProperties, this, value);
            if (p != 0) {
                p->SetLimitsFromRow(table, i);
            }
        }
    }
    if (isHero == true) {
        table = g_rules->gdaStore->FindTable(0x10e);
        if (table != 0) {
            int n = table->vf14();
            s_partyProperties.ReserveIfAboveSize(n);
            for (int i = 0; i < n; ++i) {
                std::wstring name;
                table->GetStringByRowIndex(i, 0x1f872a59, &name);
                ECBase::ECString label;
                table->GetStringByRowIndex(i, 0x12a02374, &label);
                int value;
                table->GetIntByRowIndex(i, 0x106ccdd5, &value);
                CreatureProperty* p = CreatureProperty::Create(&label, &name, &s_partyProperties, 0, value);
                if (p != 0) {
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
    if (s_instanceCount == 0) {
        s_defaultProperties.DeleteAllVirtual(false);
        s_partyProperties.DeleteAllVirtual(false);
    }
}

// FUNCTION: 0x00796AD0
CreatureProperties::CreatureProperties()
{
    dirty = true;
    if (s_instanceCount == 0) {
        LoadDefinitions();
    }
    s_instanceCount = s_instanceCount + 1;
    CloneDefaultProperties();
}

// FUNCTION: 0x00796B50
void CreatureProperties::RegisterSaveStructs(void* templ, void* registry)
{
    Gff4::Template* saveTemplate = static_cast<Gff4::Template*>(templ);
    Gff4::RootedFile* file = static_cast<Gff4::RootedFile*>(registry);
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
void CreatureProperties::WriteToSave(void* saveStruct, bool isHero)
{
    Gff4::BlockRef* blk = static_cast<Gff4::BlockRef*>(saveStruct);
    Gff4::BlockRef local;
    blk->GetGenericListField(&local, 0x3fde);
    WriteToSaveList(&local, this);
    if (blk->HasField(0x3fdf)) {
        Gff4::BlockRef tmp;
        Gff4::BlockRef* src = blk->GetGenericListField(&tmp, 0x3fdf);
        local = *src;
        WriteToSaveList(&local, &heroicProperties);
    }
    if (blk->HasField(0x3fe0) && isHero) {
        Gff4::BlockRef tmp;
        Gff4::BlockRef* src = blk->GetGenericListField(&tmp, 0x3fe0);
        local = *src;
        WriteToSaveList(&local, &s_partyProperties);
    }
}
