// The original translation unit of the object 0x00642BA0..0x00648B10 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ECBase/ECDynArray.h"

template <> inline __declspec(noinline) std::vector<unsigned>::size_type std::vector<unsigned>::size() const
{
    return this->_Myfirst == 0 ? 0 : (size_type)(this->_Mylast - this->_Myfirst);
}

#include "SaveGame.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Block.h"
#include "Gff4/Field.h"
#include "Gff4/File.h"
#include "Gff4/TemplateView.h"
#include "Gff4/FieldIds.h"
#include "CClientExoApp.h"
#include "CCParty.h"
#include "CCPlayer.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCModule.h"
#include "CCArea.h"
#include "CreatureProperty.h"
#include "Inventory.h"
#include "Money.h"
#include "Equipment.h"
#include "CCItem.h"
#include "ItemIteratorHandle.h"
#include "BuildVersion.h"
#include <time.h>
#include <string.h>

template <> __forceinline ECBase::PoolCharString::~basic_string()
{
    _Tidy(true);
}

template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() const throw()
{
    return this->value;
}

using ECBase::ECString;

using Gff4::BlockRef;

static __forceinline void SetStringById(Gff4::BlockRef &ref, unsigned int id, const ECBase::ECString &value)
{
    ref.SetStringById(id, const_cast<ECBase::ECString *>(&value));
}

static __forceinline void SetText(BlockRef &item, unsigned field, const ECString &value)
{
    item.SetStringById(field, const_cast<ECString *>(&value));
}

static __forceinline void SetInt32(Gff4::BlockRef &ref, unsigned int id, const int &value)
{
    ref.SetInt32(id, const_cast<int *>(&value));
}

static __forceinline void SetInt(BlockRef &item, unsigned field, int value)
{
    int v = value;
    item.SetInt32(field, &v);
}

static __forceinline void SetUInt(BlockRef &item, unsigned field, unsigned value)
{
    unsigned v = value;
    item.SetUInt32(field, &v);
}

static __forceinline BlockRef AppendEntry(BlockRef &list)
{
    BlockRef added, entry;
    list.AppendStructListElement(&added);
    list.GetStructListElement(&entry, list.GetListCount() - 1);
    return entry;
}

static __forceinline float PropertyValue(CreatureProperties &properties, unsigned id, bool current)
{
    float value;
    if (id < properties.size() && properties[id] != 0)
        value = current ? (*static_cast<CreatureProperty **>(properties.At(id)))->GetCurrent()
                        : (*static_cast<CreatureProperty **>(properties.At(id)))->GetTotal();
    else
        value = 0.0f;
    return value;
}

static __forceinline void SetUInt64(BlockRef &item, unsigned field, const unsigned __int64 &value)
{
    item.SetUInt64(field, const_cast<unsigned __int64 *>(&value));
}

static __forceinline SmartData::Attribute<Money *, SmartData::PointerMemberLookup> &GetMoneyAttribute(CCCreature *c)
{
    return c->inventory.Get()->money;
}

static __forceinline int GetMoneyTotal(Money *m)
{
    return m->total.Get();
}

static __forceinline void AdvanceItem(ItemIteratorHandle &it)
{
    if (it.handle)
        it.handle->Next();
}

static __forceinline bool IsStoredItem(CCItem *item, ECBase::ECDynArray<unsigned> &storedIds)
{
    for (unsigned i = 0; i < storedIds.size(); ++i)
    {
        unsigned id = item->CGameObject_data.Get();
        if (id == storedIds[i])
            return true;
    }
    return false;
}

#include "Gff4/RootedFile.h"
#include "ECBase/ECString.h"
#include "SaveLoadProxy.h"
#include "Gff4/StructReader.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include <new>
#include <vector>
#include "Gff4/Template.h"
#include "ECBase/ECList.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/FileAccess.h"
#include "CCObject.h"
#include "WorldDatabase.h"
#include "AIMaster.h"
#include "CAppearance.h"
#include "CClientOptions.h"
#include "CreatureAbilities.h"
#include "EC/WorldTimer.h"
#include "EngineServices.h"
#include "Journal.h"
#include "CreaturePropertySimple.h"
#include "CreaturePropertyAttribute.h"
#include "CreaturePropertyDepletable.h"
#include "CAIEvent.h"
#include "CCTrigger.h"
#include "CCTriggerTrap.h"
#include "CCTriggerAreaTransition.h"
#include "CCTriggerAudioReverb.h"
#include "CCTriggerAudioVolume.h"
#include "CCTriggerAudioMusicVolume.h"
#include <stdio.h>
#include <tinyxml.h>
#include "CRules.h"
#include "GdaStore.h"
#include "C2DASource.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "LockerUploadRequest.h"
#ifdef CreateFile
#undef CreateFile
#endif
#ifdef CreateMetaFile
#undef CreateMetaFile
#endif

namespace
{
enum SaveKind
{
    ManualSave = 0,
    AutoSave = 1,
    QuickSave = 2,
    PostCampaignSave = 3,
};

} // namespace

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

namespace ECFileAccess
{
bool __cdecl CreateDirectory(const ECBase::ECString &path, bool recursive);

bool __cdecl FindFiles(const ECBase::ECString &path, const ECBase::ECString &pattern,
                       ECBase::ECList<DirectoryEntry> &files, bool sort);

} // namespace ECFileAccess

extern CClientOptions *g_ClientOptions;

extern CRules *g_rules;

extern ECBase::ECString g_emptyString;

extern unsigned int g_scriptVarTemplateSVI1;

extern unsigned int g_scriptVarTemplateSVF1;

extern unsigned int g_scriptVarTemplateSVS1;

extern unsigned int g_scriptVarTemplateSVO1;

extern unsigned int g_scriptVarTemplateSVR1;

// the cursor of ECList::front is built by a call (0x005389F0)
template __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair();

extern "C" __int64 __cdecl _time64(__int64 *timer);

static __forceinline void AddMetaField(Gff4::Template &t, unsigned id, unsigned k)
{
    t.AddField(id, k);
}

static __forceinline void AddFieldInline(Gff4::Template &tmpl, unsigned int id, unsigned int value)
{
    tmpl.AddField(id, Gff4::FieldType(value));
}

static __forceinline void Field(Gff4::Template &t, unsigned int id)
{
    t.AddField(id, Gff4::FieldType(0xe));
}

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : lastWriteTime(0), fileSize(0), isDirectory(false)
{
}

template <> ECFileAccess::DirectoryEntry &ECBase::ECList<ECFileAccess::DirectoryEntry>::front();

template __declspec(noinline) void std::list<ECFileAccess::DirectoryEntry>::clear();

namespace Gff4
{
unsigned int __cdecl DefineModuleStruct(RootedFile *file);

unsigned int __cdecl DefinePlayerStruct(void *builder);

} // namespace Gff4

#include "CreatureProperties.h"
#include <intrin.h>
#include "ECBase/ECDynArrayOps.h"

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<unsigned short> &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase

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

#include "TintBlock.h"
#include "Gff4/TypeWord.h"
#include "LocString.h"
#include "Quaternion.h"
#include <xmmintrin.h>

static __forceinline unsigned int GetFieldOffset(const Gff4::Field *field)
{
    return field->offset;
}

static __forceinline unsigned int GetFieldOffset(const volatile Gff4::Field *field)
{
    return field->offset;
}

static __forceinline Gff4::Field *Find(Gff4::BlockRef *ref, Gff4::TemplateView *out, unsigned int id)
{
    Gff4::File *file = ref->block->file;
    return file->GetTemplateViewRef(out, ref->offset)->FindFieldById(id);
}

static __forceinline unsigned int AddOffset(unsigned int a, unsigned int b)
{
    return a + b;
}

static __forceinline Gff4::File *PrepareListLayout(Gff4::Block *block, unsigned int &size, unsigned int &padding,
                                                   unsigned int &alignment)
{
    Gff4::File *file = block->file;
    alignment = padding = size = 0;
    return file;
}

static __forceinline void SetStructListRef(Gff4::BlockRef *result, Gff4::Block *block, unsigned int offset,
                                           unsigned int type)
{
    result->blockOffset = offset;
    result->block = block;
    result->offset = type;
}

#include "CBWCBlowFish/Block.h"
#include "Data/StructAccessor.h"
#include "Map.h"
#include "ECMemory/Pools.h"
#include "dao_vc8_intrin.h"
#include <stdlib.h>
#include <wchar.h>

void Gff4::FileHeader::SetFileTypeAndVersion(int type, int version)
{
    fileType = static_cast<unsigned int>(type);
    fileVersion = static_cast<unsigned int>(version);
}

// GFF4 primitive field type codes (low 16 bits of a type word).

namespace
{
enum FieldTypeCode
{
    kFieldTypeString = 14
};

} // namespace

namespace Data
{
float __cdecl ReadFloatAtOffset(void *buffer, unsigned int offset);

}

namespace Gff4
{
ECBase::ECString __cdecl ReadChildString(void *block, unsigned int offset);

void *__cdecl CopyFloatVector4At(void *out, void *data, int offset);

void *__cdecl CopyVector3(void *out, void *block, unsigned int offset);

unsigned int __cdecl ReadUint32(void *block, unsigned int offset);

} // namespace Gff4

template __declspec(noinline) Map<unsigned int, Gff4::Block *>::Map(Gff4::Block *); // 0x004DC000

#include <windows.h>
#include "AcquireItemMessage.h"
#include "CCPlaceable.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

__forceinline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<CCPlaceable, AcquireItemMessage, &CCPlaceable::HandleMessage>
    AcquireItemHandler;

template <> inline AcquireItemHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (CCPlaceable::*)(const AcquireItemMessage &)>(&CCPlaceable::HandleMessage));
}

// FUNCTION: 0x00642BA0
SaveGame::SaveGame() : unk0(0), unk4(0), fileBuffer(0), fileSize(0), saveFile(0), metaFile(0)
{
}

// FUNCTION: 0x00642BD0
bool SaveGame::IsFileValid()
{
    if (saveFile != 0)
    {
        return saveFile->IsRootBlockValid();
    }
    return true;
}

// From src/Save/0x00642BE0_SaveGame_PlayersFolder.cpp
// FUNCTION: 0x00642BE0
ECBase::ECString __cdecl SaveGame::PlayersFolder()
{
    return ECBase::ECString(ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"PLAYERS")));
}

// From src/Save/0x00642C70_SaveGame_SlotPrefix.cpp
// FUNCTION: 0x00642C70
ECBase::ECString __cdecl SaveGame::SlotPrefix(int kind)
{
    switch (kind)
    {
    case ManualSave:
        return ECBase::ECString(L"Slot_");
    case AutoSave:
        return ECBase::ECString(L"AutoSave_");
    case QuickSave:
        return ECBase::ECString(L"QuickSave_");
    case PostCampaignSave:
        return ECBase::ECString(L"PostCampaign_");
    default:
        return ECBase::ECString(L"");
    }
}

