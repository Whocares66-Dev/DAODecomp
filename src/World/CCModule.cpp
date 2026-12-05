// The original translation unit of the object 0x005FE140..0x006058C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "CCModule.h"
#include "CSAreaList.h"
#include "ObjectTimer.h"
#include "SmartData/Attribute.h"
#include "EventListener.h"
#include <string>
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include "CGameObject.h"
#include "CGameObjectArray.h"
#include "CResIFO.h"
#include "CResGFF.h"
#include "AIMaster.h"
#include "SharedCharacterStage.h"
#include "CResRef.h"
#include "Resources.h"
#include "CScriptEvent.h"
#include "CVirtualMachine.h"
#include "ScriptCache.h"
#include "CCArea.h"
#include "CCObject.h"
#include "ArmyControl.h"
#include "WorldMap.h"
#include "Journal.h"
#include "TutorialControl.h"
#include "Core/Vector.h"
#include "CClientExoApp.h"
#include "CCPlayer.h"
#include "CCCreature.h"
#include "SaveGame.h"
#include "Gff4/Field.h"
#include "Gff4/BlockRef.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "ScriptVariableTable.h"
#include "ModuleResourceManager.h"
#include "GameModeLoading.h"
#include "GameModeLoadingState.h"
#include "GameModeController.h"
#include "CRules.h"
#include "GdaStore.h"
#include "C2DASource.h"
#include "GameModeLoadingData.h"
#include "EclipseGame.h"
#include "AddInsManager.h"
#include "OnlineFeatures.h"
#include "OfferManager.h"
#include "GroupHostility.h"
#include "CAmbientDialogManager.h"
#include "WorldDatabase.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "SpellRimSlots.h"
#include "GdaTables.h"
#include "Gff4/FieldIds.h"
#include "Game/ScriptConstants.h"
#include "Gff4/Template.h"
#include "Gff4/Block.h"
#include "Gff4/File.h"
#include "Quaternion.h"
#include "Map.h"
#include "ECMemory/Pools.h"
#include "dao_vc8_intrin.h"
#include <string.h>
#include <stdlib.h>
#include <wchar.h>
#include "Gff4/TemplateView.h"
#include "Gff4/TypeWord.h"
#include "Gff4/RootedFile.h"
#include "Math/Vector4f.h"
#include "Math/Vector3.h"
#include "Elem8.h"
#include <vector>
#include "Gff4/ListReader.h"
#include "ECResMan.h"
#include "ECResMan/ResMan.h"
#include "CClientOptions.h"
#include "RimLoadedMessage.h"
#include "Messages/DataStream.h"
#include "Graphics/ISceneInstance.h"
#include "Eclipse/IGraphicsInternal.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "TexManager/TextureManager.h"

template <>
inline __declspec(noinline) void ECBase::ECDynArray<EventListenerEntry *>::InsertAt(EventListenerEntry *const &value,
                                                                                    unsigned int index)
{
    if (index < this->size())
        this->insert(this->begin() + index, value);
    else
        this->push_back(value);
}

// The exe inlines the release (PreloadCifResources 0x00602780).
inline Resources::~Resources()
{
    Release();
}

typedef std::pair<ECBase::ECString, ECBase::ECString> MiniMapPair;

template __declspec(noinline) std::vector<MiniMapPair>::vector(const std::vector<MiniMapPair> &);

template <>
__forceinline ECBase::ECDynArray<MiniMapPair>::ECDynArray(const ECDynArray &other) : std::vector<MiniMapPair>(other)
{
}

void __cdecl _invalid_parameter_noinfo();

extern const unsigned char DAT_00B593FA;

extern const unsigned char DAT_00B59402;

extern const bool DAT_00B59409;

extern const unsigned int DAT_00AF0468;

extern int g_timeBeforeDecay;

extern ECBase::ECString g_emptyString;

template <class T> static __forceinline T &DynArrayGetNoCheck(ECBase::ECDynArray<T> &arr, unsigned int i)
{
    if (i < arr.InlineSize())
    {
        _ReadWriteBarrier();
        return *(T *)(i * sizeof(T) + (char *)arr.RawFirstRef());
    }
    return ECBase::ECDynArray<T>::s_default;
}

template <class T> static __forceinline bool DynArrayIsValid(const ECBase::ECDynArray<T> &arr, unsigned int i)
{
    return arr.RawFirst() != 0 && i < arr.InlineSize();
}

template <class T> static __forceinline unsigned VolatileDynSize(volatile ECBase::ECDynArray<T> *arr)
{
    ECBase::ECDynArray<T> *nc = const_cast<ECBase::ECDynArray<T> *>(arr);
    T *p = *static_cast<T *volatile *>(&nc->RawFirstRef());
    return p ? (unsigned)(*static_cast<T *volatile *>(&nc->RawLastRef()) - p) : 0;
}

template <class T> static __forceinline T &VolatileDynAt(volatile ECBase::ECDynArray<T> *arr, unsigned index)
{
    if (index < VolatileDynSize(arr))
        return const_cast<ECBase::ECDynArray<T> *>(arr)->RawFirst()[index];
    return ECBase::ECDynArray<T>::s_default;
}

struct SmallImage
{
    unsigned char *data;
    unsigned size;
    SmallImage(void *d, unsigned s) : data((unsigned char *)d), size(s)
    {
    }
};

struct TagStringStorage
{
    unsigned char bytes[sizeof(ECBase::ECString)];
    TagStringStorage(ECBase::ECString *tag);
    __forceinline ~TagStringStorage()
    {
        ((ECBase::ECString *)bytes)->~ECString();
    }
};

inline void *operator new(size_t, TagStringStorage &storage) throw()
{
    return storage.bytes;
}

__forceinline TagStringStorage::TagStringStorage(ECBase::ECString *tag)
{
    new (*this) ECBase::ECString(tag->Left(0x40));
}

struct __declspec(align(16)) Align16
{
    float x, y, z, w;
};

struct ModuleIdInfo
{
    char id[32];
    int creator;
    unsigned version;
};

namespace
{
enum FieldTypeCode
{
    kFieldTypeUint8 = 0,
    kFieldTypeSint8 = 1,
    kFieldTypeUint16 = 2,
    kFieldTypeSint16 = 3,
    kFieldTypeUint32 = 4,
    kFieldTypeSint32 = 5,
    kFieldTypeUint64 = 6,
    kFieldTypeSint64 = 7,
    kFieldTypeFloat32 = 8,
    kFieldTypeFloat64 = 9,
    kFieldTypeVector3f = 10,
    kFieldTypeVector4f = 12,
    kFieldTypeQuaternionf = 13,
    kFieldTypeString = 14,
    kFieldTypeColor4f = 15,
    kFieldTypeMatrix4x4f = 16,
    kFieldTypeTlkString = 17
};

} // namespace

namespace Gff4
{
void *__cdecl CopyVector3(void *out, void *block, unsigned int offset);
unsigned int __cdecl DefineWorldMapStruct(RootedFile *file);
unsigned int __cdecl DefineMapLocationStruct(RootedFile *file);
unsigned int __cdecl DefineModuleStruct(RootedFile *file);
} // namespace Gff4

static __forceinline unsigned int GetFieldOffset(const Gff4::Field *field)
{
    return field->offset;
}

static __forceinline void AddFieldInline(Gff4::Template &t, unsigned int id, unsigned int value)
{
    t.AddField(id, Gff4::FieldType(value));
}

extern CRules *g_rules;
extern Eclipse::IGraphicsInternal *g_graphics;
extern std::vector<ECBase::ECString> g_resourceSourceSkipNames;
extern CClientOptions *g_ClientOptions;

static __forceinline void CopyOrientation(Quaternion &out, const Quaternion &orientation)
{
    out.x = orientation.x;
    out.y = orientation.y;
    out.z = orientation.z;
    out.w = orientation.w;
}

static __forceinline void AddNamedSource(const ECBase::ECString &name, unsigned flag, int priority, void *skip, int p6)
{
    ECResMan::Manager()->AddSource(&name, flag, priority, skip, 0, p6, 0);
}

// From src/World/0x005FE140_CCModule_DropAreaList.cpp
// FUNCTION: 0x005FE140
void CCModule::DropAreaList()
{
    if (areaList != 0)
    {
        delete areaList;
        areaList = 0;
    }
}

// From src/World/0x005FE170_CCModule_CreateAreaList.cpp
// FUNCTION: 0x005FE170
void CCModule::CreateAreaList(ResRef *name)
{
    if (areaList == 0)
    {
        areaList = new CSAreaList(*name);
    }
}

// From src/World/0x005FE200_CCModule_UpdateAreaList.cpp
// FUNCTION: 0x005FE200
void CCModule::UpdateAreaList()
{
    if (areaList != 0)
    {
        if (areaList->UpdateStep() == 0)
        {
            timer->Update();
            return;
        }
    }
}

// From src/World/0x005FE230_CCModule_LoadAreas.cpp
// FUNCTION: 0x005FE230
int CCModule::LoadAreas()
{
    return areaList->LoadAreas();
}

// From src/World/0x005FE240_CCModule_GetDebugString.cpp
// FUNCTION: 0x005FE240
void CCModule::GetDebugString(void *out)
{
    CGameObject::GetDebugString(out);
    *(ECBase::ECString *)out = ((ECBase::ECString *)out)->operator+(L" ResRef:") + name;
}

