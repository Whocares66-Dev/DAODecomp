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
#include "Gff4/File.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "Gff4/TypeWord.h"
#include <string>
#include <string.h>
#include <vector>

static __forceinline void AddFieldInline(Gff4::Template *t, unsigned int id, unsigned int v)
{
    t->AddField(id, Gff4::FieldType(v));
}

extern "C" void __cdecl _invalid_parameter_noinfo();

template __declspec(noinline) CScriptEvent::ResourceName *ECBase::ECDynArray<CScriptEvent::ResourceName>::GetOrDefault(
    unsigned int index);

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
int CScriptEvent::Equals(const void *other)
{
    const CScriptEvent *o = (const CScriptEvent *)other;
    if (type != o->type)
        return 0;
    if (creator != o->creator)
        return 0;
    if (target != o->target)
        return 0;
    return CDataArrays::Equals((const CDataArrays *)(other));
}

// From src/Scripting/0x0069BC60_CScriptEvent_WriteToResGFF.cpp
// FUNCTION: 0x0069BC60
int CScriptEvent::WriteToResGFF(void *resGff, unsigned int structId)
{
    CResGFF *r = (CResGFF *)resGff;
    r->WriteFieldINT((void *)structId, type, "EventType");
    r->WriteFieldDWORD((void *)structId, creator, "Creator");
    r->WriteFieldDWORD((void *)structId, target, "Target");
    unsigned int local[3] = {0, 0, 0};
    ((CDataArrays *)this)->WriteToSave(resGff, structId, local);
    return 1;
}

// FUNCTION: 0x0069BCD0
int CScriptEvent::ReadFromResGFF(void *resGff, unsigned int structId)
{
    CResGFF *res = static_cast<CResGFF *>(resGff);
    unsigned int local[3];
    int ok;
    type = res->ReadFieldINT(reinterpret_cast<unsigned int *>(structId), "EventType", &ok, 0);
    creator = res->ReadFieldDWORD(reinterpret_cast<void *>(structId), "Creator", &ok, 0xffffffff);
    target = res->ReadFieldDWORD(reinterpret_cast<void *>(structId), "Target", &ok, 0xffffffff);
    local[0] = 0;
    local[1] = 0;
    local[2] = 0;
    CDataArrays::ReadFromSave(res, structId, reinterpret_cast<Gff4::BlockRef *>(local));
    return 1;
}

// FUNCTION: 0x0069BD60 ECBase::ECDynArray<CScriptEvent::ResourceName>::GetOrDefault

// Returns the attached CGameEffect * at index (not an integer); kept as
// GetIntegerAt to match DAOAddressLibrary 0x0069bdb0 until renamed there.
// FUNCTION: 0x0069BDB0
CGameEffect *CScriptEvent::GetIntegerAt(unsigned int index)
{
    ECBase::ECDynArray<void *> *values = attachedPointers;
    if (values && index < values->Count())
        return *static_cast<CGameEffect **>(values->At(index));
    return 0;
}

static __forceinline unsigned int GetElementSize(unsigned int typeWord, Gff4::Block **block)
{
    return (*block)->file->GetTypeSizeFwd(Gff4::TypeWord(typeWord));
}

// From src/Resources/0x0069BDE0_Gff4_BlockRef_GetListElementString.cpp
// FUNCTION: 0x0069BDE0
ECBase::ECString Gff4::BlockRef::GetListElementString(int index)
{
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = GetElementSize(offset, &block);
        index = index * size + 4;
        return child->ReadStringChecked(index, TypeWord(offset));
    }
    return ECBase::ECString();
}

// FUNCTION: 0x0069BE50
void Gff4::BlockRef::SetListElementString(int index, void *str)
{
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        child->SetString(size * index + 4, static_cast<std::wstring *>(str));
    }
}