// From src/Resources/0x00642D10_Gff4_BlockRef_ResolveStruct.cpp
// FUNCTION: 0x00642D10
Gff4::Handle *Gff4::BlockRef::ResolveStruct(Gff4::Handle *out)
{
    unsigned int tmp;
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset + 4, &child))
    {
        unsigned int *p = ReadDword(&tmp);
        unsigned char w = (unsigned char)(*p >> 30);
        if (w & 1)
        {
            unsigned int *q = ReadDword(&tmp);
            *q &= 0xbfffffff;
            unsigned int word = *q;
            out->blockOffset = 0;
            out->block = child;
            out->typeWord.value = word;
            return out;
        }
    }
    out->block = 0;
    out->typeWord = 0;
    out->blockOffset = 0;
    return out;
}

// From src/Resources/0x00642D90_Gff4_BlockRef_AllocateReferenced.cpp
// FUNCTION: 0x00642D90
void Gff4::BlockRef::AllocateReferenced()
{
    void *p = block->file->NewBlockFwd(TypeWord(offset), 0, 0);
    block->SetChild(blockOffset, p);
}

// From src/Resources/0x00642DC0_Gff4_BlockRef_IsReferenceNull.cpp
// FUNCTION: 0x00642DC0
bool Gff4::BlockRef::IsReferenceNull()
{
    Gff4::Block *local = 0;
    bool r = block->FindChild(blockOffset, &local);
    return !r;
}

// FUNCTION: 0x00642DF0
void Gff4::Block::WriteUInt64(unsigned int offset, unsigned long long *value)
{
    *(unsigned long long *)((unsigned char *)this->data + offset) = *value;
}

// From src/Resources/0x00642E10_Gff4_BlockRef_GetTypeWord.cpp
// FUNCTION: 0x00642E10
int *Gff4::BlockRef::GetTypeWord(int *out)
{
    *out = offset;
    return out;
}

// FUNCTION: 0x00642E20 ECBase::ECDynArray<CreatureProperty*>::At
template void *ECBase::ECDynArray<CreatureProperty *>::At(unsigned int n);

// From src/Save/0x00642E50_SaveGame_SaveGame.cpp
// FUNCTION: 0x00642E50
SaveGame::~SaveGame()
{
    Gff4::RootedFile *f = saveFile;
    if (f != 0)
    {
        f->Gff4::RootedFile::~RootedFile();
        ::operator delete(f);
        saveFile = 0;
    }
    Gff4::RootedFile *m = metaFile;
    if (m != 0)
    {
        m->Gff4::RootedFile::~RootedFile();
        ::operator delete(m);
        metaFile = 0;
    }
    unsigned char *b = fileBuffer;
    if (b != 0)
    {
        ::operator delete(b);
        fileBuffer = 0;
    }
}

// From src/Save/0x00642EF0_SaveGame_GetCampaignStruct.cpp
// FUNCTION: 0x00642EF0
void SaveGame::GetCampaignStruct(void *outHandle)
{
    if (saveFile != 0)
    {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.block != 0)
        {
            Gff4::BlockRef s = root.GetStructField(Gff4::FieldId::SavegameCampaign);
            if (s.block != 0)
            {
                *(Gff4::BlockRef *)outHandle = s;
                return;
            }
        }
    }
    Gff4::BlockRef *out = (Gff4::BlockRef *)outHandle;
    out->block = 0;
    out->blockOffset = 0;
    out->offset = 0;
}

// From src/Save/0x00642F60_SaveGame_GetPartyListStruct.cpp
// FUNCTION: 0x00642F60
void SaveGame::GetPartyListStruct(void *outHandle)
{
    if (saveFile != 0)
    {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.block != 0)
        {
            Gff4::BlockRef party = root.GetStructField(Gff4::FieldId::SavegamePartyList);
            if (party.block != 0)
            {
                *(Gff4::BlockRef *)outHandle = party;
                return;
            }
        }
    }
    *(int *)outHandle = 0;
    *((int *)outHandle + 1) = 0;
    *((int *)outHandle + 2) = 0;
}

// From src/Save/0x00642FD0_SaveGame_GetPlayerCharStruct.cpp
// FUNCTION: 0x00642FD0
void SaveGame::GetPlayerCharStruct(void *outHandle)
{
    if (saveFile != 0)
    {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.block != 0)
        {
            Gff4::BlockRef r = root.GetStructField(Gff4::FieldId::SavegamePlayerchar);
            if (r.block != 0)
            {
                *(Gff4::BlockRef *)outHandle = r;
                return;
            }
        }
    }
    *(int *)outHandle = 0;
    *((int *)outHandle + 1) = 0;
    *((int *)outHandle + 2) = 0;
}

// From src/Save/0x00643040_SaveGame_GetGameStateStruct.cpp
// FUNCTION: 0x00643040
void SaveGame::GetGameStateStruct(void *outHandle)
{
    if (saveFile != 0)
    {
        Gff4::BlockRef r = saveFile->GetRootRef();
        if (r.block != 0)
        {
            Gff4::BlockRef s = r.GetStructField(Gff4::FieldId::SavegameGameState);
            if (s.block != 0)
            {
                *(Gff4::BlockRef *)outHandle = s;
                return;
            }
        }
    }
    *(int *)outHandle = 0;
    *((int *)outHandle + 1) = 0;
    *((int *)outHandle + 2) = 0;
}

// From src/Save/0x006430B0_SaveGame_GetVersionStruct.cpp
// FUNCTION: 0x006430B0
Gff4::BlockRef *SaveGame::GetVersionStruct(void *outHandle)
{
    if (saveFile != 0)
    {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.block != 0)
        {
            Gff4::BlockRef v = root.GetStructField(Gff4::FieldId::SavegameVersion);
            if (v.block != 0)
            {
                *(Gff4::BlockRef *)outHandle = v;
                return (Gff4::BlockRef *)outHandle;
            }
        }
    }
    *(int *)outHandle = 0;
    *((int *)outHandle + 1) = 0;
    *((int *)outHandle + 2) = 0;
    return (Gff4::BlockRef *)outHandle;
}

// From src/Save/0x00643120_SaveGame_GetMetaRootStruct.cpp
// FUNCTION: 0x00643120
void SaveGame::GetMetaRootStruct(void *outHandle)
{
    if (metaFile != 0)
    {
        Gff4::BlockRef r = metaFile->GetRootRef();
        if (r.block != 0)
        {
            *(Gff4::BlockRef *)outHandle = r;
            return;
        }
    }
    *(int *)outHandle = 0;
    *((int *)outHandle + 1) = 0;
    *((int *)outHandle + 2) = 0;
}

// From src/Save/0x00643180_SaveGame_GetRootStruct.cpp
// FUNCTION: 0x00643180
Gff4::BlockRef SaveGame::GetRootStruct()
{
    if (saveFile != 0)
    {
        return saveFile->GetRootRef();
    }
    return Gff4::BlockRef(0, 0, 0);
}

// From src/Save/0x006431B0_SaveGame_GetStorySoFarStruct.cpp
// FUNCTION: 0x006431B0
void SaveGame::GetStorySoFarStruct(void *outHandle)
{
    if (saveFile != 0)
    {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.block != 0)
        {
            Gff4::BlockRef story = root.GetStructField(Gff4::FieldId::SavegameStorySoFar);
            if (story.block != 0)
            {
                unsigned int *o = (unsigned int *)outHandle;
                o[0] = (unsigned int)story.block;
                o[1] = story.blockOffset;
                o[2] = story.offset;
                return;
            }
        }
    }
    unsigned int *o = (unsigned int *)outHandle;
    o[0] = 0;
    o[1] = 0;
    o[2] = 0;
}

// FUNCTION: 0x00643220
Gff4::Handle Gff4::BlockRef::ResolveReference()
{
    Gff4::Block *child = 0;
    Gff4::Handle r;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned char bit;
        {
            int type;
            bit = static_cast<unsigned char>(static_cast<unsigned int>(*GetTypeWord(&type)) >> 30);
        }
        if (bit & 1)
        {
            int type;
            unsigned int *tw = reinterpret_cast<unsigned int *>(GetTypeWord(&type));
            *tw = *tw & 0xbfffffff;
            unsigned int v = *tw;
            r.blockOffset = 0;
            r.block = child;
            r.typeWord = v;
            return r;
        }
    }
    r.block = 0;
    r.typeWord = 0;
    r.blockOffset = 0;
    return r;
}

// FUNCTION: 0x006432A0
void Gff4::BlockRef::SetWideString(int fieldId, void *text)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (neg)
            return;
        bool f29 = ((t >> 29) & 1) != 0;
        if (f29)
            return;
        bool f30 = ((t >> 30) & 1) != 0;
        if (f30)
            return;
        if ((t & 0xffff) == 0xe)
        {
            block->SetStringPtr(GetFieldOffset(field) + blockOffset, static_cast<wchar_t **>(text));
        }
    }
}

// FUNCTION: 0x00643310
Gff4::Handle Gff4::BlockRef::GetReferenceField(unsigned int fieldId)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field)
    {
        Gff4::TypeWord tw = field->typeWord;
        unsigned char ref = (unsigned char)((tw.value >> 29) & 1);
        if (ref)
        {
            tw.value &= 0xdfffffff;
            return Gff4::Handle(block, GetFieldOffset(field) + blockOffset, tw);
        }
    }
    return Gff4::Handle(0);
}

// From src/Resources/0x00643390_Gff4_BlockRef_SetUInt64.cpp
// FUNCTION: 0x00643390
void Gff4::BlockRef::SetUInt64(unsigned int fieldId, unsigned long long *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (neg)
            return;
        bool f29 = ((t >> 29) & 1) != 0;
        if (f29)
            return;
        bool f30 = ((t >> 30) & 1) != 0;
        if (f30)
            return;
        if ((t & 0xffff) != 6)
            return;
        block->WriteUInt64(GetFieldOffset(field) + blockOffset, value);
    }
}

// FUNCTION: 0x00643400
unsigned long long Gff4::Block::ReadUInt64(void *file, int offset)
{
    Gff4::Block *block = (Gff4::Block *)file;
    return *(unsigned long long *)((unsigned char *)block->data + offset);
}

// FUNCTION: 0x00643420
Gff4::BlockRef SaveGame::GetPlayerCharCharStruct()
{
    if (saveFile != 0)
    {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.block != 0)
        {
            Gff4::BlockRef r = root.GetStructField(Gff4::FieldId::SavegamePlayerchar);
            if (r.block != 0)
            {
                Gff4::Handle ref = r.GetReferenceField(Gff4::FieldId::SavegamePlayerCharChar);
                Gff4::BlockRef h;
                if (ref.block != 0)
                {
                    if (reinterpret_cast<Gff4::BlockRef *>(&ref)->IsReferenceNull())
                    {
                        goto fail;
                    }
                    h = *reinterpret_cast<const Gff4::BlockRef *>(
                        &reinterpret_cast<Gff4::BlockRef *>(&ref)->ResolveReference());
                }
                else
                {
                    h = r.GetStructField(Gff4::FieldId::SavegamePlayerCharChar);
                }
                if (h.block == 0)
                {
                    goto fail;
                }
                return h;
            }
        }
    }