// From src/Resources/0x005FE2E0_CResIFO_CResIFO.cpp
// FUNCTION: 0x005FE2E0
CResIFO::CResIFO(ResRef *arg) : CResGFF(0x7de, L"IFO ", arg)
{
    strncpy((char *)this + 0x58, "IFO ", 4);
}

extern const unsigned int DAT_00AF0F9C;

extern const unsigned int DAT_00B0577C;

bool dao_emit_Block_comdats(Gff4::Block *b, unsigned int offset, const unsigned int *v, Gff4::Block **child);

// FUNCTION: 0x005FE3E0
void Gff4::Block::WriteVector4AlignedAt(unsigned int offset, __m128 *source)
{
    *(__m128 *)((unsigned char *)this->data + offset) = *source;
}

// From src/World/0x005FE460_CCModule_RestoreStateOnAreas.cpp
// FUNCTION: 0x005FE460
void CCModule::RestoreStateOnAreas()
{
    areaList->RestoreStateOnAreas();
}

// From src/World/0x005FE470_CCModule_CurrentArea.cpp
// FUNCTION: 0x005FE470
CCArea *CCModule::CurrentArea()
{
    CCArea *area = overrideArea;
    if (area == 0 || area->sceneActive == 0)
    {
        CCPlayer *p = g_clientExoApp->player;
        if (p != 0)
        {
            CCCreature *c = p->GetControlledCreature();
            if (c != 0)
            {
                return c->GetArea();
            }
        }
        return 0;
    }
    return area;
}

// From src/Resources/0x005FE630_Gff4_BlockRef_SetVector3.cpp
// FUNCTION: 0x005FE630
void Gff4::BlockRef::SetVector3(unsigned int label, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(label));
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
        if ((t & 0xffff) != 10)
            return;
        block->WriteVector4AlignedAt(GetFieldOffset(field) + blockOffset, (__m128 *)value);
    }
}

float *dao_emit_Gff4_CopyFloatVector3(float *dst, const void *base, int offset);

namespace Gff4
{
unsigned short ReadUInt16At(unsigned char *base, int offset);

}

namespace GraphicsStructures
{
void *__cdecl ReadMatrix4x4(void *out, unsigned char *base, int offset);

}

namespace Gff4
{
// FUNCTION: 0x005FE6A0
void *CopyVector3(void *out, void *file, unsigned int offset)
{
    float *src = (float *)(static_cast<char *>(static_cast<Block *>(file)->data) + offset);
    float *dst = (float *)out;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    return out;
}

} // namespace Gff4

// From src/World/0x005FE800_CCModule_Update.cpp
// FUNCTION: 0x005FE800
int CCModule::Update(float dt)
{
    CCArea *area = CurrentArea();
    if (area != 0)
    {
        area->Update(dt);
    }
    if (armyControl != 0)
    {
        armyControl->UpdateCooldowns(dt);
    }
    return 1;
}

// From src/World/0x005FE840_CCModule_RunEventScript.cpp
// FUNCTION: 0x005FE840
void CCModule::RunEventScript(CScriptEvent *ev, void *script, bool fire)
{
    CScriptEvent *prev = currentEvent;
    currentEvent = ev;
    g_pVirtualMachine->RunScript((ECBase::ECString *)script, CGameObject_data.Get(), 1, ev->type);
    if (fire)
    {
        delete ev;
    }
    currentEvent = prev;
}

static __forceinline EventListener *AsEventListener(EventListenerEntry *entry)
{
    return reinterpret_cast<EventListener *>(entry);
}

static __forceinline CResRef *AsCResRef(ResRef &resRef)
{
    return reinterpret_cast<CResRef *>(&resRef);
}

// From src/World/0x005FE8A0_CCModule_FindEventListener.cpp
// FUNCTION: 0x005FE8A0
EventListenerEntry *CCModule::FindEventListener(unsigned int eventId)
{
    for (unsigned int i = 0;; ++i)
    {
        if (!(i < eventListeners.size()))
            return 0;
        EventListenerEntry *e = (*eventListeners.GetOrDefault(i));
        if (e && AsEventListener(e)->eventType == (int)eventId)
            return e;
    }
}

// FUNCTION: 0x005FE900
int CCModule::OnGameLoaded()
{
    RestoreStateOnAreas();
    unk170 = 1;
    vf64();
    return 0;
}

// NONMATCHING: 37 bytes differ; VC8 C2 sees same-TU Gff4::CopyVector3 (0x005FE6A0) preserves edx and omits push/pop esi (-2 bytes)
// FUNCTION: 0x005FEA20
void *Gff4::Block::ReadVector3Checked(void *out, unsigned int offset, TypeWord typeWord)
{
    if (offset + 0x10 <= this->size)
    {
        CopyVector3(out, this, offset);
        return out;
    }
    float *f = (float *)out;
    f[0] = 0.0f;
    f[1] = 0.0f;
    f[2] = 0.0f;
    return out;
}

struct BlockChildMap : Map<unsigned int, Gff4::Block *>
{
    __declspec(noinline) void BeginInto(Iterator &first) const;

    __declspec(noinline) Iterator Erase(Iterator &current)
    {
        Iterator next;
        if (current.valid)
        {
            current.valid = false;
            next.it = entries.erase(current.it);
            if (next.it != entries.end())
                next.valid = true;
        }
        return next;
    }
};

template <class I> static __forceinline void AssignBlockMapIterator(I &dst, const I &src)
{
    dst.it = src.it;
    dst.valid = src.valid;
}

// From src/Core/0x005FEAD0_ECBase_ECDynArray_GetCount.cpp
// FUNCTION: 0x005FEAD0
unsigned CSAreaList::GetEntryCount()
{
    return entries.InlineSize();
}

void dao_emit_ECDynArray_Elem8_ctor(ECBase::ECDynArray<Elem8> *p, unsigned int count);

// From src/World/0x005FEB00_CCModule_RunEventScripts.cpp
// FUNCTION: 0x005FEB00
void CCModule::RunEventScripts(void *event)
{
    RunEventScript((CScriptEvent *)event, &eventScriptName, false);
    unsigned i = 0;
    int off = 0;
    while (i < extraEventScriptNames.InlineSize())
    {
        ECBase::ECString *p;
        if (i < extraEventScriptNames.InlineSize())
            p = (ECBase::ECString *)((char *)extraEventScriptNames.RawFirst() + off);
        else
            p = &ECBase::ECDynArray<ECBase::ECString>::s_default;
        if (p->size() != 0)
        {
            ECBase::ECString *q;
            if (i < extraEventScriptNames.InlineSize())
                q = (ECBase::ECString *)((char *)extraEventScriptNames.RawFirst() + off);
            else
                q = &ECBase::ECDynArray<ECBase::ECString>::s_default;
            RunEventScript((CScriptEvent *)event, q, false);
        }
        i++;
        off += 0x1c;
    }
    if (event != 0)
    {
        delete (CScriptEvent *)event;
    }
}

namespace
{
struct __declspec(align(4)) StringStorage
{
    wchar_t words[sizeof(ECBase::ECString) / sizeof(wchar_t)];
};

// Both placement paths use the same two string addresses in opposite order.
// Keeping the writes inside construction gives each string its own unwind
// state.
struct SavePlacementString : private ECBase::ECString
{
    __forceinline SavePlacementString(const ECBase::ECString &tag, ECBase::ECString &areaName, Gff4::BlockRef &campaign,
                                      CCObject *obj)
        : ECBase::ECString(tag)
    {
        GameModeController *controller = g_clientExoApp->gameModeController;
        if (controller != 0 && controller->IsLoading() == 1)
        {
            GameMode **modes = g_clientExoApp->gameModeController->modes;
            GameModeLoading *mode = static_cast<GameModeLoading *>(modes[ScriptConst::GM_LOADING]);
            if (mode && mode->state && mode->state->saveKind == 3)
            {
                C2DASource *table = g_rules->gdaStore->FindTable(0x120);
                if (table != 0)
                {
                    table->GetStringByRowId(1, 0x64210c1b, &areaName);
                    table->GetStringByRowId(1, 0x4f978e51, this);
                }
            }
        }
        campaign.SetStringById(Gff4::FieldId::CampaignCIFEntryAreaList, &areaName);
        campaign.SetStringById(Gff4::FieldId::CampaignCIFEntryArea, this);
        campaign.SetVector3(Gff4::FieldId::CampaignCIFEntryPosition, &obj->position);
        campaign.SetVector3(Gff4::FieldId::CampaignCIFEntryOrientation, &obj->orientation);
    }

    __forceinline SavePlacementString(CCModule &module, Gff4::BlockRef &campaign)
        : ECBase::ECString(module.arrival.areaTag)
    {
        campaign.SetStringById(Gff4::FieldId::CampaignCIFEntryArea, this);
        campaign.SetVector3(Gff4::FieldId::CampaignCIFEntryPosition, &module.arrival.position);
        campaign.SetVector3(Gff4::FieldId::CampaignCIFEntryOrientation, &module.arrival.facing);
    }

