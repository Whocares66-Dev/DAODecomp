// The original translation unit of the object 0x0069BAA0..0x0069D200 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ScriptingPCH.h"
#include "CScriptEvent.h"
#include "CDataArrays.h"
#include "CGameEffect.h"
#include "CResGFF.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Gff4/Block.h"
#include "Gff4/BlockRef.h"
#include "Gff4/FieldIds.h"
#include "Gff4/FieldTypeCode.h"
#include "Gff4/File.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "Gff4/TypeWord.h"
#include <string>
#include <string.h>
#include <vector>

// FUNCTION: 0x00AD12F0 `dynamic initializer for 'ECBase::ECDynArray<CScriptEvent::ResourceName>::s_default''
// FUNCTION: 0x00AD7080 `dynamic atexit destructor for 'ECBase::ECDynArray<CScriptEvent::ResourceName>::s_default''
template __declspec(noinline) CScriptEvent::ResourceName *ECBase::ECDynArray<CScriptEvent::ResourceName>::GetOrDefault(
    unsigned int index);

// FUNCTION: 0x0069C960 std::vector<CScriptEvent::ResourceName>::resize(unsigned int, CScriptEvent::ResourceName)
// FUNCTION: 0x0069CC70 std::vector<CScriptEvent::ResourceName>::resize(unsigned int)
template __declspec(noinline) void std::vector<CScriptEvent::ResourceName>::resize(size_type count);

template __declspec(noinline) void std::vector<void *>::resize(size_type count);

// From src/Scripting/0x0069BAA0_CScriptEvent_InitStaticOnce.cpp
// FUNCTION: 0x0069BAA0
void CScriptEvent::InitStaticOnce()
{
    static bool s_staticInitialized;
    if (!s_staticInitialized)
    {
        s_staticInitialized = true;
    }
}

// From src/Scripting/0x0069BAC0_CScriptEvent_CScriptEvent.cpp
// FUNCTION: 0x0069BAC0
CScriptEvent::CScriptEvent() : type(0), creator(0xffffffff), target(0xffffffff)
{
    resourceNames = 0;
    attachedPointers = 0;
    InitStaticOnce();
}

// From src/Scripting/0x0069BB30_CScriptEvent_CScriptEvent.cpp
// FUNCTION: 0x0069BB30
CScriptEvent::CScriptEvent(const CDataArrays &dataArrays)
    : CDataArrays(dataArrays), type(0), creator(0xffffffff), target(0xffffffff)
{
    resourceNames = 0;
    attachedPointers = 0;
}

// FUNCTION: 0x0069BBA0
int CScriptEvent::Equals(const CScriptEvent *other)
{
    if (type != other->type)
        return 0;
    if (creator != other->creator)
        return 0;
    if (target != other->target)
        return 0;
    return CDataArrays::Equals(other);
}

// FUNCTION: 0x0069BBD0 CScriptEvent::ResourceName::ResourceName(const CScriptEvent::ResourceName &)

// From src/Scripting/0x0069BC60_CScriptEvent_WriteToResGFF.cpp
// FUNCTION: 0x0069BC60
int CScriptEvent::WriteToResGFF(CResGFF *r, unsigned int *structId)
{
    r->WriteFieldINT(structId, type, "EventType");
    r->WriteFieldDWORD(structId, creator, "Creator");
    r->WriteFieldDWORD(structId, target, "Target");
    Gff4::BlockRef local(0, 0, 0);
    CDataArrays::WriteToSave(r, structId, &local);
    return 1;
}

// FUNCTION: 0x0069BCD0
int CScriptEvent::ReadFromResGFF(CResGFF *res, unsigned int *structId)
{
    int ok;
    type = res->ReadFieldINT(structId, "EventType", &ok, 0);
    creator = res->ReadFieldDWORD(structId, "Creator", &ok, 0xffffffff);
    target = res->ReadFieldDWORD(structId, "Target", &ok, 0xffffffff);
    Gff4::BlockRef local(0, 0, 0);
    CDataArrays::ReadFromSave(res, structId, &local);
    return 1;
}