fail:
    return Gff4::BlockRef(0, 0, Gff4::TypeWord(0));
}

// From src/Save/0x006434F0_SaveGame_StampVersion.cpp
// FUNCTION: 0x006434F0
void SaveGame::StampVersion()
{
    int local_c[3];
    int local_10;
    unsigned char local_11;

    GetVersionStruct(local_c);
    if (local_c[0] != 0)
    {
        int v = EngineServices::GetBuildVersion();
        local_10 = reinterpret_cast<BuildVersion *>(v)->GetBuildNumber();
        ((Gff4::BlockRef *)local_c)->SetInt32(Gff4::FieldId::SavegameBuildNumber, &local_10);
        local_10 = 1;
        ((Gff4::BlockRef *)local_c)->SetInt32(Gff4::FieldId::SavegameSaveVersionInternal, &local_10);
        bool bVar1 = ((Gff4::BlockRef *)local_c)->HasField(Gff4::FieldId::SavegameCheatUsed);
        if (bVar1)
        {
            local_11 = 0;
            ((Gff4::BlockRef *)local_c)->SetUInt8(Gff4::FieldId::SavegameCheatUsed, &local_11);
        }
    }
}

// FUNCTION: 0x00643570
void __fastcall SaveGame::ForScript_SetCheatUsedFlag(SaveGame *save)
{
    unsigned char flag;
    Gff4::BlockRef ref;
    save->GetVersionStruct(&ref);
    if (ref.block != 0)
    {
        int v = EngineServices::GetBuildVersion();
        reinterpret_cast<BuildVersion *>(v)->GetBuildNumber();
        if (ref.HasField(Gff4::FieldId::SavegameCheatUsed))
        {
            flag = 1;
            ref.SetUInt8(Gff4::FieldId::SavegameCheatUsed, &flag);
        }
    }
}

// From src/Game/0x006435C0_CreatureProperties_GetTotal.cpp
// FUNCTION: 0x006435C0
float CreatureProperties::GetTotal(unsigned int id)
{
    if (id < 1000 && id < size() && *GetOrDefault(id))
    {
        return (*GetProperty(id))->GetTotal();
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.size() &&
             *((CreatureProperties *)&heroicProperties)->GetProperty(id - 1000))
    {
        return (*((CreatureProperties *)&heroicProperties)->GetProperty(id - 1000))->GetTotal();
    }
    else if (id >= 2000 && id - 2000 < s_partyProperties.size() && *s_partyProperties.GetOrDefault(id - 2000))
    {
        return (*((CreatureProperties *)&s_partyProperties)->GetProperty(id - 2000))->GetTotal();
    }
    return 0.0f;
}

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

// FUNCTION: 0x00643980
unsigned long long Gff4::Block::ReadUInt64Checked(unsigned int offset, TypeWord typeWord)
{
    if (offset + 8 <= this->size)
    {
        return Gff4::Block::ReadUInt64(this, offset);
    }
    return 0;
}

// FUNCTION: 0x006439A0
Gff4::BlockRef SaveGame::GetAreaStruct(const ECBase::ECString &areaName, bool create)
{
    const unsigned int areaListField = 0x3e81;
    const unsigned int areaNameField = 1;
    Gff4::BlockRef out;

    if (!saveFile)
        goto missing;

    {
        struct __declspec(align(8)) AreaReferences
        {
            union {
                const wchar_t *defaultName;
                struct
                {
                    Gff4::Block *block;
                    unsigned int offset;
                } created;
            };
            struct
            {
                Gff4::Block *block;
                unsigned int offset;
            } element;
            Gff4::BlockRef genericList;
            Gff4::BlockRef structList;
            Gff4::BlockRef area;
            Gff4::BlockRef root;
            Gff4::Handle resolved;
            Gff4::Handle result;

            __forceinline AreaReferences(Gff4::RootedFile *file) : root(file->GetRootRef())
            {
            }
        } refs(saveFile);

        if (!refs.root.block)
            goto missing;
        refs.root.GetGenericListField(&refs.genericList, areaListField);
        refs.root.GetStructListField(&refs.structList, areaListField);
        if (!refs.genericList.block && !refs.structList.block)
            goto missing;

        unsigned int count = 0;
        if (refs.genericList.block)
            count = refs.genericList.GetListCount();
        else if (refs.structList.block)
            count = refs.structList.GetListCount();

        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::Handle *handle;
            if (refs.genericList.block)
            {
                refs.genericList.GetGenericListElement(&refs.element, i);
                if (!refs.element.block)
                    continue;
                handle = reinterpret_cast<Gff4::BlockRef *>(&refs.element)->ResolveStruct(&refs.resolved);
                refs.area.offset = handle->typeWord;
            }
            else if (refs.structList.block)
            {
                handle = static_cast<Gff4::Handle *>(refs.structList.GetStructListElement(&refs.result, i));
                refs.area.offset = handle->typeWord;
            }
            else
                continue;

            Gff4::Block *block = handle->block;
            unsigned int blockOffset = handle->blockOffset;
            refs.area.blockOffset = blockOffset;
            refs.area.block = block;
            if (block)
            {
                refs.defaultName = 0;
                const wchar_t *savedName = refs.area.GetWideStringPointer(areaNameField, refs.defaultName);
                if (const_cast<ECBase::ECString &>(areaName) == savedName)
                {
                    if (create)
                    {
                        if (refs.genericList.block)
                            refs.genericList.RemoveListElement(i);
                        else if (refs.structList.block)
                            refs.structList.RemoveListElement(i);
                        break;
                    }
                    out.block = block;
                    out.blockOffset = blockOffset;
                    out.offset = refs.area.offset;
                    return out;
                }
            }
        }

        if (create)
        {
            Gff4::Handle *handle;
            unsigned int typeWord;
            if (refs.genericList.block)
            {
                unsigned int index = refs.genericList.GetListCount();
                refs.genericList.ResizeList(index + 1);
                refs.genericList.GetGenericListElement(&refs.created, index);
                if (!refs.created.block)
                    goto missing;
                reinterpret_cast<Gff4::BlockRef *>(&refs.created)
                    ->NewStructBlock(reinterpret_cast<unsigned int>(s_areaTemplate));
                handle = reinterpret_cast<Gff4::BlockRef *>(&refs.created)->ResolveStruct(&refs.result);
                typeWord = handle->typeWord;
            }
            else if (refs.structList.block)
            {
                handle = static_cast<Gff4::Handle *>(refs.structList.AppendStructListElement(&refs.result));
                typeWord = handle->typeWord;
            }
            else
                goto missing;

            Gff4::Block *block = handle->block;
            unsigned int blockOffset = handle->blockOffset;
            refs.area.offset = typeWord;
            refs.area.blockOffset = blockOffset;
            refs.area.block = block;
            if (block)
            {
                const wchar_t *name = areaName.c_str();
                refs.area.SetWideString(areaNameField, &name);
                out.block = block;
                out.blockOffset = blockOffset;
                out.offset = typeWord;
                return out;
            }
        }
    }
missing:
    out.block = 0;
    out.blockOffset = 0;
    memset(&out.offset, 0, 4);
    return out;
}

// From src/Scripting/0x00643BF0_SaveGame_ForScript_LogStoryEvent.cpp
// FUNCTION: 0x00643BF0
void SaveGame::ForScript_LogStoryEvent(unsigned int a, void *b)
{
    unsigned long long t;
    Gff4::BlockRef handle;
    GetStorySoFarStruct(&handle);
    if (handle.block != 0)
    {
        Gff4::BlockRef list;
        handle.GetStructListField(&list, Gff4::FieldId::SavegameStorySoFarEventList);
        if (list.block != 0)
        {
            Gff4::BlockRef stamp;
            list.AppendStructListElement(&stamp);
            Gff4::BlockRef entry;
            list.GetStructListElement(&entry, list.GetListCount() - 1);
            if (entry.block != 0)
            {
                stamp.block = 0;
                stamp.blockOffset = 0;
                ((unsigned int *)&t)[0] = 0;
                _time64((__int64 *)&stamp);
                CClientExoApp *app = g_clientExoApp;
                if (app != 0 && app->player != 0)
                {
                    *(unsigned int *)&t = app->player->ForScript_GetPlayTime();
                }
                entry.SetUInt32(Gff4::FieldId::SavegameStorySoFarEventID, &a);
                entry.SetUInt32(Gff4::FieldId::SavegameStorySoFarGameTime, &t);
                t = *(unsigned long long *)&stamp;
                entry.SetUInt64(Gff4::FieldId::SavegameStorySoFarUTC, &t);
                entry.SetStringById(Gff4::FieldId::SavegameStorySoFarScreenshot, b);
            }
        }
    }
}

// From src/Save/0x00643D00_SaveGame_CharacterSavesFolder.cpp
// FUNCTION: 0x00643D00
ECBase::ECString __cdecl SaveGame::CharacterSavesFolder(const ECBase::ECString *characterFolder)
{
    const ECBase::ECString *folder = characterFolder;
    ECBase::ECString result;
    ECBase::ECString::Format(
        &result, L"%ls%ls\\Saves",
        ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"PLAYERS")).c_str(), folder->c_str());
    return result;
}

// FUNCTION: 0x00643DD0
ECBase::ECString __cdecl SaveGame::SlotFolder(const ECBase::ECString &character, int slot, int kind)
{
    ECBase::ECString result;
    ECBase::ECString::Format(
        &result, L"%ls%ls\\Saves\\%ls%d",
        ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"PLAYERS")).c_str(),
        character.c_str(), SlotPrefix(kind).c_str(), slot);
    return result;
}

// From src/Resources/0x00643ED0_Gff4_BlockRef_GetUInt64.cpp
// FUNCTION: 0x00643ED0
unsigned long long Gff4::BlockRef::GetUInt64(int fieldId, unsigned long long *defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *f = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (f != 0)
    {
        unsigned int t = f->typeWord;
        return block->ReadUInt64Checked(
            AddOffset(*(volatile int *)&blockOffset, GetFieldOffset(static_cast<volatile Gff4::Field *>(f))),
            TypeWord(t));
    }
    return *defaultValue;
}

// folded in the exe with Stub::SetDword_0x8 (0x0041CD70)
__declspec(noinline) void Gff4::FileHeader::SetPlatform(int value)
{
    platform = value;
}