    __forceinline SavePlacementString(CCModule &module, Gff4::BlockRef &campaign, CCObject *obj,
                                      StringStorage &tagStorage)
        : ECBase::ECString(module.areaList->GetResRef().ToCString())
    {
        CCArea *area = reinterpret_cast<CCArea *>(obj->GetArea()->AsArea());
        reinterpret_cast<SavePlacementString *>(&tagStorage)
            ->SavePlacementString::SavePlacementString(area->tag, *this, campaign, obj);
        reinterpret_cast<SavePlacementString *>(&tagStorage)->~SavePlacementString();
    }

    __forceinline SavePlacementString(CCModule &module, Gff4::BlockRef &campaign, StringStorage &tagStorage)
        : ECBase::ECString(module.arrival.areaResRef.ToCString())
    {
        campaign.SetStringById(Gff4::FieldId::CampaignCIFEntryAreaList, this);
        reinterpret_cast<SavePlacementString *>(&tagStorage)
            ->SavePlacementString::SavePlacementString(module, campaign);
        reinterpret_cast<SavePlacementString *>(&tagStorage)->~SavePlacementString();
    }
};

} // namespace

// FUNCTION: 0x005FEC00
void CCModule::WriteToSave()
{
    Gff4::BlockRef campaign;
    SaveGame *sg = g_clientExoApp->saveGame;
    sg->GetCampaignStruct(&campaign);
    if (campaign.block != 0)
    {
        CGameObject::SaveToStruct(&campaign);
        campaign.SetStringById(Gff4::FieldId::SavegameCampaignResource, &name);
        __declspec(align(4)) wchar_t areaStorage[sizeof(SavePlacementString) / sizeof(wchar_t)];
        StringStorage tagStorage;
        CCPlayer *player = g_clientExoApp->player;
        CCObject *obj = 0;
        if (areaList != 0 && player != 0 && player->GetControlledCreature() != 0)
            obj = player->GetControlledCreature()->GetCreature();
        if (obj != 0 && obj->GetArea() != 0)
        {
            reinterpret_cast<SavePlacementString *>(&areaStorage)
                ->SavePlacementString::SavePlacementString(*this, campaign, obj, tagStorage);
            reinterpret_cast<SavePlacementString *>(&areaStorage)->~SavePlacementString();
        }
        else
        {
            reinterpret_cast<SavePlacementString *>(&tagStorage)
                ->SavePlacementString::SavePlacementString(*this, campaign,
                                                           reinterpret_cast<StringStorage &>(areaStorage));
            reinterpret_cast<SavePlacementString *>(&tagStorage)->~SavePlacementString();
        }
        unsigned int tmp = g_timeBeforeDecay;
        campaign.SetInt32(Gff4::FieldId::SavegameCreatureTimeBeforeDecay, &tmp);
        variableTable.WriteToSave(&campaign);
        Gff4::BlockRef blocks[3];
        Gff4::BlockRef &journalBlock = blocks[2];
        typedef Gff4::BlockRef *(Gff4::BlockRef::*GetStructOutFn)(Gff4::BlockRef *, unsigned int);
        (campaign.*reinterpret_cast<GetStructOutFn>(static_cast<Gff4::BlockRef (Gff4::BlockRef::*)(unsigned int)>(
                       &Gff4::BlockRef::GetStructField)))(&journalBlock, Gff4::FieldId::SavegameJournal);
        if (journalBlock.block != 0 && journal != 0)
            journal->WriteToSave(&journalBlock);
        Gff4::BlockRef &mapBlock = blocks[0];
        (campaign.*reinterpret_cast<GetStructOutFn>(static_cast<Gff4::BlockRef (Gff4::BlockRef::*)(unsigned int)>(
                       &Gff4::BlockRef::GetStructField)))(&mapBlock, Gff4::FieldId::SavegameWorldmap);
        if (mapBlock.block != 0 && worldMap != 0)
            worldMap->WriteToSave(&mapBlock);
        Gff4::BlockRef &armyBlock = blocks[1];
        (campaign.*reinterpret_cast<GetStructOutFn>(static_cast<Gff4::BlockRef (Gff4::BlockRef::*)(unsigned int)>(
                       &Gff4::BlockRef::GetStructField)))(&armyBlock, Gff4::FieldId::SavegamePlotActions);
        if (armyBlock.block != 0 && armyControl != 0)
            armyControl->WriteToSave(&armyBlock);
        g_clientExoApp->groupHostility->SaveHostility(&campaign);
        CAmbientDialogManager::Get()->WriteToSave(&campaign);
    }
}

// From src/World/0x005FF010_CCModule_ReadScriptVariablesFromCifs.cpp
// FUNCTION: 0x005FF010
void CCModule::ReadScriptVariablesFromCifs()
{
    int count = cifs.size();
    if (count > 0)
    {
        for (int i = count - 1; i >= 0; --i)
        {
            Gff4::ImageView v(cifs[i].Data(), cifs[i].Size());
            if (v.IsValid())
            {
                Gff4::StructReader reader;
                v.GetRootStructReader(&reader);
                variableTable.ReadFromListField17000(&reader, 1, false);
            }
        }
    }
}

// From src/World/0x005FF100_CCModule_ReadRimTreesFromCifs.cpp
// FUNCTION: 0x005FF100
void CCModule::ReadRimTreesFromCifs(void *reader)
{
    bool notSame = true;
    ModuleResourceManager *mrm = g_clientExoApp->moduleResourceManager;
    void *root = mrm->rootTree;
    if (root != 0)
    {
        ECBase::ECString text = unk30C.ReadWStringById(Gff4::FieldId::RimTreeNodeTag, ECBase::ECString());
        if (text.EqualsNoCase(mrm->loadedModuleName) == notSame)
            notSame = false;
    }
    if (notSame)
        mrm->ReadTree((Gff4::StructReader *)reader, 0);
    for (unsigned int i = 0; i < cifs.size(); ++i)
    {
        SmallImage v(cifs.GetOrDefault(i)->Data(), cifs.GetOrDefault(i)->Size());
        if (v.data != 0 && v.size > 0x1c && *(unsigned int *)v.data == 0x20464647 &&
            ((unsigned int *)v.data)[1] == 0x302e3456)
        {
            Gff4::StructReader buf;
            ((Gff4::ImageView *)&v)->GetRootStructReader(&buf);
            ECBase::ECString name = cifs.GetOrDefault(i)->GetSourceName();
            name = name.CheckedSubstring(0, name.Find(L"\\", 0));
            mrm->ReadTree(&buf, &name);
        }
    }
}

// From src/World/0x005FF370_CCModule_FindTagIndex.cpp
// FUNCTION: 0x005FF370
unsigned int CCModule::FindTagIndex(const wchar_t *tag)
{
    int size = tagIndex.InlineSize();
    int lo = 0;
    int lastIndex = size - 1;
    int hi = lastIndex;
    while (lo < hi || lo == lastIndex)
    {
        int mid = (lo + hi) >> 1;
        if (wcscmp(tagIndex[mid].name, tag) >= 0)
        {
            if (mid == hi)
                return mid;
            hi = mid;
        }
        else
        {
            lo = mid + 1;
        }
    }
    return lo;
}

// From src/World/0x005FF450_CCModule_ForScript_GetObjectByTag.cpp
// FUNCTION: 0x005FF450
int CCModule::ForScript_GetObjectByTag(ECBase::ECString *tag, int offset)
{
    ECBase::ECString s = tag->Left(0x40);
    const wchar_t *p = s.c_str();
    unsigned idx = FindTagIndex(p);
    idx += offset;
    if (DynArrayIsValid(tagIndex, idx))
    {
        if (((ECBase::ECString *)&s)->operator==((const wchar_t *)&DynArrayGetNoCheck(tagIndex, idx)))
        {
            return ((TagIndexEntry *)tagIndex.At(idx))->objectId;
        }
    }
    return -1;
}

// From src/World/0x005FF580_CCModule_GetObjectIdByTag.cpp
// FUNCTION: 0x005FF580
int CCModule::GetObjectIdByTag(ECBase::ECString *tag, unsigned objectType, unsigned skip)
{
    TagStringStorage storage(tag);
    ECBase::ECString &s = *(ECBase::ECString *)storage.bytes;
    CGameObjectArray *objects = 0;
    const wchar_t *p = s.c_str();
    unsigned index = FindTagIndex(p);
    volatile unsigned skipLeft = skip;
    for (; DynArrayIsValid(tagIndex, index); ++index)
    {
        if (!s.EqualsNoCase(DynArrayGetNoCheck(tagIndex, index).name))
            break;
        if (!objects)
            objects = g_clientExoApp->objectArray;
        int obj;
        if (objects->GetGameObject(DynArrayGetNoCheck(tagIndex, index).objectId, &obj) == DAT_00B59409 &&
            objectType == ((CGameObject *)obj)->objectType)
        {
            if (!(unsigned &)skipLeft)
                return ((TagIndexEntry *)tagIndex.At(index))->objectId;
            --(unsigned &)skipLeft;
        }
    }
    return -1;
}

// FUNCTION: 0x005FF740
void CCModule::ReleaseResources()
{
    res.Release();
    for (unsigned i = 0; i < cifs.size(); ++i)
    {
        cifs[i].Release();
    }
}