// FUNCTION: 0x0069BD60 ECBase::ECDynArray<CScriptEvent::ResourceName>::GetOrDefault

// FUNCTION: 0x0069BDB0
CGameEffect *CScriptEvent::GetAttachedEffect(unsigned int index)
{
    if (attachedPointers && index < attachedPointers->Count())
        return static_cast<CGameEffect *>(*attachedPointers->At(index));
    return 0;
}

static inline unsigned int GetElementOffset(const Gff4::BlockRef &list, int index)
{
    const unsigned int size = list.block->file->GetTypeSizeFwd(Gff4::TypeWord(list.offset));
    return size * index + 4;
}

// From src/Resources/0x0069BDE0_Gff4_BlockRef_GetListElementString.cpp
// FUNCTION: 0x0069BDE0
ECBase::ECString Gff4::BlockRef::GetListElementString(int index)
{
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        const unsigned int position = GetElementOffset(*this, index);
        return child->ReadStringChecked(position, TypeWord(offset));
    }
    return ECBase::ECString();
}

// FUNCTION: 0x0069BE50
void Gff4::BlockRef::SetListElementString(int index, const ECBase::ECString *str)
{
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        child->SetString(GetElementOffset(*this, index), str);
    }
}

static inline void WriteResourceName(Gff4::BlockRef &list, int index, const ECBase::ECString &name)
{
    list.SetListElementString(index, &name);
}

// FUNCTION: 0x0069BF70
void CScriptEvent::WriteToSave(Gff4::BlockRef *block)
{
    Gff4::BlockRef names;
    block->SetInt32(Gff4::FieldId::SavegameScriptEventType, type);
    block->SetUInt32(Gff4::FieldId::SavegameScriptEventCreator, creator);
    block->SetUInt32(Gff4::FieldId::SavegameScriptEventTarget, target);
    block->SetStringById(Gff4::FieldId::SavegameScriptEventScriptName, &ownScript);
    block->GetStructFieldRef(&names, Gff4::FieldId::SavegameScriptEventResourceList);
    if (names.block != 0 && resourceNames != 0)
    {
        unsigned int count = resourceNames->InlineSize();
        names.ResizeList(count);
        for (unsigned int index = 0; index < count; ++index)
        {
            WriteResourceName(names, index, ECBase::ECString((*resourceNames)[index]));
        }
    }
    Gff4::BlockRef values = block->GetStructField(Gff4::FieldId::SavegameScriptEventData);
    CDataArrays::WriteToSave(0, 0, &values);
}

// FUNCTION: 0x0069C0F0
ECBase::ECString *CScriptEvent::GetResource(unsigned int index)
{
    if (resourceNames && index < resourceNames->size())
        return resourceNames->GetOrDefault(index);
    static ECBase::ECString s_emptyString;
    return &s_emptyString;
}

// From src/Scripting/0x0069C720_CScriptEvent_CScriptEvent.cpp
// FUNCTION: 0x0069C720
CScriptEvent::~CScriptEvent()
{
    if (attachedPointers != 0)
    {
        delete attachedPointers;
        attachedPointers = 0;
    }
    if (resourceNames != 0)
    {
        delete resourceNames;
        resourceNames = 0;
    }
}

// FUNCTION: 0x0069C7D0 std::vector<CScriptEvent::ResourceName>::operator=
// FUNCTION: 0x0069CAB0 ECBase::ECDynArray<CScriptEvent::ResourceName>::ECDynArray
template ECBase::ECDynArray<CScriptEvent::ResourceName>::ECDynArray(const ECDynArray &);

// FUNCTION: 0x0069CB10
CScriptEvent::CScriptEvent(const CScriptEvent &other)
    : CDataArrays(other), type(other.type), creator(other.creator), target(other.target)
{
    resourceNames = 0;
    attachedPointers = 0;
    if (other.resourceNames != 0)
    {
        resourceNames = new ECBase::ECDynArray<ResourceName>(*other.resourceNames);
    }
    if (other.attachedPointers != 0)
    {
        attachedPointers = new ECBase::ECDynArray<void *>(*other.attachedPointers);
    }
}