static __forceinline CCCreature *GetHeroCreature(CClientExoApp *app)
{
    return app->GetCreatureById(app->GetParty()->GetHero());
}

static __forceinline unsigned int GetDword(Gff4::BlockRef &r, unsigned int id, unsigned int def)
{
    return r.GetRawDword(id, &def);
}

static __forceinline void WriteAbilityList(Gff4::BlockRef &record, unsigned int field, TiXmlElement *data,
                                           const char *listName, const char *entryName)
{
    Gff4::BlockRef abilities;
    record.GetStructFieldRef(&abilities, field);
    if (abilities.block && abilities.GetListCount() > 0)
    {
        TiXmlElement *list = new TiXmlElement(listName);
        data->LinkEndChild(list);
        for (unsigned int i = 0; i < abilities.GetListCount(); ++i)
        {
            TiXmlElement *entry = new TiXmlElement(entryName);
            entry->SetAttribute("ID", abilities.GetListElementDword(i));
            list->LinkEndChild(entry);
        }
    }
}

// FUNCTION: 0x00643F30
void SaveGame::ExportStorySoFar(int slot, int kind)
{
    if (g_ClientOptions && !g_ClientOptions->autoUploadProfile.Get())
        return;
    Gff4::BlockRef story;
    GetStorySoFarStruct(&story);
    if (!story.block)
        return;
    ECBase::ECString folder = SlotFolder(characterFolderName, slot, kind);
    SaveGame *save = g_clientExoApp->saveGame;
    ECBase::ECString fileName = save->characterFolderName + L"_Story.xml";
    ECBase::ECString fullPath = folder + L"\\" + fileName;
    TiXmlDocument doc(fullPath.ToUtf8().c_str());
    TiXmlDeclaration *declaration = new TiXmlDeclaration("1.0", "UTF-8", "");
    TiXmlElement *root = new TiXmlElement("Story");
    doc.LinkEndChild(declaration);
    doc.LinkEndChild(root);
    root->SetAttribute("Version", "1.1");
    TiXmlElement *eventList = new TiXmlElement("EventList");
    root->LinkEndChild(eventList);
    int heroLevel = 0;
    if (g_clientExoApp != 0 && g_clientExoApp->GetParty() != 0 && g_clientExoApp->GetModule() != 0)
    {
        CCCreature *hero = GetHeroCreature(g_clientExoApp);
        if (hero != 0)
        {
            heroLevel = hero->GetLevel();
            root->SetAttribute("Name", static_cast<ECBase::ECString *>(hero->GetNameText())->ToUtf8().c_str());
        }
        if (g_clientExoApp->GetModule() != 0)
        {
            root->SetAttribute("Module", g_clientExoApp->GetModule()->ForScript_GetName().ToUtf8().c_str());
        }
    }
    Gff4::BlockRef record;
    Gff4::BlockRef events;
    story.GetStructListField(&events, 0x424a);
    if (events.block != 0)
    {
        for (unsigned int i = 0; i < events.GetListCount(); ++i)
        {
            events.GetStructListElement(&record, i);
            if (!record.block)
                continue;
            ECBase::ECString utc;
            int id = GetDword(record, 0x424b, 0u);
            int playTime = GetDword(record, 0x424c, 0u);
            unsigned long long timestamp = record.GetUInt64(0x424d, (unsigned long long *)&(const unsigned int &)0u);
            ECBase::ECString screenshot =
                record.GetStringById(0x424e, reinterpret_cast<const ECBase::ECString &>((const int &)0));
            ECBase::ECString::Format(&utc, L"%ld", timestamp);
            TiXmlElement *event = new TiXmlElement("e");
            event->SetAttribute("ID", id);
            event->SetAttribute("t", playTime);
            event->SetAttribute("utc", utc.ToUtf8().c_str());
            if (!screenshot.empty())
            {
                event->SetAttribute("ss", screenshot.ToUtf8().c_str());
            }
            eventList->LinkEndChild(event);
        }
    }
    Gff4::BlockRef levels;
    story.GetStructListField(&levels, 0x424f);
    if (levels.block != 0)
    {
        for (unsigned int i = 0; i < levels.GetListCount(); ++i)
        {
            levels.GetStructListElement(&record, i);
            if (!record.block)
                continue;
            ECBase::ECString utc;
            int id = GetDword(record, 0x424b, 0u);
            int playTime = GetDword(record, 0x424c, 0u);
            unsigned long long timestamp = record.GetUInt64(0x424d, (unsigned long long *)&(const unsigned int &)0u);
            ECBase::ECString::Format(&utc, L"%ld", timestamp);
            TiXmlElement *event = new TiXmlElement("e");
            event->SetAttribute("ID", id);
            event->SetAttribute("t", playTime);
            event->SetAttribute("utc", utc.ToUtf8().c_str());
            event->SetAttribute("L", heroLevel);
            TiXmlElement *data = new TiXmlElement("LevelData");
            ECBase::ECString area =
                record.GetStringById(0x4250, reinterpret_cast<const ECBase::ECString &>((const int &)0));
            int level = GetDword(record, 0x4251, 0u);
            int money = GetDword(record, 0x4252, 0u);
            int currentHealth = GetDword(record, 0x4253, 0u);
            int maxHealth = GetDword(record, 0x4254, 0u);
            int currentStamina = GetDword(record, 0x4255, 0u);
            int maxStamina = GetDword(record, 0x4256, 0u);
            int xp = GetDword(record, 0x4257, 0u);
            data->SetAttribute("Area", area.ToUtf8().c_str());
            data->SetAttribute("Money", money);
            data->SetAttribute("CurrentHealth", currentHealth);
            data->SetAttribute("MaxHealth", maxHealth);
            data->SetAttribute("CurrentStamina", currentStamina);
            data->SetAttribute("MaxStamina", maxStamina);
            data->SetAttribute("Level", level);
            data->SetAttribute("XP", xp);
            WriteAbilityList(record, 0x4258, data, "SpellList", "Sp");
            WriteAbilityList(record, 0x4259, data, "TalentList", "Tal");
            WriteAbilityList(record, 0x425a, data, "SkillList", "Sk");
            Gff4::BlockRef statEntry;
            Gff4::BlockRef itemEntry;
            Gff4::BlockRef stats;
            record.GetStructListField(&stats, 0x425b);
            if (stats.block != 0 && stats.GetListCount() > 0)
            {
                int statRows[6] = {1, 2, 3, 4, 5, 6};
                TiXmlElement *list = new TiXmlElement("StatList");
                data->LinkEndChild(list);
                for (unsigned int j = 0; j < 6; ++j)
                {
                    stats.GetStructListElement(&statEntry, j);
                    if (statEntry.block != 0)
                    {
                        ECBase::ECString name;
                        g_rules->gdaStore->FindTable(0x62)->GetStringByRowId(statRows[j], 0x1f872a59, &name);
                        TiXmlElement *statElement = new TiXmlElement(name.ToUtf8().c_str());
                        statElement->SetAttribute("Base", GetDword(statEntry, 0x425c, 0u));
                        statElement->SetAttribute("Modifier", GetDword(statEntry, 0x425d, 0u));
                        list->LinkEndChild(statElement);
                    }
                }
            }
            Gff4::BlockRef items;
            record.GetStructListField(&items, 0x425e);
            if (items.block != 0 && items.GetListCount() > 0)
            {
                TiXmlElement *equipped = new TiXmlElement("EquippedItems");
                data->LinkEndChild(equipped);
                for (unsigned int j = 0; j < items.GetListCount(); ++j)
                {
                    items.GetStructListElement(&itemEntry, j);
                    if (itemEntry.block != 0)
                    {
                        TiXmlElement *slotEl = new TiXmlElement("Slot");
                        slotEl->SetAttribute("Index", GetDword(itemEntry, 0x425f, 0u));
                        slotEl->SetAttribute(
                            "ResRef",
                            itemEntry.GetStringById(0x4260, reinterpret_cast<const ECBase::ECString &>((const int &)0))
                                .ToUtf8()
                                .c_str());
                        slotEl->SetAttribute("StackSize", GetDword(itemEntry, 0x4261, 0u));
                        equipped->LinkEndChild(slotEl);
                        Gff4::BlockRef props;
                        itemEntry.GetStructListField(&props, 0x4264);
                        if (props.block != 0 && props.GetListCount() > 0)
                        {
                            TiXmlElement *propList = new TiXmlElement("ItemPropertyList");
                            TiXmlElement *powerList = new TiXmlElement("ItemPropertyPowerList");
                            slotEl->LinkEndChild(propList);
                            slotEl->LinkEndChild(powerList);
                            for (unsigned int k = 0; k < props.GetListCount(); ++k)
                            {
                                Gff4::BlockRef prop;
                                props.GetStructListElement(&prop, k);
                                if (!prop.block)
                                    continue;
                                TiXmlElement *propertyElement = new TiXmlElement("ItemProperty");
                                TiXmlElement *powerElement = new TiXmlElement("ItemPropertyPower");
                                propertyElement->SetAttribute("Index", k);
                                propertyElement->SetAttribute("ID", GetDword(prop, 0x4262, 0u));
                                powerElement->SetAttribute("Index", k);
                                powerElement->SetAttribute("ID", GetDword(prop, 0x4263, 0u));
                                propList->LinkEndChild(propertyElement);
                                powerList->LinkEndChild(powerElement);
                            }
                        }
                    }
                }
            }
            event->LinkEndChild(data);
            eventList->LinkEndChild(event);
        }
    }
    FILE *file = _wfopen(fullPath.c_str(), L"wb");
    if (file == 0 || !doc.SaveFile(file))
    {
        ECBase::ECString message;
        ECBase::ECString::Format(&message, L"ExportStorySoFar() : Failed to save file: %s.", fullPath.c_str());
        if (file != 0)
        {
            fclose(file);
        }
        return;
    }
    fclose(file);
    if (EclipseGame::Get() != 0)
    {
        LockerUploadRequest req;
        req.fileName = fileName;
        req.description.Assign(L"Story So Far");
        req.resourceType = 0x835;
        req.category = 1;
        req.directory = folder;
        req.silent = 1;
        EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req);
    }
}

// FUNCTION: 0x006453E0
ECBase::ECString SaveGame::GetCampaignResource()
{
    Gff4::ImageView image;
    image.size = fileSize;
    image.data = fileBuffer;
    Gff4::StructReader root;
    image.GetRootStructReader(&root);
    if (root.dataPtr != 0)
    {
        Gff4::TemplateView tmpl;
        Gff4::Field *desc =
            static_cast<Gff4::Field *>(root.GetTemplateView(&tmpl)->FindFieldById(Gff4::FieldId::SavegameCampaign));
        Gff4::StructReader field = root.GetStructField(desc);
        if (field.dataPtr != 0)
        {
            return field.ReadWStringById(Gff4::FieldId::SavegameCampaignResource, ECBase::ECString());
        }
    }
    return g_emptyString;
}