// From src/Resources/0x005FF7A0_Gff4_BlockRef_ReadVector3ById.cpp
// FUNCTION: 0x005FF7A0
void *Gff4::BlockRef::ReadVector3ById(void *out, unsigned int label, void *defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(label));
    if (field != 0)
    {
        block->ReadVector3Checked(out, blockOffset + GetFieldOffset(field),
                                  reinterpret_cast<const TypeWord &>(field->typeWord));
        return out;
    }
    float *o = (float *)out;
    float *d = (float *)defaultValue;
    o[0] = d[0];
    o[1] = d[1];
    o[2] = d[2];
    return out;
}

// From src/World/0x005FF850_CCModule_EventHandler.cpp
// FUNCTION: 0x005FF850
void CCModule::EventHandler(int type, int a2, void **p, int a4, int a5)
{
    if (type == 1)
    {
        if (p != 0)
        {
            g_pVirtualMachine->RunScriptSituation(p, CGameObject_data.Get(), 1);
        }
    }
    else if (p != 0)
    {
        RunEventScripts(p);
    }
}

// FUNCTION: 0x005FF890
int CCModule::GetWaypointIdByTag(void *tag)
{
    return GetObjectIdByTag((ECBase::ECString *)(tag), DAT_00B59402, 0);
}

// FUNCTION: 0x005FF8B0
bool CCModule::ReadFromSave()
{
    bool result = false;
    if (g_clientExoApp->saveGame != 0)
    {
        Gff4::BlockRef saveStruct;
        g_clientExoApp->saveGame->GetCampaignStruct(&saveStruct);
        if (saveStruct.block != 0)
        {
            ECBase::ECString defaultArea(arrival.areaResRef.ToCString());
            AsCResRef(arrival.areaResRef)
                ->SetFromWString(saveStruct.GetStringById(Gff4::FieldId::CampaignCIFEntryAreaList, defaultArea));
            ECBase::ECString defaultTag(arrival.areaTag);
            arrival.areaTag = saveStruct.GetStringById(Gff4::FieldId::CampaignCIFEntryArea, defaultTag);
            unsigned int tmp;
            Math::Vector4f v;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            arrival.position = *(Math::Vector4f *)saveStruct.ReadVector3ById(
                &Math::Vector4f(), Gff4::FieldId::CampaignCIFEntryPosition, &v);
            v.x = 1.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            arrival.facing = *(Math::Vector4f *)saveStruct.ReadVector3ById(
                &Math::Vector4f(), Gff4::FieldId::CampaignCIFEntryOrientation, &v);
            if (!saveStruct.IsFieldUnset(Gff4::FieldId::SavegameCreatureTimeBeforeDecay))
            {
                tmp = g_timeBeforeDecay;
                g_timeBeforeDecay = saveStruct.GetRawDword(Gff4::FieldId::SavegameCreatureTimeBeforeDecay, &tmp);
            }
            else
            {
                g_timeBeforeDecay = 60000;
            }
            variableTable.ReadFromSave(&saveStruct, 0, true);
            GroupHostility *hostility = g_clientExoApp->groupHostility;
            hostility->Load(saveStruct);
            Gff4::BlockRef journalStruct = saveStruct.GetStructField(Gff4::FieldId::SavegameJournal);
            if (journalStruct.block != 0 && journal != 0)
                journal->ReadFromSave(&journalStruct);
            Gff4::BlockRef worldMapStruct = saveStruct.GetStructField(Gff4::FieldId::SavegameWorldmap);
            if (worldMapStruct.block != 0 && worldMap != 0)
                worldMap->ReadFromSave(&worldMapStruct);
            Gff4::BlockRef armyStruct = saveStruct.GetStructField(Gff4::FieldId::SavegamePlotActions);
            if (armyStruct.block != 0 && armyControl != 0)
                armyControl->ReadFromSave(&armyStruct);
            tmp = 0;
            ECBase::ECString savedName = saveStruct.GetStringById(Gff4::FieldId::SavegameCampaignResource,
                                                                  *reinterpret_cast<const ECBase::ECString *>(&tmp));
            if (savedName != &g_emptyString)
                result = true;
            CAmbientDialogManager::Get()->ReadFromSave(&saveStruct);
        }
    }
    return result;
}

// FUNCTION: 0x005FFD50
void CCModule::UnregisterEventListener(void *listener, int eventId)
{
    void *pvVar1 = FindEventListener(eventId);
    if (pvVar1 != 0)
    {
        eventId = (int)listener;
        reinterpret_cast<ECBase::ECDynArray<unsigned int> *>((char *)pvVar1 + 4)
            ->RemoveValue(reinterpret_cast<const unsigned int &>(eventId));
    }
}

// From src/World/0x005FFE90_CCModule_IsEventEnabled.cpp
// FUNCTION: 0x005FFE90
bool CCModule::IsEventEnabled(unsigned int eventType)
{
    return disabledEvents.count(*(int *)&eventType) == 0;
}

// From src/World/0x00600270_CCModule_RemoveNamedSlot.cpp
// FUNCTION: 0x00600270
int CCModule::RemoveNamedSlot(ECBase::ECString *tag, unsigned objectId)
{
    unsigned index;
    if (tag->size() <= 0x40)
    {
        index = FindTagIndex(tag->c_str());
    }
    else
    {
        index = FindTagIndex(tag->Left(0x40).c_str());
    }

    // Preserve the independent size and bounds reads emitted by the game.
    volatile ECBase::ECDynArray<TagIndexEntry> *arr = &tagIndex;
    for (; index < VolatileDynSize(arr); ++index)
    {
        if (VolatileDynAt(arr, index).objectId == (int)objectId)
            break;
    }
    if (index < VolatileDynSize(arr))
    {
        TagIndexEntry *entry = &VolatileDynAt(arr, index);
        if (!wcsncmp(tag->c_str(), entry->name, 0x40))
        {
            tagIndex.RemoveAt(index);
            return 1;
        }
    }
    return 0;
}

// From src/World/0x00600A40_CCModule_ForScript_DoAreaTransition.cpp
// FUNCTION: 0x00600A40
bool CCModule::ForScript_DoAreaTransition(ArrivalPoint *arrival)
{
    bool found = false;
    if (areaMap.map.find(arrival->areaTag) == areaMap.map.end())
    {
        for (unsigned int i = 0; i < addInAreaMaps.size(); ++i)
        {
            AreaListEntry &row = addInAreaMaps[i];
            if (row.map.find(arrival->areaTag) != row.map.end())
            {
                found = true;
            }
        }
        if (!found)
        {
            return false;
        }
    }
    GameModeLoadingData *data = new GameModeLoadingData(7, arrival);
    g_clientExoApp->SetGameMode(ScriptConst::GM_LOADING, 1, data);
    return true;
}

// From src/World/0x00600BD0_CCModule_GetAreaRowByTag.cpp
// FUNCTION: 0x00600BD0
Gff4::StructReader CCModule::GetAreaRowByTag(ECBase::ECString tag)
{
    Gff4::StructReader result;
    result.image = 0;
    result.imageSize = 0;
    result.dataPtr = 0;

    if (areaMap.map.find(tag) != areaMap.map.end())
    {
        int idx = areaMap.GetOrDefault(tag);
        if (idx != -1)
        {
            result = areaListReader.GetStructElement((unsigned int)idx);
        }
    }
    else
    {
        for (unsigned int i = 0; i < addInAreaMaps.size(); ++i)
        {
            AreaListEntry &row = addInAreaMaps[i];
            if (row.map.find(tag) != row.map.end())
            {
                int idx = addInAreaMaps[i].GetOrDefault(tag);
                Gff4::StructReader found;
                found = unk32C[i].GetStructElement((unsigned int)idx);
                return found;
            }
        }
    }
    return result;
}

// From src/World/0x00601610_CCModule_SetEventEnabled.cpp
// FUNCTION: 0x00601610
void CCModule::SetEventEnabled(int eventId, int bEnable)
{
    if (bEnable == 0)
    {
        disabledEvents.insert(eventId);
        return;
    }
    disabledEvents.erase(eventId);
}

#pragma inline_depth(2)

// From src/World/0x00601860_CCModule_GetObjectsInAreaByTag.cpp
// FUNCTION: 0x00601860
void CCModule::GetObjectsInAreaByTag(ECBase::ECString *tag, int typeId, std::vector<unsigned int> *out)
{
    ECBase::ECString *savedTag = tag;
    std::vector<unsigned int> *savedOut = out;
    ECBase::ECString s = savedTag->Left(0x40);
    const wchar_t *str = s.c_str();
    unsigned i = FindTagIndex(str);
    int off = i * 0x88;
    while (i < tagIndex.InlineSize() &&
           (ECBase::ECString((i < tagIndex.InlineSize() ? (TagIndexEntry *)((char *)tagIndex.RawFirst() + off)
                                                        : &ECBase::ECDynArray<TagIndexEntry>::s_default)
                                 ->name)) == *tag)
    {
        TagIndexEntry *e = (i < tagIndex.InlineSize()) ? (TagIndexEntry *)((char *)tagIndex.RawFirst() + off)
                                                       : &ECBase::ECDynArray<TagIndexEntry>::s_default;
        CCObject *obj = g_clientExoApp->GetObjectById(e->objectId);
        if (obj && (int)obj->GetArea() == typeId)
        {
            TagIndexEntry *e2 = (i < tagIndex.InlineSize()) ? (TagIndexEntry *)((char *)tagIndex.RawFirst() + off)
                                                            : &ECBase::ECDynArray<TagIndexEntry>::s_default;
            out->push_back(*(const unsigned int *)&e2->objectId);
        }
        ++i;
        off += 0x88;
    }
}

