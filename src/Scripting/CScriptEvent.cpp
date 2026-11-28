#include "CScriptEvent.h"
#include <string>
#include <vector>
#include "CDataArrays.h"
#include <string.h>
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "Gff4/BlockRef.h"
#include "CResGFF.h"
#include "ECBase/ECDynArray.h"

static __forceinline void AddFieldInline(Gff4::Template *t, unsigned int id, unsigned int v)
{
    t->AddField(id, Gff4::FieldType(v));
}

extern "C" void __cdecl _invalid_parameter_noinfo();

class CGameEffect;

template <> ECBase::ECString *ECBase::ECDynArray<ECBase::ECString>::GetOrDefault(unsigned int index);
template <> void std::vector<ECBase::ECString>::resize(size_type count);
template <> void std::vector<void *>::resize(size_type count);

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

// FUNCTION: 0x0069BDB0
unsigned int CScriptEvent::GetIntegerAt(unsigned int index)
{
    ECBase::ECDynArray<void *> *values = attachedPointers;
    if (values && index < values->Count())
        return reinterpret_cast<unsigned int>(*static_cast<void **>(values->At(index)));
    return 0;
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
        ECBase::ECDynArray<ECBase::ECString> *values = resourceNames;
        unsigned int count = values->InlineSize();
        names.ResizeList(count);
        unsigned int index = 0;
        if (count > 0)
        {
            do
            {
                ECBase::ECDynArray<ECBase::ECString> *values = resourceNames;
                ECBase::ECString *source;
                if (values->RawFirst() == 0 || index >= values->Count())
                {
                    source = &ECBase::ECDynArray<ECBase::ECString>::s_default;
                }
                else
                {
                    source = static_cast<ECBase::ECString *volatile &>(values->RawFirstRef()) + index;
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
    ECBase::ECDynArray<ECBase::ECString> *names = resourceNames;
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
            resourceNames = new ECBase::ECDynArray<ECBase::ECString>(0);
            resourceNames->resize(count);
            for (unsigned int index = 0; index < count; ++index)
                (*resourceNames)[index] = list.GetListElementString(index);
        }
    }
    Gff4::BlockRef data;
    reader->GetStructField(&data, 0x4121);
    CDataArrays::ReadFromSave(0, 0, &data);
    return 1;
}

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

// FUNCTION: 0x00702650
CScriptEvent &CScriptEvent::operator=(const CScriptEvent &source)
{
    CDataArrays::operator=(source);
    type = source.type;
    creator = source.creator;
    target = source.target;
    ownScript = source.ownScript;
    resourceNames = source.resourceNames;
    attachedPointers = source.attachedPointers;
    return *this;
}

// From src/Scripting/0x0069CB10_CScriptEvent_CScriptEvent_constCScriptEvent.cpp
// out of line in the exe (0x0069CAB0)
template <> std::vector<ECBase::ECString>::vector(const std::vector<ECBase::ECString> &other);

// FUNCTION: 0x0069CB10
CScriptEvent::CScriptEvent(const CScriptEvent &other)
    : CDataArrays(other), type(other.type), creator(other.creator), target(other.target)
{
    resourceNames = 0;
    attachedPointers = 0;
    if (other.resourceNames != 0)
    {
        resourceNames = static_cast<ECBase::ECDynArray<ECBase::ECString> *>(
            new std::vector<ECBase::ECString>(*other.resourceNames));
    }
    if (other.attachedPointers != 0)
    {
        attachedPointers = new ECBase::ECDynArray<void *>(*other.attachedPointers);
    }
}