#ifdef CopyFile
#undef CopyFile
#endif

namespace ECFileAccess
{
bool __cdecl CopyFile(const ECBase::ECString &source, const ECBase::ECString &destination, bool failIfExists);

}

extern const unsigned int DAT_00AF0444;

extern const unsigned int DAT_00AF0458;

// FUNCTION: 0x006454D0
bool SaveGame::HasPcV40Header(const void *data, unsigned int size)
{
    const unsigned int *p = (const unsigned int *)data;
    bool valid = p && size > 28 && p[0] == 0x20464647 && p[1] == 0x302e3456;
    if (!valid)
        return valid;
    bool r = p[2] == 0x20204350;
    return r;
}

// From src/Save/0x00645510_SaveGame_IsSupportedVersion.cpp
// FUNCTION: 0x00645510
bool __stdcall SaveGame::IsSupportedVersion(void *data, unsigned int size)
{
    static unsigned char s_acceptOldBuilds;
    Gff4::ImageView image;
    image.data = data;
    image.size = size;
    Gff4::StructReader root;

    Gff4::TemplateView tv;
    int minVer = -1;
    bool result;

    image.GetRootStructReader(&root);
    if (root.dataPtr == 0)
        goto fail;
    {
        void *fld = root.GetTemplateView(&tv)->FindFieldById(Gff4::FieldId::SavegameVersion);
        Gff4::StructReader section = root.GetStructField(static_cast<Gff4::Field *>(fld));
        if (section.dataPtr == 0)
            goto fail;
        {
            data = (void *)minVer;
            void *f1 = section.GetTemplateView(&tv)->FindFieldById(Gff4::FieldId::SavegameBuildNumber);
            minVer = section.ReadDword((unsigned int *)f1, (unsigned int *)&data);
            data = (void *)0xffffffff;
            void *f2 = section.GetTemplateView(&tv)->FindFieldById(Gff4::FieldId::SavegameSaveVersionInternal);
            int r2 = section.ReadDword((unsigned int *)f2, (unsigned int *)&data);
            *(unsigned char *)&data = 0;
            void *f3 = section.GetTemplateView(&tv)->FindFieldById(Gff4::FieldId::SavegameCheatUsed);
            section.ReadByte(f3, (unsigned char *)&data);
            if (r2 == -1)
                goto fail;
            goto success;
        fail:
            result = false;
            goto tail;
        success:
            result = r2 >= 0;
            goto tail;
        }
    }
tail:
    if (!s_acceptOldBuilds && minVer < 0x1ff7)
    {
        return false;
    }
    return result;
}

void *SaveGame::s_areaTemplate;

int CCTrigger::s_saveTemplate;

int CreaturePropertySimple::s_saveTemplate;

int CreaturePropertyDepletable::s_saveTemplate;

// The executable's front() of the directory list is the ECList cursor operation behind a default cursor.
// FUNCTION: 0x00645630 ECBase::ECList<ECFileAccess::DirectoryEntry>::front
template <> __declspec(noinline) ECFileAccess::DirectoryEntry &ECBase::ECList<ECFileAccess::DirectoryEntry>::front()
{
    Cursor cursor;
    return *front(&cursor);
}

// FUNCTION: 0x00645650
bool SaveGame::Read(ECBase::ECString *path)
{
    bool ok = false;
    unsigned char *buffer = 0;
    unsigned int size = 0;
    {
        ECFileAccess::FileAccess file(*path, DAT_00AF0444, DAT_00AF0458, 2);
        if (file.handle != INVALID_HANDLE_VALUE)
        {
            size = file.Size();
            buffer = static_cast<unsigned char *>(::operator new(size));
            ok = file.Read(buffer, 1, size) == size;
            if (!ok)
            {
                if (buffer)
                {
                    ::operator delete(buffer);
                    buffer = 0;
                }
                size = 0;
            }
        }
    }
    if (!ok || !(ok = HasPcV40Header(buffer, size)) || !(ok = IsSupportedVersion(buffer, size)))
    {
        if (buffer)
            ::operator delete(buffer);
        return ok;
    }
    if (saveFile)
    {
        delete saveFile;
        saveFile = 0;
    }
    if (fileBuffer)
    {
        ::operator delete(fileBuffer);
        fileBuffer = 0;
    }
    fileBuffer = buffer;
    fileSize = size;
    g_clientExoApp->saveLoadProxy->SetLastPlayedGame(path);
    ECBase::ECString prefix(ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"PLAYERS")));
    if (path->PrefixEqualsNoCase(&prefix, prefix.size()))
    {
        characterFolderName = path->CheckedSubstring(prefix.size(), -1);
        if (static_cast<int>(characterFolderName.find(L'\\', 0)) >= 0)
        {
            unsigned end = characterFolderName.find(L'\\', 0);
            characterFolderName = characterFolderName.CheckedSubstring(0, end);
            ECBase::ECString folder = path->CheckedSubstring(0, path->rfind(L'\\'));
            ECBase::ECString source;
            ECBase::ECString destination;
            ECBase::ECString::Format(&source, L"%ls\\%ls.jpg", folder.c_str(), characterFolderName.c_str());
            ECBase::ECString::Format(
                &destination, L"%ls%ls\\%ls.jpg",
                ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"PLAYERS")).c_str(),
                characterFolderName.c_str(), characterFolderName.c_str());
            ECFileAccess::CopyFile(source, destination, false);
        }
        else
        {
            characterFolderName.Assign(L"");
        }
    }
    else
    {
        characterFolderName.Assign(L"");
    }
    return ok;
}

// FUNCTION: 0x00645A60
ECBase::ECString __stdcall SaveGame::MakeNewHeroFolderName()
{
    if (!g_clientExoApp->GetControlledCreature())
        return ECBase::ECString(L"");
    CClientExoApp *app = g_clientExoApp;
    CCObject *object = app->GetObjectById(g_clientExoApp->GetParty()->GetHero());
    ECBase::ECString hero(*object->nameAttribute.GetValueAddress()->GetText());
    hero.RemoveInvalidCharacters(false, false, false);
    if (!hero.size())
        hero.Assign(L"Hero");
    ECBase::ECString folder = PlayersFolder();
    ECBase::ECList<ECFileAccess::DirectoryEntry> files((ECFileAccess::DirectoryEntry()));
    ECBase::ECString name(hero);
    int counter = 1;
    for (;;)
    {
        ECBase::ECList<ECFileAccess::DirectoryEntry>::Cursor it;
        ECFileAccess::FindFiles(folder, name, files, true);
        files.front(&it);
        if (!it.second)
            return name;
        files.clear();
        {
            ECBase::ECString path = folder + name;
            ECFileAccess::FindFiles(path, "Saves", files, true);
            files.front(&it);
            if (!it.second)
            {
                files.clear();
                ECFileAccess::FindFiles(path, "*.gff", files, true);
                files.front(&it);
                if (!it.second)
                    return name;
            }
            files.clear();
            ECBase::ECString::Format(&name, L"%ls%d", hero.c_str(), counter);
            ++counter;
        }
    }
}

// FUNCTION: 0x00645E00
ECBase::ECString __cdecl SaveGame::FindSave(const ECBase::ECString &character, int slot, int kind)
{
    ECBase::ECString result;
    ECBase::ECString folder = SlotFolder(character, slot, kind);
    ECBase::ECList<ECFileAccess::DirectoryEntry> files((ECFileAccess::DirectoryEntry()));
    ECFileAccess::FindFiles(folder, L"*.das", files, true);
    ECFileAccess::DirectoryEntry &entry = files.front();
    if (!entry.isDirectory && entry.fileSize > 0)
    {
        result = folder + L"\\" + entry.name;
    }
    return result;
}

// From src/Save/0x00645FC0_SaveGame_CreateCharacterFolder.cpp
// FUNCTION: 0x00645FC0
bool SaveGame::CreateCharacterFolder()
{
    if (characterFolderName.empty())
    {
        characterFolderName = MakeNewHeroFolderName();
    }
    ECBase::ECString folder(
        ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"PLAYERS")).c_str());
    folder.append(characterFolderName.c_str());
    if (!ECFileAccess::CreateDirectory(folder, true))
    {
        return false;
    }
    return true;
}

// FUNCTION: 0x006460E0
bool SaveGame::CreateSlotFolder(int slot, int kind)
{
    if (characterFolderName.empty())
    {
        characterFolderName = MakeNewHeroFolderName();
    }
    ECBase::ECString folder = SlotFolder(characterFolderName, slot, kind);
    if (!ECFileAccess::CreateDirectory(folder, true))
    {
        return false;
    }
    return true;
}

// FUNCTION: 0x006461B0
bool SaveGame::LoadFromSlot(ECBase::ECString *character, int slot, int kind)
{
    if (!character->empty())
    {
        ECBase::ECString out = FindSave(*character, slot, kind);
        if (out.size() > 0)
        {
            if (Read(&out))
            {
                characterFolderName = *character;
                return true;
            }
        }
    }
    return false;
}

extern const unsigned int DAT_00AF0440;

extern const int DAT_00AF0454;

// FUNCTION: 0x00646280
void SaveGame::Write(int slot, int kind, ECBase::ECString *saveName, ECBase::ECString *copyToPath)
{
    if (saveFile == 0 || metaFile == 0)
    {
        return;
    }

    ECBase::ECDynArray<unsigned char> saveData(0);
    ECBase::ECDynArray<unsigned char> metaData(0);
    if (!saveFile->Write(saveData))
    {
        return;
    }
    if (!metaFile->Write(metaData))
    {
        return;
    }
    if (!CreateSlotFolder(slot, kind))
    {
        return;
    }

    ECBase::ECString fileName(*saveName);
    fileName.RemoveInvalidCharacters(false, false, false);
    if (fileName.size() == 0)
    {
        fileName.Assign(L"savegame");
    }

    ECBase::ECString folder = SlotFolder(characterFolderName, slot, kind);
    ECBase::ECString dasPath = folder + L"\\" + fileName + L".das";
    ECFileAccess::FileAccess dasFile(dasPath, DAT_00AF0440, DAT_00AF0454, 2);
    if (dasFile.handle == INVALID_HANDLE_VALUE)
    {
        return;
    }

    ECBase::ECString metPath = dasPath + L".met";
    ECFileAccess::FileAccess metFile(metPath, DAT_00AF0440, DAT_00AF0454, 2);
    if (metFile.handle == INVALID_HANDLE_VALUE)
    {
        return;
    }

    dasFile.Write(saveData.DataOrNull(), saveData.InlineSize(), 1);
    metFile.Write(metaData.DataOrNull(), metaData.InlineSize(), 1);

    ECBase::ECString src;
    ECBase::ECString dst;
    ECBase::ECString::Format(
        &src, L"%ls%ls\\%ls.jpg",
        ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"PLAYERS")).c_str(),
        characterFolderName.c_str(), characterFolderName.c_str());
    ECBase::ECString::Format(&dst, L"%ls\\%ls.jpg", folder.c_str(), characterFolderName.c_str());
    ECFileAccess::CopyFile(src, dst, false);

    SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
    proxy->SetLastPlayedGame(&dasPath);
    if (!copyToPath->empty() && !ECFileAccess::CopyFile(dasPath, *copyToPath, false))
    {
        return;
    }

    Gff4::RootedFile *metadata = metaFile;
    if (metadata != 0)
    {
        delete metadata;
        metaFile = 0;
    }
}