// FUNCTION: 0x00601BA0 ECBase::ECDynArray<Gff4::ListReader>::ECDynArray
// the default element is all zero words
namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<Gff4::ListReader> &v, unsigned int n)
{
    Gff4::ListReader zero(0, 0, 0, 0);
    v.resize(n, zero);
}
} // namespace ECBase

// FUNCTION: 0x00601D00
void CCModule::RegisterEventListener(unsigned int listener, int eventType)
{
    EventListenerEntry *entry = FindEventListener(eventType);
    if (entry == 0)
    {
        entry = reinterpret_cast<EventListenerEntry *>(new EventListener());
        AsEventListener(entry)->eventType = eventType;
        for (unsigned int i = 0; i < eventListeners.size(); ++i)
        {
            EventListenerEntry *cur = eventListeners[i];
            if (cur != 0 && eventType < AsEventListener(cur)->eventType)
            {
                eventListeners.InsertAt(entry, i);
                goto done;
            }
        }
        eventListeners.push_back(entry);
    }
done:
    AsEventListener(entry)->objects.push_back(listener);
}

static __forceinline void ReadListener(CCModule *self, EventListener *listener, unsigned &element)
{
    EventListener *entry = listener;
    listener->ReadFromGff3((CResGFF *)self, &element);
    std::vector<EventListener *> *entries = reinterpret_cast<std::vector<EventListener *> *>(&self->eventListeners);
    entries->push_back(entry);
}

// From src/World/0x00601E40_CCModule_LoadModuleIFO.cpp
// FUNCTION: 0x00601E40
int CCModule::LoadModuleIFO()
{
    unsigned root;
    int success;
    int eventStruct;
    unsigned element;
    struct
    {
        unsigned handle;
        char label[16];
    } list;
    ECBase::ECString unused;
    ResRef ref;
    ECBase::ECString unused2;

    GetRootStruct(&root);
    ReadFieldVOID(&root, ((ModuleIdInfo *)idInfo)->id, 32, "Mod_ID", &success, 0);
    ((ModuleIdInfo *)idInfo)->creator = ReadFieldINT(&root, "Mod_Creator_ID", &success, 0);
    ((ModuleIdInfo *)idInfo)->version = ReadFieldDWORD(&root, "Mod_Version", &success, 0);

    ECBase::ECString minVersion = ReadFieldCExoString(&root, "Mod_MinGameVer", &success, L"");
    if (success == 1 && minVersion > "1.30")
    {
        return 34;
    }

    AsCResRef(startMovie)
        ->CopyLowered((const CResRef &)ReadFieldCResRef(&root, "Mod_StartMovie", &success, CResRef("")));
    ECBase::ECString modTag = ReadFieldCExoString(&root, "Mod_Tag", &success, L"");
    tag = modTag.ToIdentifier();
    AsCResRef(arrival.areaResRef)
        ->CopyLowered((const CResRef &)ReadFieldCResRef(&root, "Mod_Entry_ArLst", &success, CResRef("")));
    ResRef entryArea = ReadFieldCResRef(&root, "Mod_Entry_Area", &success, CResRef(""));
    entryArea.ToString(&arrival.areaTag);

    arrival.position.x = ReadFieldFLOAT(&root, "Mod_Entry_X", &success, 0.0f);
    arrival.position.y = ReadFieldFLOAT(&root, "Mod_Entry_Y", &success, 0.0f);
    arrival.position.z = ReadFieldFLOAT(&root, "Mod_Entry_Z", &success, 0.0f);
    arrival.facing.x = ReadFieldFLOAT(&root, "Mod_Entry_Dir_X", &success, 0.0f);
    arrival.facing.y = ReadFieldFLOAT(&root, "Mod_Entry_Dir_Y", &success, 0.0f);
    if (!success)
    {
        arrival.facing.x = 1.0f;
        arrival.facing.y = 0.0f;
    }
    xpScale = ReadFieldBYTE(&root, "Mod_XPScale", &success, 10);

    GetStruct(&eventStruct, &root, "EventScripts");
    GetList(&list, (unsigned *)&eventStruct, "EnabledEvents");
    for (int i = 0; i < (int)GetListCount(&list); ++i)
    {
        GetListElement(&element, &list.handle, i);
        int id = ReadFieldINT(&element, "EventId", &success, 0);
        disabledEvents.insert(--disabledEvents.end(), id);
    }

    GetList(&list, (unsigned *)&eventStruct, "EventListeners");
    for (int j = 0; j < (int)GetListCount(&list); ++j)
    {
        GetListElement(&element, &list.handle, j);
        ReadListener(this, new EventListener, element);
    }

    variableTable.ReadFromGff3((CResGFF *)this, (unsigned int)&root, 1, false);
    ResRef entryScript = ReadFieldCResRef(&root, "Mod_Entry_Script", &success, CResRef(""));
    entryScript.ToString(&eventScriptName);
    ResRef entryClientScript = ReadFieldCResRef(&root, "Mod_Entry_Client_Script", &success, CResRef(""));
    entryClientScript.ToString(&clientEventScriptName);

    GetList(&list, &root, "Mod_CacheNSSList");
    ECBase::ECString script;
    for (int k = 0; k < (int)GetListCount(&list); ++k)
    {
        GetListElement((unsigned *)&eventStruct, &list.handle, k);
        ReadFieldCResRef((unsigned *)&eventStruct, "ResRef", &success, CResRef("")).ToString(&script);
        CVirtualMachine *vm = g_pVirtualMachine;
        ScriptCache *scriptCache = vm->scriptCache;
        scriptCache->Preload(&script);
    }
    return 0;
}

// FUNCTION: 0x00602650
int CCModule::SetNamedSlot(ECBase::ECString *a, int b)
{
    ECBase::ECString s = a->Left(0x40);
    const wchar_t *tag = s.c_str();
    unsigned int index = FindTagIndex(tag);
    TagIndexEntry e;
    e.objectId = b;
    const wchar_t *p = s.c_str();
    wchar_t *d = e.name;
    wchar_t c;
    do
    {
        c = *p;
        *d = c;
        ++p;
        ++d;
    } while (c != 0);
    if ((int)index < (int)tagIndex.size())
    {
        tagIndex.InsertAt(e, index);
    }
    else
    {
        tagIndex.push_back(e);
    }
    return 1;
}

// FUNCTION: 0x00602780
void CCModule::PreloadCifResources(void *name)
{
    ECBase::ECDynArray<ECBase::ECString> unused;
    if (EclipseGame::Get())
    {
        ECBase::ECDynArray<ECBase::ECString> names;
        EclipseGame::Get()->GetAddInManager()->CollectEnabledAddInNames(*(ECBase::ECString *)name, 1, names);
        unsigned i = 0;
        while (i < names.size())
        {
            {
                Resources r;
                ECBase::ECString str(names[i]);
                str.append(L".cif");
                r = Resources::FindNoWait(str, DAT_00AF0468);
                if (r.resource)
                    cifs.push_back(r);
            }
            ++i;
        }
        if (EclipseGame::Get()->GetOnlineFeatures()->offerMgr)
        {
            ECBase::ECDynArray<ECBase::ECString> offers;
            OnlineFeatures *online = EclipseGame::Get()->GetOnlineFeatures();
            OfferManager *manager = online->offerMgr;
            manager->GetAddInUidsForModule((ECBase::ECString *)name, true, &offers);
            for (unsigned i = 0; i < offers.size(); ++i)
            {
                Resources r;
                ECBase::ECString str(offers[i]);
                str.append(L".cif");
                r = Resources::FindNoWait(str, DAT_00AF0468);
                if (r.resource)
                    cifs.push_back(r);
            }
        }
    }
}

// From src/World/0x00602AF0_CCModule_ForScript_LinkAreaMiniMaps.cpp
// FUNCTION: 0x00602AF0
bool CCModule::ForScript_LinkAreaMiniMaps(const ECBase::ECString &a, const ECBase::ECString &b)
{
    linkedMiniMaps.push_back(std::pair<ECBase::ECString, ECBase::ECString>(a, b));
    return true;
}