// FUNCTION: 0x0069CC00 ECBase::ECDynArray<CScriptEvent::ResourceName>::ECDynArray(unsigned int)

// From src/Scripting/0x0069CCA0_CScriptEvent_DefineSaveStruct.cpp
// FUNCTION: 0x0069CCA0
unsigned int CScriptEvent::DefineSaveStruct(Gff4::RootedFile *context)
{
    unsigned int r = CDataArrays::DefineSaveStruct(context);
    Gff4::Template local(0x31454353);
    AddField(local, Gff4::FieldId::SavegameScriptEventType, Gff4::kFieldTypeSint32);
    AddField(local, Gff4::FieldId::SavegameScriptEventCreator, Gff4::kFieldTypeUint32);
    AddField(local, Gff4::FieldId::SavegameScriptEventTarget, Gff4::kFieldTypeUint32);
    AddField(local, Gff4::FieldId::SavegameScriptEventScriptName, Gff4::kFieldTypeString);
    AddField(local, Gff4::FieldId::SavegameScriptEventResourceList, 0x80000000u | Gff4::kFieldTypeString);
    AddField(local, Gff4::FieldId::SavegameScriptEventData, r | 0x40000000);
    return context->AddTemplate(&local);
}

// FUNCTION: 0x0069CDC0
int CScriptEvent::ReadFromSave(Gff4::BlockRef *reader)
{
    const int defaultType = type;
    type = reader->GetInt32(Gff4::FieldId::SavegameScriptEventType, defaultType);
    creator = reader->GetRawDword(Gff4::FieldId::SavegameScriptEventCreator, creator);
    target = reader->GetRawDword(Gff4::FieldId::SavegameScriptEventTarget, target);
    ownScript = reader->GetStringById(Gff4::FieldId::SavegameScriptEventScriptName, ownScript);

    Gff4::BlockRef list;
    reader->GetStructFieldRef(&list, Gff4::FieldId::SavegameScriptEventResourceList);
    if (list.block)
    {
        unsigned int count = list.GetListCount();
        if (count > 0)
        {
            resourceNames = new ECBase::ECDynArray<ResourceName>(0);
            resourceNames->resize(count);
            for (unsigned int index = 0; index < count; ++index)
                (*resourceNames)[index] = list.GetListElementString(index);
        }
    }
    Gff4::BlockRef data = reader->GetStructField(Gff4::FieldId::SavegameScriptEventData);
    CDataArrays::ReadFromSave(0, 0, &data);
    return 1;
}

// FUNCTION: 0x0069CF90
void CScriptEvent::ForScript_SetEventResource(unsigned int index, ECBase::ECString *value)
{
    if (resourceNames == 0)
        resourceNames = new ECBase::ECDynArray<ResourceName>(0);
    if (resourceNames != 0)
    {
        if (index >= resourceNames->InlineSize())
            resourceNames->resize(index + 1);
        ResourceName *name = resourceNames->GetOrDefault(index);
        *name = *value;
    }
}

// FUNCTION: 0x0069D050
void CScriptEvent::GrowEffectList(unsigned int count)
{
    if (!attachedPointers)
        attachedPointers = new ECBase::ECDynArray<void *>(0);

    if (attachedPointers)
    {
        const int oldCount = attachedPointers->Count();
        attachedPointers->resize(count);
        for (int i = oldCount; i < static_cast<int>(count); ++i)
            (*attachedPointers)[i] = 0;
    }
}

// From src/Scripting/0x0069D120_CScriptEvent_SetEffect.cpp
// FUNCTION: 0x0069D120
void CScriptEvent::SetEffect(unsigned int index, CGameEffect *effect)
{
    if (!attachedPointers)
        attachedPointers = new ECBase::ECDynArray<void *>(0);

    if (attachedPointers)
    {
        if (index >= attachedPointers->size())
            GrowEffectList(index + 1);

        // The first checked lookup accounts for the unused size calculation.
        (void)(*attachedPointers)[index];
        (*attachedPointers)[index] = effect;
    }
}