// VC8 uses both bodies to determine that the final property ID can share a stack slot.
// SAMEUNIT: 0x00474E10
inline __declspec(noinline) void Gff4::Block::WriteUint32(unsigned int offset, const unsigned int *value)
{
    const unsigned int word = *value;
    memcpy(static_cast<unsigned char *>(data) + offset, &word, sizeof(word));
}

// SAMEUNIT: 0x00478420
inline __declspec(noinline) void Gff4::BlockRef::SetUInt32(unsigned int fieldId, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        unsigned int flags = field->typeWord;
        unsigned char a = (unsigned char)(flags >> 31) & 1;
        if (a)
            return;
        unsigned char b = (unsigned char)(flags >> 29) & 1;
        if (b)
            return;
        unsigned char c = (unsigned char)(flags >> 30) & 1;
        if (c)
            return;
        if ((flags & 0xffff) == 4)
        {
            block->WriteUint32(field->offset + blockOffset, static_cast<const unsigned int *>(value));
        }
    }
}

// FUNCTION: 0x00646740
void SaveGame::RecordStorySoFarLevelUp()
{
    BlockRef story, levels;
    GetStorySoFarStruct(&story);
    if (!story.block)
        return;
    story.GetStructListField(&levels, Gff4::FieldId::SavegameStorySoFarLevelUpList);
    if (!levels.block || !g_clientExoApp || !g_clientExoApp->GetParty())
        return;
    CClientExoApp *app = g_clientExoApp;
    CCCreature *hero = app->GetCreatureById(g_clientExoApp->GetParty()->GetHero());
    if (!hero)
        return;
    for (unsigned i = 0; i < levels.GetListCount(); ++i)
    {
        BlockRef level;
        levels.GetStructListElement(&level, i);
        if (level.block)
        {
            unsigned recorded = GetDword(level, Gff4::FieldId::SavegameStorySoFarLevel, 0U);
            if (recorded == unsigned(hero->GetLevel()))
                return;
        }
    }
    BlockRef entry = AppendEntry(levels);
    if (!entry.block || !g_clientExoApp->player || !hero->stats.Get() || !hero->inventory.Get() ||
        !hero->equipment.Get())
        return;
    CCCreatureStats *stats = hero->stats.Get();
    __time64_t now = 0;
    _time64(&now);
    {
        unsigned playTime = g_clientExoApp->player->ForScript_GetPlayTime();
        SetUInt(entry, Gff4::FieldId::SavegameStorySoFarEventID, 100000 + hero->GetLevel());
        entry.SetUInt32(Gff4::FieldId::SavegameStorySoFarGameTime, &playTime);
    }
    SetUInt64(entry, Gff4::FieldId::SavegameStorySoFarUTC, now);
    CCModule *module = g_clientExoApp->GetModule();
    ECString name;
    if (module)
    {
        CCArea *area = module->CurrentArea();
        if (area)
        {
            LocString *areaName = &area->areaName;
            if (areaName)
                name = *areaName->GetText();
        }
    }
    entry.SetStringById(Gff4::FieldId::SavegameStorySoFarArea, &name);
    SetInt(entry, Gff4::FieldId::SavegameStorySoFarLevel, hero->GetLevel());
    {
        int total = GetMoneyTotal(GetMoneyAttribute(hero).Get());
        SetInt(entry, Gff4::FieldId::SavegameStorySoFarMoney, total);
    }
    CreatureProperties &properties = stats->properties;
    SetInt(entry, Gff4::FieldId::SavegameStorySoFarCurrentHealth, int(PropertyValue(properties, 7, true)));
    SetInt(entry, Gff4::FieldId::SavegameStorySoFarTotalHealth, int(PropertyValue(properties, 7, false)));
    SetInt(entry, Gff4::FieldId::SavegameStorySoFarCurrentStamina, int(PropertyValue(properties, 8, true)));
    SetInt(entry, Gff4::FieldId::SavegameStorySoFarTotalStamina, int(PropertyValue(properties, 8, false)));
    SetInt(entry, Gff4::FieldId::SavegameStorySoFarCurrentXP, int(PropertyValue(properties, 19, false)));
    BlockRef spells;
    entry.GetStructFieldRef(&spells, Gff4::FieldId::SavegameStorySoFarSpellList);
    if (spells.block)
    {
        ECBase::ECDynArray<unsigned> *abilities =
            static_cast<ECBase::ECDynArray<unsigned> *>(stats->GetAbilityVector(2));
        spells.ResizeList(abilities->size());
        for (unsigned i = 0; i < abilities->size(); ++i)
            spells.SetListElementDword(i, static_cast<int *>(abilities->At(i)));
    }
    BlockRef talents;
    entry.GetStructFieldRef(&talents, Gff4::FieldId::SavegameStorySoFarTalentList);
    if (talents.block)
    {
        ECBase::ECDynArray<unsigned> *abilities =
            static_cast<ECBase::ECDynArray<unsigned> *>(stats->GetAbilityVector(1));
        talents.ResizeList(abilities->size());
        for (unsigned i = 0; i < abilities->size(); ++i)
            talents.SetListElementDword(i, static_cast<int *>(abilities->At(i)));
    }
    BlockRef skills;
    entry.GetStructFieldRef(&skills, Gff4::FieldId::SavegameStorySoFarSkillList);
    if (skills.block)
    {
        ECBase::ECDynArray<unsigned> *abilities =
            static_cast<ECBase::ECDynArray<unsigned> *>(stats->GetAbilityVector(3));
        skills.ResizeList(abilities->InlineSize());
        for (unsigned i = 0; i < abilities->size(); ++i)
            skills.SetListElementDword(i, reinterpret_cast<int *>(&(*abilities)[i]));
    }

    unsigned attributeIds[] = {1, 2, 3, 4, 5, 6};
    BlockRef attributes;
    entry.GetStructListField(&attributes, Gff4::FieldId::SavegameStorySoFarAttributeList);
    if (attributes.block)
    {
        for (unsigned i = 0; i < 6; ++i)
        {
            BlockRef attribute = AppendEntry(attributes);
            if (attribute.block)
            {
                SetInt(attribute, Gff4::FieldId::SavegameStorySoFarAttributeBase,
                       int(properties.GetBase(attributeIds[i])));
                SetInt(attribute, Gff4::FieldId::SavegameStorySoFarAttributeModifier,
                       int(properties.GetModifier(attributeIds[i])));
            }
        }
    }
    ECBase::ECDynArray<unsigned> storedIds;
    Equipment *equipment = hero->equipment.Get();
    if (equipment)
        equipment->GetStoredItemIds(storedIds);
    BlockRef equipmentList;
    entry.GetStructListField(&equipmentList, Gff4::FieldId::SavegameStorySoFarEquipmentList);
    if (!equipmentList.block)
        return;
    for (ItemIteratorHandle it(hero->equipment.Get()); it.IsValid() && it.handle; AdvanceItem(it))
    {
        if (!it.handle->Current())
            continue;
        CCItem *item = it.handle ? it.handle->Current() : 0;
        unsigned slot = it.GetLocation().slot;
        if ((slot == 0 || slot == 1 || slot == 2) && IsStoredItem(item, storedIds))
            continue;
        BlockRef savedItem = AppendEntry(equipmentList);
        SetUInt(savedItem, Gff4::FieldId::SavegameStorySoFarEquipmentSlotID, it.GetLocation().slot);
        SetText(savedItem, Gff4::FieldId::SavegameStorySoFarEquipmentResRef, item->tagText.ToNarrow().c_str());
        SetInt(savedItem, Gff4::FieldId::SavegameStorySoFarEquipmentStackSize, item->stackSize.Get());
        ECBase::ECDynArray<int> ids;
        item->CollectProperties(&ids, 1);
        BlockRef list;
        savedItem.GetStructListField(&list, Gff4::FieldId::SavegameStorySoFarItemData);
        if (list.block)
        {
            for (unsigned i = 0; i < ids.InlineSize(); ++i)
            {
                BlockRef property = AppendEntry(list);
                if (property.block)
                {
                    int power = 0;
                    item->SumPropertyPower(ids[i], &power, 1);
                    SetUInt(property, Gff4::FieldId::SavegameStorySoFarItemProperty, ids[i]);
                    property.SetUInt32(Gff4::FieldId::SavegameStorySoFarItemPower, &power);
                }
            }
        }
    }
}

static __forceinline unsigned char GetFieldFlags(const Gff4::Field *field)
{
    return static_cast<unsigned char>(field->typeWord >> 30);
}

static __forceinline void InitImage(Gff4::ImageView &image, unsigned char *buffer, unsigned int length)
{
    image.data = buffer;
    image.size = length;
}