// From src/Resources/0x00602B70_ECResMan_ReloadModelInstances.cpp
// FUNCTION: 0x00602B70
unsigned char __stdcall ECResMan::ReloadModelInstances(void *resource)
{
    struct Locals
    {
        int pad[3];
        Quaternion orientation;
        ECBase::ECDynArray<GraphicsStructures::Object *> ids;
        void *key;
        __forceinline Locals(void *p) : ids((key = p, 0))
        {
        }
    } ctx(resource);
    if (!GraphicsStructures::GraphicsStructuresManager::Get()->FindObjectsByModelName(resource, &ctx.ids))
    {
        return 0;
    }
    Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
    int count = ctx.ids.RawFirst() == 0 ? 0 : (ctx.ids.RawLast() - ctx.ids.RawFirst());
    Quaternion &col = ctx.orientation;
    col.x = 0.0f;
    col.y = 0.0f;
    col.z = 0.0f;
    col.w = 1.0f;
    Math::Vector4f pos;
    pos.w = 1.0f;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ECBase::ECString name;
    for (int i = 0; i < count; ++i)
    {
        Graphics::IBaseObject *obj;
        GraphicsStructures::Object **entry;
        GraphicsStructures::Object **first = ctx.ids.RawFirst();
        unsigned size = first ? ctx.ids.RawLast() - first : 0;
        if ((unsigned)i < size)
            entry = first + i;
        else
            entry = &ECBase::ECDynArray<GraphicsStructures::Object *>::s_default;
        obj = reinterpret_cast<Graphics::IBaseObject *>(*entry);
        pos = obj->GetPlace();
        CopyOrientation(col, obj->GetOrientation());
        name = *static_cast<const ECBase::ECString *>(obj->slot02());
        if (scene)
            scene->RemoveObject(obj, false);
        GraphicsStructures::GraphicsStructuresManager::Get()->UnregisterObject(obj);
        delete obj;
        Graphics::IBaseObject *n = static_cast<Graphics::IBaseObject *>(
            GraphicsStructures::GraphicsStructuresManager::Get()->CreateObjectFromArgs(ctx.key, &name, -1, -1, 0,
                                                                                       &g_emptyString, &g_emptyString));
        if (n)
        {
            n->SetPlace(&pos);
            n->SetOrientation(&col);
            scene->AddObject(n, true);
        }
    }
    return 1;
}

// Keep the VC8 map copy constructor out of line at 0x006017D0.
#pragma inline_depth(1)

template <>
__forceinline WStringMap<int>::WStringMap(const WStringMap &other)
    : map(other.map), name(other.name), defaultValue(other.defaultValue)
{
}

// FUNCTION: 0x00602DC0
CCModule::AreaListEntry::AreaListEntry(const AreaListEntry &other) : WStringMap<int>(other)
{
}

#pragma inline_depth()

// FUNCTION: 0x00602EF0
unsigned int __cdecl Gff4::DefineModuleStruct(RootedFile *file)
{
    Template t(0x55444f4d);
    CGameObject::DefineObjectIdField(&t, file);
    AddFieldInline(t, Gff4::FieldId::SavegameCampaignResource, kFieldTypeString);
    AddFieldInline(t, Gff4::FieldId::CampaignCIFEntryAreaList, kFieldTypeString);
    AddFieldInline(t, Gff4::FieldId::CampaignCIFEntryArea, kFieldTypeString);
    AddFieldInline(t, Gff4::FieldId::CampaignCIFEntryPosition, kFieldTypeVector3f);
    AddFieldInline(t, Gff4::FieldId::CampaignCIFEntryOrientation, kFieldTypeVector3f);
    AddFieldInline(t, Gff4::FieldId::SavegameCreatureTimeBeforeDecay, kFieldTypeSint32);
    ScriptVariableTable::DefineSaveStruct(&t, file);
    GroupHostility::Save(&t, file);
    AddFieldInline(t, Gff4::FieldId::SavegameJournal, Journal::DefineSaveStruct(file) | 0x40000000);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmap, DefineWorldMapStruct(file) | 0x40000000);
    AddFieldInline(t, Gff4::FieldId::SavegamePlotActions, ArmyControl::SaveSchema(file) | 0x40000000);
    CAmbientDialogManager::DefineSaveStruct(&t, file);
    return file->AddTemplate(&t);
}

namespace Gff4
{
unsigned int __cdecl DefineWorldMapStruct(RootedFile *schemaBuilder);

unsigned int __cdecl DefineMapLocationStruct(RootedFile *schemaBuilder);

} // namespace Gff4

// From src/World/0x00603090_CCModule_OpenCampaignCif.cpp
// FUNCTION: 0x00603090
void CCModule::OpenCampaignCif(const ECBase::ECString &name)
{
    ECBase::ECString local2c(name);
    local2c.RemoveInvalidCharacters(true, false, false);
    local2c.append(L".cif");
    res = Resources::FindNoWait(local2c, DAT_00AF0468);
    if (res.resource == 0)
    {
        local2c.Assign(L"campaign.cif");
        res.Release();
        res = Resources::FindNoWait(local2c, DAT_00AF0468);
    }
    PreloadCifResources((void *)&name);
}

// This call site passes the module in ECX. The shared implementation uses only
// the stack argument.
typedef unsigned char(__thiscall *ReloadModelFn)(CCModule *, void *);

// FUNCTION: 0x006031C0
void __cdecl ECResMan::ReloadChangedResources(bool flag)
{
    ECBase::ECDynArray<ECBase::ECString> names(0);
    names.push_back(L"PATCH:");
    names.push_back(L"ADDINS:");
    names.push_back(L"BUILD_ADDINS:");
    reinterpret_cast<AddInsManager *>(EclipseGame::Get())->LoadAddInsXml(flag);
    if (flag && EclipseGame::Get())
    {
        OnlineFeatures *online = EclipseGame::Get()->GetOnlineFeatures();
        online->RefreshEntitlements();
    }
    ECBase::ECDynArray<ECBase::ECString> *changed =
        static_cast<ECBase::ECDynArray<ECBase::ECString> *>(Manager()->RescanDirectorySources(&names));
    if (changed)
    {
        bool reloadTextures = false;
        ECBase::ECString name;
        ECBase::ECString ext;
        const unsigned int count = changed->InlineSize();
        for (unsigned int i = 0; i < count; ++i)
        {
            name = (*changed)[i];
            unsigned int pos = name.find(L'.', 0);
            if (pos != ECBase::ECString::npos)
            {
                ext = name.CheckedSubstring(pos + 1, 3);
                if (ext == L"msh" || ext == L"mmh" || ext == L"phy" || ext == "skl")
                {
                    name = name.Left(pos);
                    if (g_clientExoApp && g_clientExoApp->GetModule())
                    {
                        ReloadModelFn reload = reinterpret_cast<ReloadModelFn>(&ECResMan::ReloadModelInstances);
                        reload(g_clientExoApp->GetModule(), &name);
                    }
                }
                else if (ext == L"dds" || ext == L"xds" || ext == L"tga")
                {
                    reloadTextures = true;
                }
                else
                {
                    (void)(ext == L"gda");
                }
            }
        }
        delete changed;
        if (reloadTextures == true)
        {
            TexManager::TextureManager *tm = TexManager::TextureManager::Get();
            tm->ReloadTextures(false);
        }
        if (g_rules)
        {
            g_rules->gdaStore->LoadEnvironmentTables();
            g_rules->gdaStore->Load();
        }
        if (EclipseGame::Get() && EclipseGame::Get()->GetOnlineFeatures()->offerMgr)
        {
            EclipseGame::Get()->GetOnlineFeatures()->offerMgr->ReloadOffers();
        }
        if (g_clientExoApp && g_clientExoApp->GetModule())
        {
            if (CSAreaList *area = g_clientExoApp->GetModule()->areaList)
            {
                area->CollectPRCScripts();
                area->RunPRCScripts();
            }
        }
    }
}

namespace SpellRimSlots
{
void ReleaseAll();

}

// The game calls the GetTickCount import thunk directly.
extern "C" unsigned long __stdcall GetTickCount();

__forceinline ArrivalPoint::~ArrivalPoint()
{
}

// FUNCTION: 0x00603E70
CCModule::~CCModule()
{
    ECBase::ECString msg;
    ECBase::ECString::Format(&msg, L"%u", GetTickCount() - loadTickCount);
    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414D45, 0x54525354, &msg, 0);
    if (overrideArea)
    {
        delete overrideArea;
        overrideArea = 0;
    }
    g_pVirtualMachine->scriptCache->preloaded.Clear();
    DropAreaList();
    if (g_clientExoApp)
    {
        CCPlayer *player = g_clientExoApp->player;
        if (player)
            player->DestroyParty();
    }
    if (field_0x498)
    {
        delete field_0x498;
        field_0x498 = 0;
    }
    if (armyControl)
    {
        delete armyControl;
        armyControl = 0;
    }
    if (journal)
    {
        delete journal;
        journal = 0;
    }
    if (worldMap)
    {
        delete worldMap;
        worldMap = 0;
    }
    if (timer)
    {
        delete timer;
        timer = 0;
    }
    if (currentEvent)
    {
        delete currentEvent;
        currentEvent = 0;
    }
    if (redirectedEvent)
    {
        delete redirectedEvent;
        redirectedEvent = 0;
    }
    name = "";
    if (idInfo)
        ::operator delete(idInfo);
    ReleaseResources();
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    objects->RemoveObject(CGameObject_data.Get());
    SpellRimSlots::ReleaseAll();
    Multithreading::SynchSafeDeleteQueue::Get()->DeleteUnreferenced(true);
    ECResMan::Manager()->SweepClosedSources(true);
    GdaTables::ClearAnimNames();
    {
        ECBase::ECDynArray<unsigned int> ids(0);
        if (WorldDatabase::Get()->GetObjectIds(ids))
        {
            for (unsigned int i = 0; i < ids.size(); ++i)
            {
                CCObject *obj = g_clientExoApp->GetObjectById(ids[i]);
                if (obj)
                    delete obj;
            }
        }
    }
}