// FUNCTION: 0x0069BF70
void CScriptEvent::WriteToSave(void *handle)
{
    Gff4::BlockRef *block = static_cast<Gff4::BlockRef *>(handle);
    Gff4::BlockRef names;
    block->SetInt32(0x411e, &type);
    block->SetUInt32(0x411f, &creator);
    block->SetUInt32(0x4120, &target);
    block->SetStringById(0x4122, &ownScript);
    block->GetStructFieldRef(&names, 0x4123);
    if (names.block != 0 && resourceNames != 0)
    {
        ECBase::ECDynArray<ResourceName> *values = resourceNames;
        unsigned int count = values->InlineSize();
        names.ResizeList(count);
        unsigned int index = 0;
        if (count > 0)
        {
            do
            {
                ECBase::ECDynArray<ResourceName> *values = resourceNames;
                ResourceName *source;
                if (values->RawFirst() == 0 || index >= values->Count())
                {
                    source = &ECBase::ECDynArray<ResourceName>::s_default;
                }
                else
                {
                    source = static_cast<ResourceName *volatile &>(values->RawFirstRef()) + index;
                }
                names.SetListElementString(index, &ECBase::ECString(*source));
                ++index;
            } while (index < count);
        }
    }
    Gff4::BlockRef values = block->GetStructField(0x4121);
    CDataArrays::WriteToSave(0, 0, &values);
}

// FUNCTION: 0x0069C0F0
void *CScriptEvent::GetResource(unsigned int index)
{
    ECBase::ECDynArray<ResourceName> *names = resourceNames;
    if (names && names->RawFirst() && index < names->Count())
        return names->GetOrDefault(index);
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

// From src/Scripting/0x0069CCA0_CScriptEvent_DefineSaveStruct.cpp
// FUNCTION: 0x0069CCA0
unsigned int CScriptEvent::DefineSaveStruct(void *context)
{
    unsigned int r = CDataArrays::DefineSaveStruct(context);
    Gff4::Template local(0x31454353);
    AddFieldInline(&local, 0x411e, 5);
    AddFieldInline(&local, 0x411f, 4);
    AddFieldInline(&local, 0x4120, 4);
    AddFieldInline(&local, 0x4122, 0xe);
    AddFieldInline(&local, 0x4123, 0x8000000e);
    AddFieldInline(&local, 0x4121, r | 0x40000000);
    return ((Gff4::RootedFile *)context)->AddTemplate(&local);
}

// FUNCTION: 0x0069CDC0
int CScriptEvent::ReadFromSave(void *readerPtr)
{
    Gff4::BlockRef *reader = static_cast<Gff4::BlockRef *>(readerPtr);
    {
        unsigned int fallback = type;
        type = reader->GetRawDword(0x411e, &fallback);
    }
    creator = reader->GetRawDword(0x411f, &creator);
    target = reader->GetRawDword(0x4120, &target);
    ownScript = reader->GetStringById(0x4122, ownScript);

    Gff4::BlockRef list;
    reader->GetStructFieldRef(&list, 0x4123);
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
    Gff4::BlockRef data = reader->GetStructField(0x4121);
    CDataArrays::ReadFromSave(0, 0, &data);
    return 1;
}

// FUNCTION: 0x0069CF90
void CScriptEvent::ForScript_SetEventResource(unsigned int index, ECBase::ECString *value)
{
    if (resourceNames == 0)
        resourceNames = new ECBase::ECDynArray<ResourceName>(0);
    ECBase::ECDynArray<ResourceName> *names = resourceNames;
    if (names != 0)
    {
        if (index >= names->InlineSize())
            names->resize(index + 1);
        ResourceName *name = resourceNames->GetOrDefault(index);
        *name = *value;
    }
}

// From src/Scripting/0x006D9070_ClientScriptCommand_ADDABILITY.cpp

// FUNCTION: 0x0069D050
void CScriptEvent::GrowEffectList(unsigned int count)
{
    unsigned int oldCount = 0;
    if (!attachedPointers)
        attachedPointers = new ECBase::ECDynArray<void *>(0);

    ECBase::ECDynArray<void *> *effects = attachedPointers;
    if (effects)
    {
        if (effects->RawFirst())
            oldCount = effects->Count();
        effects->resize(count);
        for (; static_cast<int>(oldCount) < static_cast<int>(count); ++oldCount)
            (*attachedPointers)[oldCount] = 0;
    }
}

// From src/Scripting/0x0069D120_CScriptEvent_SetEffect.cpp
// FUNCTION: 0x0069D120
void CScriptEvent::SetEffect(unsigned int index, CGameEffect *effect)
{
    if (!attachedPointers)
        attachedPointers = new ECBase::ECDynArray<void *>(0);

    ECBase::ECDynArray<void *> *effects = attachedPointers;
    if (effects)
    {
        if (index >= effects->size())
            GrowEffectList(index + 1);

        // The first checked lookup accounts for the unused size calculation.
        (void)(*attachedPointers)[index];
        (*attachedPointers)[index] = effect;
    }
}
