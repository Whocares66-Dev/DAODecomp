// The original translation unit of the object 0x00795930..0x007970D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "CreatureProperties.h"
#include "CreatureProperty.h"
#include "CreaturePropertyAttribute.h"
#include "CreaturePropertyDepletable.h"
#include "CreaturePropertyDerived.h"
#include "CreaturePropertySimple.h"
#include "CRules.h"
#include "ECBase/ECString.h"
#include "Gff4/BlockRef.h"
#include "Gff4/FieldIds.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include <wchar.h>

extern CRules *g_rules;

// FUNCTION: 0x00795930 CreatureProperty::~CreatureProperty

// FUNCTION: 0x00795940
float CreatureProperty::GetCurrent()
{
    return -1.0f;
}

float CreatureProperty::GetBase()
{
    return 0.0f;
}

// the exe folds this trivial body with Stub::ReturnZeroFloat (0x0083A430)
float CreatureProperty::GetModifier()
{
    return 0.0f;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CreatureProperty::AddModifier(float)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CreatureProperty::SetModifier(float)
{
}

// FUNCTION: 0x00795990
CreatureProperty *CreaturePropertyAttribute::Clone(CreatureProperties *owner)
{
    return new CreaturePropertyAttribute(this, owner);
}

// FUNCTION: 0x00795A10
float CreaturePropertySimple::GetBase()
{
    return base;
}

// FUNCTION: 0x00795A20
float CreaturePropertyAttribute::GetModifier()
{
    return modifier;
}

// FUNCTION: 0x00795A30
void CreaturePropertyAttribute::AddModifier(float value)
{
    modifier = value + modifier;
}

// FUNCTION: 0x00795A40
void CreaturePropertyAttribute::SetModifier(float value)
{
    modifier = value;
}

// FUNCTION: 0x00795A50
int CreaturePropertyAttribute::GetSaveStructType()
{
    return s_saveTemplate;
}

// FUNCTION: 0x00795A60
CreaturePropertyDerived::CreaturePropertyDerived(CreatureProperties *container, int engineLink)
    : CreatureProperty(), DerivedFunctionality(container, engineLink)
{
}

// the exe folds this trivial body with Stub::ReturnMinusOne (0x004E13D0)
int CreaturePropertyDerived::GetSaveStructType()
{
    return -1;
}

// the exe folds this trivial body with Stub::ReturnFour (0x00A11120)
int CreaturePropertyDerived::vf00()
{
    return 4;
}

// FUNCTION: 0x00795B40 ECBase::ECDynArray<unsigned short>::IsEmpty

// FUNCTION: 0x00795BA0
void CreatureProperties::RegenerateAll(int elapsed)
{
    for (unsigned int i = 0; i < s_defaultProperties.InlineSize(); ++i)
    {
        (*this)[i]->Regenerate(elapsed);
    }
}

// FUNCTION: 0x00795C10
void CreatureProperties::ResetToDefaults()
{
    for (unsigned int i = 0; i < size(); ++i)
    {
        const float lower = (0.0f > (*this)[i]->minimum ? 0.0f : (*this)[i]->minimum);
        const float value = lower < (*this)[i]->maximum ? (0.0f > (*this)[i]->minimum ? 0.0f : (*this)[i]->minimum)
                                                        : (*this)[i]->maximum;
        (*this)[i]->SetBase(value);
        (*this)[i]->SetCurrent(value);
    }
}

// FUNCTION: 0x00795DA0
void CreatureProperties::ClearAllModified()
{
    const unsigned int length = InlineSize();
    const unsigned short n = static_cast<unsigned short>(length);
    for (unsigned short i = 0; i < n; ++i)
    {
        if ((*this)[i] != 0)
            (*this)[i]->ClearModified();
    }
}

// FUNCTION: 0x00795E20
void CreatureProperties::ResetToDefaultsFromTemplate(CResGFF *gff, unsigned int *structure)
{
    ResetToDefaults();
}

// FUNCTION: 0x00795E30
void CreatureProperties::Load(Gff4::BlockRef *saveStruct, bool isHero)
{
    Gff4::BlockRef list;
    saveStruct->GetGenericListField(&list, Gff4::FieldId::SavegameStatList);
    Gff4::GenericBlockRef element;
    Gff4::BlockRef sub(0, 0, 0);
    unsigned int count = list.GetListCount();
    for (unsigned int i = 0; i < count; ++i)
    {
        element = list.GetGenericListElement(i);
        if (element.block != 0)
        {
            Gff4::BlockRef resolved;
            sub = *element.ResolveStruct(&resolved);
            if (sub.block != 0)
            {
                const unsigned short idx = sub.GetUInt16(Gff4::FieldId::SavegameStatPropertyIndex, 0xffff);
                if (idx < size())
                {
                    (*this)[idx]->ReadFromSave(&sub);
                }
            }
        }
    }
    if (saveStruct->HasField(Gff4::FieldId::SavegameHeroicStatList))
    {
        {
            Gff4::BlockRef field;
            list = *saveStruct->GetGenericListField(&field, Gff4::FieldId::SavegameHeroicStatList);
        }
        count = list.GetListCount();
        for (unsigned int i = 0; i < count; ++i)
        {
            element = list.GetGenericListElement(i);
            if (element.block != 0)
            {
                Gff4::BlockRef resolved;
                sub = *element.ResolveStruct(&resolved);
                if (sub.block != 0)
                {
                    const unsigned short idx = sub.GetUInt16(Gff4::FieldId::SavegameStatPropertyIndex, 0xffff);
                    if (idx < heroicProperties.InlineSize())
                    {
                        heroicProperties[idx]->ReadFromSave(&sub);
                    }
                }
            }
        }
    }
    if (saveStruct->HasField(Gff4::FieldId::SavegameHeroicPartyStatList) && isHero == true)
    {
        {
            Gff4::BlockRef field;
            list = *saveStruct->GetGenericListField(&field, Gff4::FieldId::SavegameHeroicPartyStatList);
        }
        count = list.GetListCount();
        for (unsigned int i = 0; i < count; ++i)
        {
            element = list.GetGenericListElement(i);
            if (element.block != 0)
            {
                Gff4::BlockRef resolved;
                sub = *element.ResolveStruct(&resolved);
                if (sub.block != 0)
                {
                    const unsigned short idx = sub.GetUInt16(Gff4::FieldId::SavegameStatPropertyIndex, 0xffff);
                    if (idx < s_partyProperties.InlineSize())
                    {
                        s_partyProperties[idx]->ReadFromSave(&sub);
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x00796170
void CreatureProperties::CloneDefaultProperties()
{
    ReserveIfAboveSize(s_defaultProperties.size());
    for (unsigned int i = 0; i < s_defaultProperties.size(); ++i)
    {
        push_back((*s_defaultProperties.GetOrDefault(i))->Clone(this));
    }
}

static inline void PushProperty(std::vector<CreatureProperty *> *properties, CreatureProperty *property,
                                const ECBase::ECString *name)
{
    wcsncpy(property->name, name->c_str(), 20);
    properties->push_back(property);
}

// ECString::operator!= takes a mutable pointer, but only reads its argument.
static inline bool NotEqualType(ECBase::ECString &upper, const ECBase::ECString &type)
{
    return upper != const_cast<ECBase::ECString *>(&type);
}

// FUNCTION: 0x00796230
CreatureProperty *CreatureProperty::Create(ECBase::ECString *type, ECBase::ECString *name,
                                           std::vector<CreatureProperty *> *properties, CreatureProperties *container,
                                           int engineLink)
{
    CreatureProperty *obj;
    ECBase::ECString upper = type->ToUpperAscii();
    if (upper == "ATTRIBUTE")
    {
        obj = new CreaturePropertyAttribute(container, engineLink);
    }
    else if (upper == "SIMPLE")
    {
        obj = new CreaturePropertySimple(container, engineLink);
    }
    else if (upper == "DEPLETABLE")
    {
        obj = new CreaturePropertyDepletable(container, engineLink);
    }
    else if (upper == "DERIVED")
    {
        obj = new CreaturePropertyDerived(container, engineLink);
    }
    else
    {
        NotEqualType(upper, "INVALID");
        obj = new CreaturePropertySimple(container, engineLink);
    }
    PushProperty(properties, obj, name);
    return obj;
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CreatureProperty::SetRegenerationParameter(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CreatureProperty::Regenerate(int)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CreatureProperty::SetCurrent(float)
{
}

// FUNCTION: 0x007964F0
void __cdecl CreatureProperties::LoadDefinitions()
{
    int engineLink;
    int row;
    C2DASource *table = g_rules->gdaStore->FindTable(0x62);
    int count = table->vf14();
    s_defaultPropertyCount = count;
    s_defaultProperties.ReserveIfAboveSize(count);
    for (row = 0; row < count; ++row)
    {
        ECBase::ECString name;
        table->GetStringByRowIndex(row, 0x1f872a59, &name);
        ECBase::ECString type;
        table->GetStringByRowIndex(row, 0x12a02374, &type);
        table->GetIntByRowIndex(row, 0x106ccdd5, &engineLink);
        CreatureProperty *p = CreatureProperty::Create(&type, &name, &s_defaultProperties, 0, engineLink);
        if (p)
        {
            p->SetLimitsFromRow(table, row);
        }
    }
    for (row = 0; row < count; ++row)
    {
        int regenNonCombat = 0;
        int regenCombat = 0;
        table->GetIntByRowIndex(row, 0x7a3df160, &regenNonCombat);
        table->GetIntByRowIndex(row, 0xe24b074d, &regenCombat);
        if (regenCombat != 0 || regenNonCombat != 0)
        {
            CreatureProperty *p = s_defaultProperties[row];
            if (p != 0)
            {
                p->SetRegenerationParameter(0, regenNonCombat);
                p->SetRegenerationParameter(1, regenCombat);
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
            ECBase::ECString name;
            table->GetStringByRowIndex(i, 0x1f872a59, &name);
            ECBase::ECString type;
            table->GetStringByRowIndex(i, 0x12a02374, &type);
            int engineLink;
            table->GetIntByRowIndex(i, 0x106ccdd5, &engineLink);
            CreatureProperty *p = CreatureProperty::Create(&type, &name, &heroicProperties, this, engineLink);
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
                ECBase::ECString name;
                table->GetStringByRowIndex(i, 0x1f872a59, &name);
                ECBase::ECString type;
                table->GetStringByRowIndex(i, 0x12a02374, &type);
                int engineLink;
                table->GetIntByRowIndex(i, 0x106ccdd5, &engineLink);
                CreatureProperty *p = CreatureProperty::Create(&type, &name, &s_partyProperties, 0, engineLink);
                if (p != 0)
                {
                    p->SetLimitsFromRow(table, i);
                }
            }
        }
    }
}

// FUNCTION: 0x00796940 ECBase::ECDynArray<CreatureProperty *>::DeleteAllVirtual

// FUNCTION: 0x00796A50
CreatureProperties::~CreatureProperties()
{
    DeleteAllVirtual(false);
    if (--s_instanceCount == 0)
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
    ++s_instanceCount;
    CloneDefaultProperties();
}

// FUNCTION: 0x00796B50
void CreatureProperties::RegisterSaveStructs(Gff4::Template *saveTemplate, Gff4::RootedFile *file)
{
    Gff4::Template simple(0x4c504d53);
    CreaturePropertySimple::DefineSaveStruct(&simple, file);
    CreaturePropertySimple::s_saveTemplate = file->AddTemplate(&simple);
    Gff4::Template attr(0x52545441);
    CreaturePropertyAttribute::DefineSaveStruct(&attr, file);
    CreaturePropertyAttribute::s_saveTemplate = file->AddTemplate(&attr);
    Gff4::Template depl(0x544c5044);
    CreaturePropertyDepletable::DefineSaveStruct(&depl, file);
    CreaturePropertyDepletable::s_saveTemplate = file->AddTemplate(&depl);
    AddField(*saveTemplate, Gff4::FieldId::SavegameStatList, 0xa000ffff);
    AddField(*saveTemplate, Gff4::FieldId::SavegameHeroicStatList, 0xa000ffff);
    AddField(*saveTemplate, Gff4::FieldId::SavegameHeroicPartyStatList, 0xa000ffff);
}

// FUNCTION: 0x00796CD0
void CreatureProperties::WriteToSaveList(Gff4::BlockRef *list, ECBase::ECDynArray<CreatureProperty *> *properties)
{
    const unsigned int propertyIdField = Gff4::FieldId::SavegameStatPropertyIndex;
    Gff4::GenericBlockRef element;

    if (!list->block)
        return;

    Gff4::BlockRef target(0, 0, 0);
    const unsigned int listCount = list->GetListCount();
    ECBase::ECDynArray<unsigned short> pending(0);
    Gff4::BlockRef resolved;
    const unsigned int propertyCount = properties->size();
    for (unsigned short id = 0;; ++id)
    {
        // Append missing properties in one resize after updating the existing records.
        if (id >= static_cast<unsigned short>(propertyCount))
        {
            if (!pending.IsEmpty())
            {
                const unsigned int first = list->GetListCount();
                const unsigned int count = pending.size();
                list->ResizeList(first + count);
                for (unsigned int i = 0; i < count; ++i)
                {
                    const unsigned int pendingId = pending[i];
                    // The save field is 16 bits, but the writer keeps a 32-bit copy on the stack.
                    const unsigned int savedId = pendingId;
                    element = list->GetGenericListElement(first + i);
                    element.NewStructBlock((*properties)[static_cast<unsigned short>(pendingId)]->GetSaveStructType());
                    target = *element.ResolveStruct(&resolved);
                    target.SetUInt16(propertyIdField, reinterpret_cast<const unsigned short &>(savedId));
                    (*properties)[static_cast<unsigned short>(pendingId)]->WriteToSave(&target);
                }
            }
            return;
        }
        if (!(*properties)[id])
            continue;
        bool saved = false;
        for (unsigned int index = 0; index < listCount; ++index)
        {
            element = list->GetGenericListElement(index);
            if (element.block)
            {
                target = *element.ResolveStruct(&resolved);
                if (target.block && target.GetUInt16(propertyIdField, 0xffff) == id)
                {
                    (*properties)[id]->WriteToSave(&target);
                    saved = true;
                    break;
                }
            }
        }
        if (!saved && (*properties)[id]->IsModified())
            pending.push_back(id);
    }
}

// FUNCTION: 0x00796FF0
void CreatureProperties::DeleteHeroicStatList()
{
    heroicProperties.DeleteAllVirtual(false);
}

// FUNCTION: 0x00797000
void CreatureProperties::WriteToSave(Gff4::BlockRef *saveStruct, bool isHero)
{
    Gff4::BlockRef local;
    saveStruct->GetGenericListField(&local, Gff4::FieldId::SavegameStatList);
    WriteToSaveList(&local, this);
    if (saveStruct->HasField(Gff4::FieldId::SavegameHeroicStatList))
    {
        Gff4::BlockRef tmp;
        local = *saveStruct->GetGenericListField(&tmp, Gff4::FieldId::SavegameHeroicStatList);
        WriteToSaveList(&local, &heroicProperties);
    }
    if (saveStruct->HasField(Gff4::FieldId::SavegameHeroicPartyStatList) && isHero)
    {
        Gff4::BlockRef tmp;
        local = *saveStruct->GetGenericListField(&tmp, Gff4::FieldId::SavegameHeroicPartyStatList);
        WriteToSaveList(&local, &s_partyProperties);
    }
}

int CreatureProperties::s_instanceCount;

unsigned int CreatureProperties::s_defaultPropertyCount;

// FUNCTION: 0x00AD2DF0 `dynamic initializer for 'CreatureProperties::s_defaultProperties''
// FUNCTION: 0x00AD85D0 `dynamic atexit destructor for 'CreatureProperties::s_defaultProperties''
ECBase::ECDynArray<CreatureProperty *> CreatureProperties::s_defaultProperties(0);

// FUNCTION: 0x00AD2E10 `dynamic initializer for 'CreatureProperties::s_partyProperties''
// FUNCTION: 0x00AD85E0 `dynamic atexit destructor for 'CreatureProperties::s_partyProperties''
ECBase::ECDynArray<CreatureProperty *> CreatureProperties::s_partyProperties(0);