// From src/Game/0x006042C0_CGameObject_ReadFields.cpp
// FUNCTION: 0x006042C0
int CGameObject::ReadFields(CResGFF *gff, unsigned int *gffStruct, unsigned int flags)
{
    return 1;
}

// From src/World/0x00604410_CCModule_CCModule.cpp
// FUNCTION: 0x00604410
CCModule::CCModule(ECBase::ECString n)
    : CGameObject(DAT_00B593FA, -1), CResIFO(static_cast<ResRef *>(CResRef("CAMPAIGN"))), hasCampaignCif(false),
      eventListeners(0), tagIndex(0), extraEventScriptNames(0), unk278(0), areaMap(-1), addInAreaMaps(0),
      unk30C(0, 0, 0), areaListReader(0, 0, 0, 0), unk32C(0), unk33C(-1), linkedMiniMaps(0), cifs(0), worldMap(0),
      journal(0), armyControl(0), field_0x498(0)
{
    idInfo = ::operator new(0x28);
    arrival.areaTag.Assign(L"");
    AsCResRef(arrival.areaResRef)->SetFromWideCString(L"");
    arrival.waypointTag.Assign(L"");
    Align16 v;
    v.x = 0.0;
    v.y = 0.0;
    v.z = 0.0;
    _mm_store_ps(&arrival.facing.x, _mm_load_ps(&v.x));
    v.x = 0.0;
    v.y = 0.0;
    v.z = 0.0;
    _mm_store_ps(&arrival.position.x, _mm_load_ps(&v.x));
    name = n;
    flag194 = 1;
    unk170 = 1;
    unk195 = 2;
    xpScale = 10;
    unk480 = 0;
    unk484 = 0;
    if (g_clientExoApp->saveGame)
    {
        Gff4::BlockRef b;
        g_clientExoApp->saveGame->GetCampaignStruct(&b);
        if (b.block)
        {
            unsigned int defId = CGameObject_data.Get();
            CGameObject_data.Set(b.GetRawDword(Gff4::FieldId::ObjectID, &defId));
        }
    }
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    CGameObject_data.Set(objects->AddObject(CGameObject_data.Get(), reinterpret_cast<GameObject *>(this)));
    currentEvent = 0;
    redirectedEvent = 0;
    overrideArea = 0;
    areaList = 0;
    timer = new ObjectTimer;
    worldMap = new WorldMap;
    journal = new Journal;
    armyControl = new ArmyControl;
    field_0x498 = new TutorialControl;
}

__forceinline CCModule::AreaListEntry::AreaListEntry() : WStringMap<int>(0)
{
}

static __forceinline unsigned int ListCount(const Gff4::ListReader &list)
{
    return list.first ? *list.first : 0;
}

static __forceinline int ListOffset(const Gff4::StructReader &reader, const Gff4::Field &field)
{
    return *reinterpret_cast<const int *>(reader.dataPtr + field.offset);
}

static __forceinline Gff4::ListReader ReadAreaList(Gff4::StructReader &reader)
{
    Gff4::ListReader out;
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(Gff4::FieldId::RimTreeChildList);
    int offset;
    if (field && (offset = ListOffset(reader, *field)) != -1)
    {
        unsigned int type = static_cast<unsigned short>(field->typeWord);
        Gff4::ImageHeader *header = reader.image;
        unsigned int size = reader.imageSize;
        // HACK(0x006048B0): the sum is a named local stored after the phantom compare below, so it is a colouring
        // candidate written in this block (it ends CON(-1)'s split region here; CON(-1) is esi as in the exe).
        char *list = reinterpret_cast<char *>(header) + header->dataBase + offset; // HACK(0x006048B0): named sum
        out.imageSize = size;
        // HACK(0x006048B0): phantom compare with identical arms. It reaches register allocation (offset and type
        // become candidates, offset is coloured ecx and type edx, the reader's dataPtr load is left to edi so the
        // constant 0 is split and kept in edx here, as in the exe) and the arms are merged afterwards: no bytes.
        if (static_cast<unsigned int>(offset) == type) // HACK(0x006048B0): phantom compare
        {
            out.imageAddress = reinterpret_cast<unsigned int>(header);
            out.elementType = type;
        }
        else // HACK(0x006048B0): identical arm, merged after colouring
        {
            out.imageAddress = reinterpret_cast<unsigned int>(header);
            out.elementType = type;
        }
        out.base = list;
    }
    else
    {
        out.listAddress = 0;
        out.imageAddress = 0;
        out.imageSize = 0;
        out.elementType = ~0u;
    }
    return out;
}

static __forceinline Gff4::ListReader ReadAreaNames(Gff4::StructReader &reader)
{
    Gff4::ListReader result;
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(Gff4::FieldId::RimTreeChildList);
    int offset;
    if (field && (offset = ListOffset(reader, *field)) != -1)
    {
        unsigned int type = static_cast<unsigned short>(field->typeWord);
        Gff4::ImageHeader *header = reader.image;
        unsigned int size = reader.imageSize;
        result.base = reinterpret_cast<char *>(header) + header->dataBase + offset;
        result.imageAddress = reinterpret_cast<unsigned int>(header);
        result.imageSize = size;
        result.elementType = type;
    }
    else
    {
        result.first = 0;
        result.imageAddress = 0;
        result.imageSize = 0;
        result.elementType = ~0u;
    }
    return result;
}

// NONMATCHING: 31 bytes differ; register choice and store order in the inlined ReadAreaList found arm (header/sum/size in esi/eax/edi, exe eax/esi/eax) and four scratch-register picks after it
// FUNCTION: 0x006048B0
void CCModule::ReadCifAreaLists()
{
    for (unsigned int i = 0; i < cifs.size(); ++i)
    {
        Gff4::ImageView image(cifs[i].Data(), cifs[i].Size());
        if (!image.IsValid())
            continue;
        Gff4::StructReader root;
        image.GetRootStructReader(&root);
        CResRef eventScript(root.ReadWStringById(Gff4::FieldId::CampaignCIFEntryScript, ECBase::ECString()));
        if (eventScript.IsNotEmpty())
        {
            ECBase::ECString name;
            static_cast<ResRef *>(eventScript)->ToString(&name);
            extraEventScriptNames.push_back(name);
        }
        CResRef clientScript(root.ReadWStringById(Gff4::FieldId::CampaignCIFEntryClientScript, ECBase::ECString()));
        if (clientScript.IsNotEmpty())
        {
            ECBase::ECString name;
            static_cast<ResRef *>(clientScript)->ToString(&name);
            unk278.push_back(name);
        }
        Gff4::StructReader area =
            root.GetStructField(root.GetTemplateView().FindFieldById(Gff4::FieldId::RimTreeRootNode));
        unk32C.push_back(ReadAreaList(area));
        unsigned int listIndex = unk32C.size() - 1;
        unsigned int count = ListCount(unk32C[listIndex]);
        AreaListEntry areaMapEntry;
        for (unsigned int j = 0; j < count; ++j)
        {
            Gff4::StructReader item = unk32C[listIndex].GetStructElement(j);
            if (item.dataPtr)
            {
                Gff4::ListReader names = ReadAreaNames(item);
                // HACK(0x006048B0): the loop test is written out so that its exit side can hold a dead block.
                for (unsigned int k = 0;; ++k) // HACK(0x006048B0): loop test moved into the body, see below
                {
                    if (!(k < ListCount(names)))
                    {
                        // HACK(0x006048B0): repeated loop test, never true. It reaches register allocation and is
                        // deleted afterwards (emits nothing). The 64-bit divide-with-remainder helper returns its
                        // remainder in ebx:ecx, so the byte-sized EH-state constants 3/7 start with an empty
                        // register set and are split into block pieces before colouring (mov ebx,3 / mov bl,7,
                        // listIndex spilled to [esp+0x40] and kept in ebx, ebp = this), as in the exe. The goto
                        // leaves the j loop so listIndex needs no reload here (its spill slot keeps 2 references).
                        if (k < ListCount(names)) // HACK(0x006048B0): dead block, see above
                        {
                            unsigned __int64 *p = reinterpret_cast<unsigned __int64 *>( // HACK(0x006048B0): dead block
                                &ECBase::ECDynArray<Gff4::ListReader>::s_default);
                            unsigned __int64 a = p[0], b = p[1]; // HACK(0x006048B0): dead block
                            p[2] = a / b;                        // HACK(0x006048B0): dead block
                            p[3] = a % b;                        // HACK(0x006048B0): dead block
                            // HACK(0x006048B0): two extra reads of names give it 12 pack-time references (more
                            // than the 11 of the ListReader temporary), so names is packed at [esp+0x20] and the
                            // temporary at [esp+0x30], as in the exe.
                            p[4] = names.imageSize;   // HACK(0x006048B0): dead block, names references
                            p[5] = names.elementType; // HACK(0x006048B0): dead block, names references
                            goto listsDone;           // HACK(0x006048B0): dead block
                        }
                        break;
                    }
                    Gff4::StructReader entry = names.GetStructElement(k);
                    if (entry.dataPtr)
                        areaMapEntry.Insert(entry.ReadWStringById(Gff4::FieldId::RimTreeNodeTag, ECBase::ECString()),
                                            j);
                }
            }
        }
    listsDone: // HACK(0x006048B0): target of the dead block's goto
        addInAreaMaps.push_back(areaMapEntry);
    }
}