// FUNCTION: 0x00647280
bool SaveGame::LoadAddInNames(ECBase::ECDynArray<AddInNames> *addIns)
{
    // VC8 passes the ECString result in the first stack slot, exposed as
    // an output pointer by the GFF4 list reader declaration.
    typedef ECBase::ECString (Gff4::ListReader::*ReadElement)(unsigned int);
    const ReadElement readElement = reinterpret_cast<ReadElement>(&Gff4::ListReader::GetElement);
    // The image header, template view and list readers reuse stack storage.
    union {
        struct
        {
            unsigned int count, offset;
            Gff4::ImageView image;
        };
        struct
        {
            unsigned int oldListStorage[sizeof(Gff4::ListReader) / sizeof(unsigned int)];
            union {
                Gff4::TemplateView tmpView;
                unsigned int listStorage[sizeof(Gff4::ListReader) / sizeof(unsigned int)];
            };
            unsigned int rootStorage[sizeof(Gff4::StructReader) / sizeof(unsigned int)];
        } readers;
    };
    InitImage(image, fileBuffer, fileSize);
    ECBase::ECString lang(*g_ClientOptions->attr118.GetValueAddress());
    lang = lang.ToLowerAscii();
    unsigned int id;
    if (lang == L"fr-fr")
        id = Gff4::FieldId::StructSavegameAddinFRFR;
    else if (lang == L"it-it")
        id = Gff4::FieldId::StructSavegameAddinITIT;
    else if (lang == L"de-de")
        id = Gff4::FieldId::StructSavegameAddinDEDE;
    else if (lang == L"es-es")
        id = Gff4::FieldId::StructSavegameAddinESES;
    else if (lang == L"pl-pl")
        id = Gff4::FieldId::StructSavegameAddinPLPL;
    else if (lang == L"ru-ru")
        id = Gff4::FieldId::StructSavegameAddinRURU;
    else if (lang == L"pseudo")
        id = Gff4::FieldId::StructSavegameAddinPseudo;
    else if (lang == L"cs-cz")
        id = Gff4::FieldId::StructSavegameAddinCSCZ;
    else
        id = lang == L"hu-hu" ? Gff4::FieldId::StructSavegameAddinHUHU : Gff4::FieldId::StructSavegameAddinENUS;

    if (image.data != 0 && image.size > 0x1c && static_cast<const unsigned int *>(image.data)[0] == 0x20464647 &&
        static_cast<const unsigned int *>(image.data)[1] == 0x302e3456)
    {
        Gff4::StructReader &root = *new (readers.rootStorage) Gff4::StructReader;
        image.GetRootStructReader(&root);
        if (root.dataPtr != 0)
        {
            Gff4::Field *field =
                root.GetTemplateView(&readers.tmpView)->FindFieldById(Gff4::FieldId::SavegameAddinsList);
            if ((GetFieldFlags(field) & 1) != 0)
            {
                Gff4::ListReader &list = *new (readers.listStorage) Gff4::ListReader;
                root.ReadListById(&list, Gff4::FieldId::SavegameAddinsList);
                if (list.listAddress != 0)
                {
                    count = *(unsigned int *)list.listAddress;
                    addIns->resize(count);
                    for (unsigned int i = 0; i < count; i++)
                    {
                        static_cast<AddInNames *>(addIns->At(i))->first = list.GetStructElement(i).ReadWStringById(
                            Gff4::FieldId::StructSavegameAddinUID, ECBase::ECString());
                        static_cast<AddInNames *>(addIns->At(i))->second =
                            list.GetStructElement(i).ReadWStringById(id, ECBase::ECString());
                        if (static_cast<AddInNames *>(addIns->At(i))->second.size() == 0)
                        {
                            static_cast<AddInNames *>(addIns->At(i))->second =
                                static_cast<AddInNames *>(addIns->At(i))->first;
                        }
                    }
                    return true;
                }
            }
            else
            {
                Gff4::ListReader &oldList = *new (readers.oldListStorage) Gff4::ListReader;
                root.GetListReaderById(&oldList, Gff4::FieldId::SavegameAddinsList);
                if (oldList.listAddress != 0 && oldList.imageAddress != 0xffffffff)
                {
                    unsigned int count = *(unsigned int *)(oldList.imageAddress + oldList.listAddress);
                    addIns->resize(count);
                    for (unsigned int i = 0; i < count; i++)
                    {
                        static_cast<AddInNames *>(addIns->At(i))->second = (oldList.*readElement)(i);
                        static_cast<AddInNames *>(addIns->At(i))->first = (oldList.*readElement)(i);
                    }
                    return true;
                }
            }
        }
    }
    return false;
}

// From src/Save/0x00647710_SaveGame_BuildMetaTemplate.cpp
// FUNCTION: 0x00647710
unsigned char SaveGame::BuildMetaTemplate(Gff4::RootedFile *file)
{
    Gff4::Template t(0);
    AddMetaField(t, Gff4::FieldId::SavegameMetaName, 0xe);
    AddMetaField(t, Gff4::FieldId::SavegameMetaAreaName, 0xe);
    AddMetaField(t, Gff4::FieldId::SavegameJournalStoryText, 0xe);
    AddMetaField(t, Gff4::FieldId::SavegameMetaTimePlayed, 5);
    AddMetaField(t, Gff4::FieldId::SavegameMetaLevel, 5);
    AddMetaField(t, Gff4::FieldId::SavegameMetaClass, 5);
    AddMetaField(t, Gff4::FieldId::SavegameMetaGender, 5);
    AddMetaField(t, Gff4::FieldId::SavegameMetaRace, 5);
    AddMetaField(t, Gff4::FieldId::SavegameMetaBackground, 5);
    AddMetaField(t, Gff4::FieldId::SavegameMetaSaveName, 0xe);
    AddMetaField(t, 0x41a9, 0xe);
    AddMetaField(t, 0x41aa, 0xe);
    file->DefineRootTemplate(&t);
    return file->CommitRootBlock();
}

// From src/Save/0x006478B0_SaveGame_BuildGameStateTemplate.cpp
// FUNCTION: 0x006478B0
unsigned int SaveGame::BuildGameStateTemplate(Gff4::RootedFile *file)
{
    unsigned int uVar1 = AIMaster::DefineSaveStruct(file);
    unsigned int uVar2 = EC::WorldTimer::DefineSaveStruct(file);
    Gff4::Template tmpl(0x54534d47);
    AddFieldInline(tmpl, Gff4::FieldId::SavegameWorldTimer, uVar2 | 0x40000000);
    AddFieldInline(tmpl, Gff4::FieldId::SavegameAIMaster, uVar1 | 0x40000000);
    AddFieldInline(tmpl, Gff4::FieldId::SavegameEffectStartingID, 5U);
    return file->AddTemplate(&tmpl);
}

// From src/Save/0x00647990_SaveGame_BuildVersionTemplate.cpp
// FUNCTION: 0x00647990
unsigned int SaveGame::BuildVersionTemplate(void *file)
{
    Gff4::Template tmpl(0x53524556);
    AddFieldInline(tmpl, Gff4::FieldId::SavegameBuildNumber, 5U);
    AddFieldInline(tmpl, Gff4::FieldId::SavegameSaveVersionInternal, 5U);
    AddFieldInline(tmpl, Gff4::FieldId::SavegameCheatUsed, 0U);
    return ((Gff4::RootedFile *)file)->AddTemplate(&tmpl);
}

// From src/Save/0x00647A60_SaveGame_BuildStoryEventTemplate.cpp
// FUNCTION: 0x00647A60
unsigned int SaveGame::BuildStoryEventTemplate(void *file)
{
    Gff4::Template tmpl(0x45465353);
    AddFieldInline(tmpl, Gff4::FieldId::SavegameStorySoFarEventID, 4);
    AddFieldInline(tmpl, Gff4::FieldId::SavegameStorySoFarGameTime, 4);
    AddFieldInline(tmpl, Gff4::FieldId::SavegameStorySoFarUTC, 6);
    AddFieldInline(tmpl, Gff4::FieldId::SavegameStorySoFarScreenshot, 0xe);
    return ((Gff4::RootedFile *)file)->AddTemplate(&tmpl);
}

// From src/Save/0x00647B40_SaveGame_BuildStoryLevelUpTemplate.cpp
// FUNCTION: 0x00647B40
unsigned int SaveGame::BuildStoryLevelUpTemplate(Gff4::RootedFile *file)
{
    Gff4::Template root(0x4c465353);
    AddFieldInline(root, Gff4::FieldId::SavegameStorySoFarEventID, 4);
    AddFieldInline(root, Gff4::FieldId::SavegameStorySoFarGameTime, 4);
    AddFieldInline(root, Gff4::FieldId::SavegameStorySoFarUTC, 6);
    AddFieldInline(root, Gff4::FieldId::SavegameStorySoFarArea, 0xe);
    AddFieldInline(root, Gff4::FieldId::SavegameStorySoFarLevel, 5);
    AddFieldInline(root, Gff4::FieldId::SavegameStorySoFarMoney, 5);
    AddFieldInline(root, Gff4::FieldId::SavegameStorySoFarCurrentHealth, 5);
    AddFieldInline(root, Gff4::FieldId::SavegameStorySoFarTotalHealth, 5);
    AddFieldInline(root, Gff4::FieldId::SavegameStorySoFarCurrentStamina, 5);
    AddFieldInline(root, Gff4::FieldId::SavegameStorySoFarTotalStamina, 5);
    AddFieldInline(root, Gff4::FieldId::SavegameStorySoFarCurrentXP, 5);
    AddFieldInline(root, Gff4::FieldId::SavegameStorySoFarSpellList, 0x80000004);
    AddFieldInline(root, Gff4::FieldId::SavegameStorySoFarTalentList, 0x80000004);
    AddFieldInline(root, Gff4::FieldId::SavegameStorySoFarSkillList, 0x80000004);

    Gff4::Template a(0x41465353);
    AddFieldInline(a, Gff4::FieldId::SavegameStorySoFarAttributeBase, 5);
    AddFieldInline(a, Gff4::FieldId::SavegameStorySoFarAttributeModifier, 5);
    AddFieldInline(root, Gff4::FieldId::SavegameStorySoFarAttributeList, file->AddTemplate(&a) | 0xc0000000);

    Gff4::Template b(0x50514553);
    AddFieldInline(b, Gff4::FieldId::SavegameStorySoFarEquipmentSlotID, 4);
    AddFieldInline(b, Gff4::FieldId::SavegameStorySoFarEquipmentResRef, 0xe);
    AddFieldInline(b, Gff4::FieldId::SavegameStorySoFarEquipmentStackSize, 5);

    Gff4::Template c(0x49465353);
    AddFieldInline(c, Gff4::FieldId::SavegameStorySoFarItemProperty, 4);
    AddFieldInline(c, Gff4::FieldId::SavegameStorySoFarItemPower, 4);
    AddFieldInline(b, Gff4::FieldId::SavegameStorySoFarItemData, file->AddTemplate(&c) | 0xc0000000);
    AddFieldInline(root, Gff4::FieldId::SavegameStorySoFarEquipmentList, file->AddTemplate(&b) | 0xc0000000);
    return file->AddTemplate(&root);
}

// From src/Save/0x00647ED0_SaveGame_BuildAddInTemplate.cpp
// FUNCTION: 0x00647ED0
unsigned int SaveGame::BuildAddInTemplate(Gff4::RootedFile *file)
{
    Gff4::Template t(0x4e494441);
    Field(t, Gff4::FieldId::StructSavegameAddinUID);
    Field(t, Gff4::FieldId::StructSavegameAddinENUS);
    Field(t, Gff4::FieldId::StructSavegameAddinFRFR);
    Field(t, Gff4::FieldId::StructSavegameAddinITIT);
    Field(t, Gff4::FieldId::StructSavegameAddinDEDE);
    Field(t, Gff4::FieldId::StructSavegameAddinESES);
    Field(t, Gff4::FieldId::StructSavegameAddinPLPL);
    Field(t, Gff4::FieldId::StructSavegameAddinRURU);
    Field(t, Gff4::FieldId::StructSavegameAddinPseudo);
    Field(t, Gff4::FieldId::StructSavegameAddinCSCZ);
    Field(t, Gff4::FieldId::StructSavegameAddinHUHU);
    return file->AddTemplate(&t);
}

