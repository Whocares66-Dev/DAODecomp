// The original translation unit of the object 0x00795930..0x007970D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "CClientExoApp.h"
#include "CreatureProperty.h"
#include "DerivedFunctionality.h"
#include "CreaturePropertySimple.h"
#include "CreaturePropertyAttribute.h"
#include "CreaturePropertyDepletable.h"
#include "CreaturePropertyDerived.h"
#include "ECBase/ECString.h"
#include <stddef.h>

extern "C" wchar_t *__cdecl wcsncpy(wchar_t *, const wchar_t *, size_t);

__forceinline void PushProperty(std::vector<CreatureProperty *> *list, CreatureProperty *obj, ECBase::ECString *a2)
{
    wcsncpy(obj->name, a2->c_str(), 20);
    list->push_back(obj);
}

// The literals convert at the call (ECString(const char*) 0x004C4140): a temporary bound to
// const ECString& is no /GS buffer, so it sits below the shadow copy of the list parameter.
__forceinline bool NotEqualType(ECBase::ECString &upper, const ECBase::ECString &type)
{
    return upper.operator!=(const_cast<ECBase::ECString *>(&type));
}

class RowTable
{
  public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void GetRowValue(unsigned int row, unsigned int key, float *out);
};

namespace
{
typedef CreatureProperty StdLayoutClass0;

typedef char StdOffset0_name[offsetof(StdLayoutClass0, name) == 0x4 ? 1 : -1];

typedef char StdOffset0_minimum[offsetof(StdLayoutClass0, minimum) == 0x2C ? 1 : -1];

typedef char StdOffset0_minimumAsCleared[offsetof(StdLayoutClass0, minimumAsCleared) == 0x30 ? 1 : -1];

typedef char StdOffset0_maximum[offsetof(StdLayoutClass0, maximum) == 0x34 ? 1 : -1];

typedef char StdOffset0_maximumAsCleared[offsetof(StdLayoutClass0, maximumAsCleared) == 0x38 ? 1 : -1];

} // namespace

#include <new>
#include "CreatureProperties.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Template.h"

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

namespace Math
{
float __cdecl Clamp(float value, float maximum, float minimum);

}

#include <intrin.h>
#include "CRules.h"
#include "Gff4/Field.h"
#include "Gff4/RootedFile.h"
#include "Gff4/FieldIds.h"
#include "ECBase/ECDynArrayOps.h"

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<unsigned short> &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase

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

// From src/Game/0x00795930_CreatureProperty_CreatureProperty.cpp
// FUNCTION: 0x00795930 CreatureProperty::~CreatureProperty

// From src/Game/0x00795940_CreatureProperty_GetCurrent.cpp
// FUNCTION: 0x00795940
float CreatureProperty::GetCurrent()
{
    return (-1.0f);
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

// From src/Game/0x00795990_CreaturePropertyAttribute_Clone.cpp
// FUNCTION: 0x00795990
void *CreaturePropertyAttribute::Clone(void *owner)
{
    return new CreaturePropertyAttribute(this, owner);
}

// FUNCTION: 0x00795A10
float CreaturePropertySimple::GetBase()
{
    return base;
}

// From src/Game/0x00795A20_CreaturePropertyAttribute_GetModifier.cpp
// FUNCTION: 0x00795A20
float CreaturePropertyAttribute::GetModifier()
{
    return unk54;
}

// From src/Game/0x00795A30_CreaturePropertyAttribute_AddModifier.cpp
// FUNCTION: 0x00795A30
void CreaturePropertyAttribute::AddModifier(float value)
{
    modifier = value + modifier;
}

// From src/Game/0x00795A40_CreaturePropertyAttribute_SetModifier.cpp
// FUNCTION: 0x00795A40
void CreaturePropertyAttribute::SetModifier(float value)
{
    modifier = value;
}

// From src/Game/0x00795A50_CreaturePropertyAttribute_GetSaveStructType.cpp
// FUNCTION: 0x00795A50
int CreaturePropertyAttribute::GetSaveStructType()
{
    return s_saveTemplate;
}

// From src/Game/0x00795A60_CreaturePropertyDerived_CreaturePropertyDerived.cpp
// FUNCTION: 0x00795A60
CreaturePropertyDerived::CreaturePropertyDerived(void *container, int engineLink)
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

// From src/Game/0x00796230_CreatureProperty_Create.cpp
// FUNCTION: 0x00796230
CreatureProperty *CreatureProperty::Create(ECBase::ECString *a1, ECBase::ECString *a2,
                                           std::vector<CreatureProperty *> *a3, void *container, int engineLink)
{
    CreatureProperty *obj;
    ECBase::ECString upper = a1->ToUpperAscii();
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
    PushProperty(a3, obj, a2);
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
        ECBase::ECString name;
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
            ECBase::ECString name;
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
                ECBase::ECString name;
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

// FUNCTION: 0x00AD2DF0 `dynamic initializer for 'CreatureProperties::s_defaultProperties''
// FUNCTION: 0x00AD85D0 `dynamic atexit destructor for 'CreatureProperties::s_defaultProperties''
ECBase::ECDynArray<CreatureProperty *> CreatureProperties::s_defaultProperties(0);

// FUNCTION: 0x00AD2E10 `dynamic initializer for 'CreatureProperties::s_partyProperties''
// FUNCTION: 0x00AD85E0 `dynamic atexit destructor for 'CreatureProperties::s_partyProperties''
ECBase::ECDynArray<CreatureProperty *> CreatureProperties::s_partyProperties(0);

// FUNCTION: 0x00795B40 ECBase::ECDynArray<unsigned short>::IsEmpty

// FUNCTION: 0x00796940 ECBase::ECDynArray<CreatureProperty *>::DeleteAllVirtual