static __forceinline Gff4::Field *CampaignFieldById(Gff4::StructReader &reader, unsigned int id)
{
    Gff4::TemplateView view;
    return reader.GetTemplateView(&view)->FindFieldById(id);
}

static __forceinline Pathfinding::Vector4f ReadCampaignVector(Gff4::StructReader &reader, unsigned int id,
                                                              const Pathfinding::Vector4f &fallback)
{
    Pathfinding::Vector4f out;
    reader.ReadFloatVector3(&out, CampaignFieldById(reader, id), &fallback.x);
    return out;
}

static __forceinline Gff4::StructReader ReadCampaignStruct(Gff4::StructReader &reader, unsigned int id)
{
    return reader.GetStructField(CampaignFieldById(reader, id));
}

static __forceinline Gff4::ListReader ReadCampaignListField(Gff4::StructReader &reader, unsigned int id)
{
    Gff4::ListReader out;
    reader.ReadList(&out, CampaignFieldById(reader, id));
    return out;
}

static __forceinline unsigned int CampaignListCount(const Gff4::ListReader &list)
{
    if (list.first)
        return *list.first;
    return 0;
}

static __forceinline Gff4::ListReader CampaignAreaRows(Gff4::StructReader &row)
{
    Gff4::Field *field = CampaignFieldById(row, 0xcdc);
    if (field)
    {
        int offset = *reinterpret_cast<const int *>(row.dataPtr + field->offset);
        if (offset != -1)
        {
            unsigned int image = reinterpret_cast<unsigned int>(row.image);
            return Gff4::ListReader(image + row.image->dataBase + offset, image, row.imageSize,
                                    (unsigned short)field->typeWord);
        }
    }
    return Gff4::ListReader(0, 0, 0, -1);
}

// FUNCTION: 0x00604E30
void CCModule::LoadCampaignCif()
{
    Gff4::ImageView image;
    unsigned int size = res.Size();
    image.data = res.Data();
    image.size = size;
    if (!image.IsValid())
        return;

    Gff4::StructReader root;
    image.GetRootStructReader(&root);
    AsCResRef(arrival.areaResRef)->SetFromWString(root.ReadWStringById(0x42cc, L""));
    arrival.areaTag = root.ReadWStringById(0x42cd, L"");
    arrival.position = ReadCampaignVector(root, 0x42ce, Pathfinding::Vector4f(0, 0, 0));
    arrival.facing = ReadCampaignVector(root, 0x42cf, Pathfinding::Vector4f(1, 0, 0));
    ReadScriptVariablesFromCifs();
    variableTable.ReadFromListField17000(&root, 1, false);

    CResRef eventName(root.ReadWStringById(0x42d0, ECBase::ECString()));
    static_cast<ResRef *>(eventName)->ToString(&eventScriptName);
    CResRef clientEventName(root.ReadWStringById(0x42d1, ECBase::ECString()));
    static_cast<ResRef *>(clientEventName)->ToString(&clientEventScriptName);
    if (idInfo)
    {
        ::operator delete(idInfo);
        idInfo = 0;
    }

    unk30C = ReadCampaignStruct(root, 0xcda);
    areaListReader = ReadCampaignListField(unk30C, 0xcdc);
    unsigned int count = CampaignListCount(areaListReader);
    for (unsigned int i = 0; i < count; ++i)
    {
        Gff4::StructReader row = areaListReader.GetStructElement(i);
        if (row.dataPtr)
        {
            Gff4::ListReader list = CampaignAreaRows(row);
            for (unsigned int j = 0; j < CampaignListCount(list); ++j)
            {
                Gff4::StructReader item = list.GetStructElement(j);
                if (item.dataPtr)
                    areaMap.Insert(item.ReadWStringById(0xcdd, ECBase::ECString()), i);
            }
        }
    }

    ReadCifAreaLists();
    ReadRimTreesFromCifs(&root);
    g_clientExoApp->RunScriptOnControlledCreature(&clientEventScriptName);
    for (unsigned int k = 0; k < unk278.InlineSize(); ++k)
        g_clientExoApp->RunScriptOnControlledCreature(&unk278[k]);
}

ECBase::ECString s_defaultCharStageName(L"char_stage");

extern ECBase::ECString g_partyPickerName;

static __forceinline unsigned int CountModuleEvents(const std::set<int> &events, const int &key)
{
    return events.count(key);
}

// FUNCTION: 0x00605430
int CCModule::Load()
{
    ECBase::ECString resourceName;
    ResRef resourceRef;
    ECBase::ECString formattedName;

    levelLoaded = 0;
    unsigned char resourceLoaded = Resources::WaitLoaded(&res);
    if (resourceLoaded == 1)
    {
        hasCampaignCif = resourceLoaded != 0;
        unsigned int index = 0;
        while (index < cifs.InlineSize())
        {
            Resources::WaitLoaded(&cifs[index]);
            ++index;
        }
    }
    else if (CResGFF::loaded == 0)
    {
        return 17;
    }

    vf68();
    ECBase::ECString::Format(&formattedName, L"(%u)%ls", CGameObject_data.Get(), name.c_str());
    vf70(formattedName.c_str());
    if (hasCampaignCif)
    {
        LoadCampaignCif();
    }
    else
    {
        int result = LoadModuleIFO();
        if (result != 0)
        {
            return result;
        }
    }

    if (CountModuleEvents(disabledEvents, ScriptConst::EVENT_TYPE_MODULE_LOAD) == 0)
    {
        CScriptEvent *event = new CScriptEvent();
        event->type = ScriptConst::EVENT_TYPE_MODULE_LOAD;
        unsigned int id = CGameObject_data.Get();
        unsigned int other = CGameObject_data.Get();
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, other, id, 10, event);
    }

    GroupHostility &hostility = *g_clientExoApp->groupHostility;
    hostility.LoadMasterlist(this);
    worldMap->LoadMapResources();
    armyControl->LoadArmyInfosFromGda();
    field_0x498->CallInitMessageReceiver();

    bool read = ReadFromSave();
    worldMap->ApplyLoadedMaps();
    if (!read && CountModuleEvents(disabledEvents, ScriptConst::EVENT_TYPE_MODULE_START) == 0)
    {
        CScriptEvent *event = new CScriptEvent();
        event->type = ScriptConst::EVENT_TYPE_MODULE_START;
        unsigned int id = CGameObject_data.Get();
        unsigned int other = CGameObject_data.Get();
        AIMaster *ai = g_clientExoApp->aiMaster;
        ai->AddEventDeltaTime(0, 0, other, id, 10, event);
    }

    CScriptEvent *event = new CScriptEvent();
    event->type = ScriptConst::EVENT_TYPE_MODULE_GETCHARSTAGE;
    event->creator = CGameObject_data.Get();
    event->target = CGameObject_data.Get();
    RunEventScripts(event);

    if (sharedCharAreaName.empty())
    {
        sharedCharAreaName = s_defaultCharStageName;
        partyPicker = g_partyPickerName;
    }

    overrideArea = new SharedCharacterStage(&sharedCharAreaName);
    unk170 = 0;
    vf64();
    loadTickCount = GetTickCount();
    return 0;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int CGameObject::AsArea()
{
    return 0;
}

int CGameObject::AsItem()
{
    return 0;
}

MapLocation *CGameObject::AsMapLocation()
{
    return 0;
}

MapObject *CGameObject::AsMapObject()
{
    return 0;
}

int CGameObject::AsProjectile()
{
    return 0;
}

int CGameObject::AsVisualEffect()
{
    return 0;
}

CCCreature *CGameObject::GetCreature()
{
    return 0;
}

void *CGameObject::GetItemContainer()
{
    return 0;
}

unsigned char CGameObject::LoadPlacementFromStruct(void *, int)
{
    return true;
}

void CGameObject::SetId(int)
{
}

void *CGameObject::vf38()
{
    return 0;
}

void CGameObject::vf64()
{
}

void CGameObject::vf68()
{
}

void CGameObject::vf6C()
{
}

void CGameObject::vf70(wchar_t const *)
{
}

CCPlaceable *CGameObject::AsPlaceable()
{
    return 0;
}

int CCModule::AsModule()
{
    return (int)this;
}

CCObject *CGameObject::AsObject()
{
    return 0;
}

CCAreaOfEffectObject *CGameObject::AsAreaOfEffectObject()
{
    return 0;
}

void *CGameObject::AsEffectsHolder()
{
    return 0;
}

CCSoundObject *CGameObject::AsSoundObject()
{
    return 0;
}

CCSoundObjectPannable *CGameObject::AsSoundObjectPannable()
{
    return 0;
}

Store *CGameObject::AsStore()
{
    return 0;
}

CCTrigger *CGameObject::AsTrigger()
{
    return 0;
}

CCWayPoint *CGameObject::AsWayPoint()
{
    return 0;
}