// FUNCTION: 0x00648050
void SaveGame::CreateMetaFile()
{
    Gff4::RootedFile *old = metaFile;
    if (old != 0)
    {
        old->~RootedFile();
        ::operator delete(old);
        metaFile = 0;
    }
    metaFile = new Gff4::RootedFile();
    if (metaFile != 0)
    {
        metaFile->SetFileTypeAndVersion(0x544d5653, 0x312e3156);
        metaFile->SetPlatform(0x20204350);
        BuildMetaTemplate(metaFile);
    }
}

// From src/Save/0x00648110_SaveGame_WriteMetadata.cpp
// FUNCTION: 0x00648110
void SaveGame::WriteMetadata(ECBase::ECString *saveName)
{
    void *name = saveName;
    Gff4::BlockRef root;
    CreateMetaFile();
    GetMetaRootStruct(&root);
    if (root.block != 0)
    {
        CClientExoApp *app = g_clientExoApp;
        CCCreature *creature = app->GetCreatureById(g_clientExoApp->GetParty()->GetHero());
        if (root.HasField(Gff4::FieldId::SavegameMetaName) && creature != 0)
        {
            LocString *name = creature->nameAttribute.GetValueAddress();
            root.SetStringById(Gff4::FieldId::SavegameMetaName, name->GetText());
        }
        if (root.HasField(Gff4::FieldId::SavegameMetaSaveName))
        {
            root.SetStringById(Gff4::FieldId::SavegameMetaSaveName, name);
        }
        CCCreatureStats *stats = creature->GetStats();
        CreatureAbilities *abil = stats->creatureAbilities;
        if (abil != 0 && g_clientExoApp != 0)
        {
            if (g_clientExoApp->GetModule() != 0)
            {
                if (root.HasField(0x41a9))
                {
                    SetStringById(root, 0x41a9, abil->GetModuleListWithCurrent());
                }
                if (root.HasField(0x41aa))
                {
                    SetStringById(root, 0x41aa, abil->GetModuleOverrideListWithCurrent());
                }
            }
        }
        LocString local;
        unsigned int areaId = g_clientExoApp->player->GetControlledCreatureAreaId();
        CCArea *area = g_clientExoApp->GetAreaById(areaId);
        if (area != 0)
        {
            local.resolved = area->areaName.resolved;
            local.stringId = area->areaName.stringId;
            local.text = area->areaName.text;
            local.tlkFlag = area->areaName.tlkFlag;
            local.hasText = area->areaName.hasText;
            local.isLiteral = area->areaName.isLiteral;
        }
        root.SetStringById(Gff4::FieldId::SavegameMetaAreaName, local.GetText());
        Journal *journal = g_clientExoApp->GetJournal();
        root.SetStringById(Gff4::FieldId::SavegameJournalStoryText, journal->storyText.GetText());
        {
            CCPlayer *player = g_clientExoApp->player;
            int playTime = 0;
            if (player != 0)
            {
                playTime = player->ForScript_GetPlayTime();
            }
            SetInt32(root, Gff4::FieldId::SavegameMetaTimePlayed, playTime);
        }
        if (creature != 0)
        {
            SetInt32(root, Gff4::FieldId::SavegameMetaLevel, creature->GetLevel());
            CCCreatureStats *s2 = creature->stats.Get();
            if (s2 != 0)
            {
                SetInt32(root, Gff4::FieldId::SavegameMetaClass, s2->GetClass());
                SetInt32(root, Gff4::FieldId::SavegameMetaBackground, s2->GetBackground());
            }
            SetInt32(root, Gff4::FieldId::SavegameMetaRace, creature->GetRacialType());
            CAppearance *ap = creature->appearance;
            if (ap != 0)
            {
                SetInt32(root, Gff4::FieldId::SavegameMetaGender, ap->gender);
            }
        }
    }
}

// FUNCTION: 0x00648460
unsigned int SaveGame::BuildStorySoFarTemplate(Gff4::RootedFile *file)
{
    unsigned int uVar1 = BuildStoryEventTemplate(file);
    unsigned int uVar2 = BuildStoryLevelUpTemplate(file);
    Gff4::Template tmpl(0x31465353);
    AddFieldInline(tmpl, Gff4::FieldId::SavegameStorySoFarEventList, uVar1 | 0xc0000000);
    AddFieldInline(tmpl, Gff4::FieldId::SavegameStorySoFarLevelUpList, uVar2 | 0xc0000000);
    return file->AddTemplate(&tmpl);
}

// FUNCTION: 0x00648530
unsigned char SaveGame::BuildRootTemplate(Gff4::RootedFile *file)
{
    unsigned int moduleType = Gff4::DefineModuleStruct(file);
    CCArea::BuildSaveTemplate(file);
    unsigned int uVar3 = Gff4::DefinePlayerStruct(file);
    unsigned int uVar4 = CCParty::DefineSaveStruct(file);
    unsigned int uVar5 = BuildGameStateTemplate(file);
    unsigned int uVar6 = BuildVersionTemplate(file);
    Gff4::Template local(0);
    AddFieldInline(local, Gff4::FieldId::SavegameCampaign, moduleType | 0x40000000);
    AddFieldInline(local, Gff4::FieldId::SavegameAreaList, 0xa000ffff);
    AddFieldInline(local, Gff4::FieldId::SavegamePlayerchar, uVar3 | 0x40000000);
    AddFieldInline(local, Gff4::FieldId::SavegamePartyList, uVar4 | 0x40000000);
    AddFieldInline(local, Gff4::FieldId::SavegameGameState, uVar5 | 0x40000000);
    WorldDatabase::DefineSaveStruct(&local, file);
    AddFieldInline(local, Gff4::FieldId::SavegameVersion, uVar6 | 0x40000000);
    AddFieldInline(local, Gff4::FieldId::SavegameAddinsList, BuildAddInTemplate(file) | 0xc0000000);
    AddFieldInline(local, Gff4::FieldId::SavegameStorySoFar, BuildStorySoFarTemplate(file) | 0x40000000);
    file->DefineRootTemplate(&local);
    return file->CommitRootBlock();
}

// FUNCTION: 0x006486E0
bool SaveGame::PrepareTemplates()
{
    bool ok = true;
    if (saveFile != 0)
    {
        Gff4::BlockRef version;
        unsigned int local_10 = 0;
        int n = GetVersionStruct(&version)->GetRawDword(Gff4::FieldId::SavegameSaveVersionInternal, &local_10);
        if (n >= 1)
        {
            if (BuildRootTemplate(saveFile) == 0)
            {
                Gff4::RootedFile *f = saveFile;
                if (f != 0)
                {
                    f->Gff4::RootedFile::~RootedFile();
                    ::operator delete(f);
                    saveFile = 0;
                }
                ok = false;
            }
        }
        else
        {
            SaveGame::s_areaTemplate = (void *)saveFile->FindTemplateByLabel(0x31455241);
            CreaturePropertySimple::s_saveTemplate = saveFile->FindTemplateByLabel(0x4c504d53);
            CreaturePropertyAttribute::s_saveTemplate = saveFile->FindTemplateByLabel(0x52545441);
            CreaturePropertyDepletable::s_saveTemplate = saveFile->FindTemplateByLabel(0x544c5044);
            CAIEvent::s_saveTemplateBase = saveFile->FindTemplateByLabel(0x53414245);
            CAIEvent::s_saveTemplateScript = saveFile->FindTemplateByLabel(0x52435345);
            CCTrigger::s_saveTemplate = saveFile->FindTemplateByLabel(0x52475254);
            CCTriggerTrap::s_saveTemplate = saveFile->FindTemplateByLabel(0x50545254);
            CCTriggerAreaTransition::s_saveTemplate = saveFile->FindTemplateByLabel(0x54415254);
            CCTriggerAudioReverb::s_dataClass = saveFile->FindTemplateByLabel(0x52415254);
            CCTriggerAudioVolume::s_dataClass = saveFile->FindTemplateByLabel(0x56415254);
            CCTriggerAudioMusicVolume::s_dataClass = saveFile->FindTemplateByLabel(0x4d415254);
            g_scriptVarTemplateSVI1 = saveFile->FindTemplateByLabel(0x31495653);
            g_scriptVarTemplateSVF1 = saveFile->FindTemplateByLabel(0x31465653);
            g_scriptVarTemplateSVS1 = saveFile->FindTemplateByLabel(0x31535653);
            g_scriptVarTemplateSVO1 = saveFile->FindTemplateByLabel(0x314f5653);
            g_scriptVarTemplateSVR1 = saveFile->FindTemplateByLabel(0x31525653);
        }
    }
    return ok;
}

// From src/Save/0x006488A0_SaveGame_ParseData.cpp
// FUNCTION: 0x006488A0
bool SaveGame::ParseData()
{
    Gff4::RootedFile *old = saveFile;
    if (old != 0)
    {
        delete old;
        saveFile = 0;
    }
    Gff4::RootedFile *file = new Gff4::RootedFile();
    saveFile = file;
    bool ok = file->Load(fileBuffer, fileSize);
    if (ok)
    {
        ok = IsFileValid();
        if (!ok)
        {
            if (saveFile != 0)
            {
                delete saveFile;
                saveFile = 0;
            }
        }
        else
        {
            ok = PrepareTemplates();
            if (ok)
            {
                if (fileBuffer != 0)
                {
                    delete fileBuffer;
                    fileBuffer = 0;
                }
                fileSize = 0;
                return ok;
            }
        }
    }
    if (saveFile != 0)
    {
        delete saveFile;
        saveFile = 0;
    }
    return ok;
}

// From src/Save/0x006489A0_SaveGame_CreateFile.cpp
// FUNCTION: 0x006489A0
void SaveGame::CreateFile()
{
    if (saveFile != 0)
    {
        delete saveFile;
        saveFile = 0;
    }
    characterFolderName.Assign(L"");
    saveFile = new Gff4::RootedFile();
    if (saveFile != 0)
    {
        saveFile->SetFileTypeAndVersion(0x45564153, 0x312e3156);
        saveFile->SetPlatform(0x20204350);
        if (BuildRootTemplate(saveFile) != 0)
        {
            Gff4::BlockRef rootRef = saveFile->GetRootRef();
            if (rootRef.block != 0)
            {
                Gff4::BlockRef structField = rootRef.GetStructField(Gff4::FieldId::SavegamePlayerchar);
                if (structField.block != 0)
                {
                    Gff4::Handle refField = structField.GetReferenceField(Gff4::FieldId::SavegamePlayerCharChar);
                    if (refField.block != 0)
                    {
                        Gff4::BlockRef &reference = *reinterpret_cast<Gff4::BlockRef *>(&refField);
                        if (reference.IsReferenceNull())
                        {
                            reference.AllocateReferenced();
                            reference.ResolveReference();
                        }
                    }
                }
            }
            StampVersion();
            return;
        }
        if (saveFile != 0)
        {
            delete saveFile;
            saveFile = 0;
        }
    }
}
