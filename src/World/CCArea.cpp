#include "CCArea.h"
#include "ObjectTimer.h" // verified class header (tools/adopt.py)
#include "SoundManager.h"
#include "OnMinimapScaleChangedMessage.h"
#include "CClientExoApp.h"
#include "CGameObjectArray.h"
#include "CGameObject.h"
#include "ECBase/ECString.h"
#include <windows.h>
#include "ECFileAccess/FileAccess.h"
#include "Graphics/ISceneInstance.h"
#include "Physics/IPhysicsScene.h"
#include "EC/ChunkManager.h"
#include "CCModule.h"
#include "LoadVFXTask.h"
#include "CCObject.h"
#include "CCSoundObject.h"
#include "MusicController.h"
#include "CCTriggerAudioMusicVolume.h"
#include "EclipseGame.h"
#include "Renderer/FrameBufferEffects.h" // verified class header (tools/adopt.py)
#include "CCPlayer.h"
#include "CCCreature.h"
#include "CScriptEvent.h"
#include "EC/WorldTimer.h"
#include "MessageRegistry.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "CGameObject.h" // verified class header (tools/adopt.py)
#include "Math/Vector4f.h"
#include <string.h>
#include "ResRef.h" // verified class header (tools/adopt.py)
#include "SEffectsHolder.h" // verified class header (tools/adopt.py)
#include "VisualEffectParams.h" // verified class header (tools/adopt.py)
#include "Stub.h"
#include "CGameEffect.h"
#include "CResARE.h" // verified class header (tools/adopt.py)
#include "CCPlaceable.h"
#include "Math/CollisionOutputParameter.h"
#include "Math/Vector3.h"
#include "Graphics/ISceneInstance.h" // verified class header (tools/adopt.py)
#include <xmmintrin.h>
#include "Math/CollisionOutputParameter.h" // verified class header (tools/adopt.py)
#include "CCParty.h"
#include "MinimapRefreshOperation.h"
#include "TexManager/DDSResourceHelper.h"
#include "ScriptVariableTable.h"
#include <vector>
#include "Math/Sphere.h"
#include <new>
#include "OnMinimapScaleChangedMessage.h" // verified class header (tools/adopt.py)
#include "Messages/Private/MessageHandler.h" // verified class header (tools/adopt.py)
#include "Messages/Private/MemberFunctionMessageHandler.h" // verified class header (tools/adopt.py)
#include "Pathfinding/World.h" // verified class header (tools/adopt.py)
#include "KDCreatureBranch.h"
#include "KDCreatureNode.h"
#include "Resources.h"

inline Resources::~Resources() { Release(); }

// Slot 1 returns the node kind in the binary; the headers still declare void.
typedef int(__thiscall* NodeKindQuery)(void*);

struct KDCreature {
    int pad0[0x48];
    float f120;
    float f124;
};

inline Messages::Private::MessageHandler::MessageHandler() { }

extern unsigned int DAT_00AF0444;
extern int DAT_00AF0458;
extern CClientExoApp* g_clientExoApp;

#pragma pack(push, 1)

struct LocalRes {
    char a;
    char b;
    char c;
    struct {
        int w[16];
        char tail;
    } ref; // Unconstructed ResRef representation.
};
#pragma pack(pop)

struct Vector3;

struct ScopedVisualEffectParams : VisualEffectParams {
    ScopedVisualEffectParams()
    {
        f0 = 0;
        owner = -1;
        scale = 1.0f;
        tint = 0;
    }
    ~ScopedVisualEffectParams() { ((Stub*)this)->FreeBuffer_0xC(); }
};

namespace Gff4
{
struct BlockRef {
    void* a;
    int b;
    int offset;
    BlockRef* GetStructListField(BlockRef* out, unsigned int id);
    unsigned int GetListCount();
    void* GetStructListElement(void* out, unsigned int index);
};
}

class CCArea;

class Store
{
public:
    Store();
    virtual ~Store();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void SetLocation(CCArea* owner, void* field, int flag);
    unsigned int LoadFromAreaStruct(CResGFF* gff3, unsigned int* structRef, Gff4::BlockRef* blockRef);
    char pad0[0x49c];
};

struct StoreAllocation {
    void* memory;
    __forceinline StoreAllocation()
        : memory(::operator new(sizeof(Store)))
    {
    }
    __forceinline ~StoreAllocation() { ::operator delete(memory); }
};

__forceinline void* operator new(unsigned int, StoreAllocation& allocation) throw()
{
    return allocation.memory;
}

struct StoreConstruction {
    StoreAllocation allocation;
    __forceinline StoreConstruction(Store*& store) { store = new (allocation) Store(); }
};

namespace Renderer
{

}

Renderer::FrameBufferEffects* g_currentFrameBufferEffects;

// The destructor is inline and empty in the exe's callers (no call after the local's scope; out-of-line copy
// 0x0069F740).
inline Math::CollisionOutputParameter::~CollisionOutputParameter() { }

// No header declares the effect class yet: CCVisualEffect is a CCObject (its vftable 0x00B23EF4 holds
// CCObject::SetShownInRoom at slot 77, the call below).
class CCVisualEffect : public CCObject
{
};

// pooledVfx's element, or the area's empty element past the end (inline in the exe: no range check of its own)
// The exe reloads the array's start for every test and access: read through volatile.
static __forceinline unsigned int PooledVfxCount(ECBase::ECDynArray<PooledVfx>& vfx)
{
    PooledVfx* first = *(PooledVfx* volatile*)&vfx.RawFirstRef();
    return first == 0 ? 0 : (unsigned int)(*(PooledVfx* volatile*)&vfx.RawLastRef() - first);
}
static __forceinline PooledVfx* PooledVfxAt(ECBase::ECDynArray<PooledVfx>& vfx, unsigned int i)
{
    return i < PooledVfxCount(vfx) ? *(PooledVfx* volatile*)&vfx.RawFirstRef() + i : &CCArea::s_emptyPooledVfx;
}

namespace Graphics
{

}

namespace std
{
template <> void vector<unsigned int>::push_back(const unsigned int& value);
}

// out of line (0x006F1340)
namespace std
{
template <> void vector<unsigned int>::push_back(const unsigned int& value);
}

// Aligned storage for the raycast's XYZ copy and SIMD output.
namespace RaycastWalk
{
__declspec(align(16)) struct Vector3 : ::Vector3 {
    float w;
    void* CopyXYZ(void* src);
};
}
typedef RaycastWalk::Vector3 SegmentVector;

struct Pos3 {
    float x, y, z;
};

using Math::CollisionOutputParameter;

struct HitInfo {
    int pad0;
    unsigned flags; // +4
    Pos3 pos; // +8
    Pos3 normal; // +0x14
    int unk20;
    int unk24;
    int pad28[6];
    int unk40;
    int unk44;
};

extern CollisionOutputParameter g_collisionOutputParameter;
// the hit array is ECBase::ECDynArray<CollisionOutputParameter> (count constructor 0x005D1DA0); its
// vector::operator[] is out of line in the exe (0x005CFC70)
namespace std
{
template <> Math::CollisionOutputParameter& vector<Math::CollisionOutputParameter>::operator[](unsigned);
}

// the first hit by pointer when in range, else the global default hit (the exe inlines this; it is not GetOrDefault,
// whose default is s_default)
__forceinline CollisionOutputParameter* GetHit(ECBase::ECDynArray<CollisionOutputParameter>& hits, unsigned i)
{
    return hits.RawFirst() && i < hits.Count() ? hits.RawFirst() + i : &g_collisionOutputParameter;
}

struct Frame {
    ECBase::ECDynArray<CollisionOutputParameter> hits;
    SegmentVector vv;
    __forceinline Frame()
        : hits(0)
    {
    }
};
extern CollisionOutputParameter g_collisionOutputParameter;

class PhysicsScene
{
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual int RaycastAll(void* out, __m128* a, __m128* b, int flags, int x, int y);
};

// out of line in the exe (stdext::hash_map<std::wstring,?>::count 0x005066E0; its caller tests the result's low byte)
template <>
CCArea::CreaturePoolMap::Map::size_type CCArea::CreaturePoolMap::Map::_Mybase::count(const ECBase::ECString& key) const;

// inline helpers: the new pool's pointer passes by value through the insertion (the exe keeps it in a reused
// argument slot)
static __forceinline ECBase::ECDynArray<unsigned int>* NewPool()
{
    return new ECBase::ECDynArray<unsigned int>(0);
}
static __forceinline void InsertPool(
    CCArea::CreaturePoolMap& pools, const ECBase::ECString& key, ECBase::ECDynArray<unsigned int>* ids)
{
    pools.Insert(key, ids);
}

// SAMEUNIT: the folded getter's body (0x00478290) is visible here: the caller's stack packing (the texture temporary's
// slot reused for the height) depends on it.
__declspec(noinline) float Stub::GetFloat_0xC()
{
    return *(float*)((char*)this + 0xC);
}

__forceinline Math::Sphere::Sphere()
    : center()
{
}
__forceinline Math::Sphere::~Sphere() { }

struct ScriptKey {
    int b;
    int c;
};

struct Entry {
    CGameObject* obj;
    unsigned int flags;
};

void __cdecl _invalid_parameter_noinfo();
struct Hdr {
    int unk;
    Entry* first;
    Entry* last;
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline bool empty() const { return size() == 0; }
    __forceinline Entry* data()
    {
        if (empty())
            return 0;
        Entry* p = first;
        if (p > last)
            _invalid_parameter_noinfo();
        if (p >= last)
            _invalid_parameter_noinfo();
        return p;
    }
};

void __cdecl _invalid_parameter_noinfo();

// From src/World/0x0066E3D0_CCArea_GetTeam.cpp

// FUNCTION: 0x0066E3D0
void* CCArea::GetTeam(int teamId, int teamType)
{
    return GetTeamMapForType(teamType)->FindValue(teamId);
}

// From src/World/0x0067A050_CCArea_UpdateTimerAndEffects.cpp
// FUNCTION: 0x0067A050
int CCArea::UpdateTimerAndEffects()
{
    objectTimer->Update();
    UpdateEffects();
    return 1;
}

// From src/World/0x0067A080_CCArea_ApplyReverbPreset.cpp
// FUNCTION: 0x0067A080
void CCArea::ApplyReverbPreset(float fadeTime)
{
    SoundManager::Get()->SetReverbPreset(reverbPreset, 0.0f, fadeTime);
}

// From src/World/0x0067A170_CCArea_ImportanceFilterMatches.cpp
// FUNCTION: 0x0067A170
bool __stdcall CCArea::ImportanceFilterMatches(int importance, int areaMinImportance, int mode)
{
    if (importance == 1 || importance == 0) {
        if (areaMinImportance == 1 && mode == 0) {
            return importance == 0 || importance == 1;
        }
        if (areaMinImportance == 0 && mode == areaMinImportance) {
            return importance == 0;
        }
        if (areaMinImportance == 1 && mode == 1) {
            return importance == mode;
        }
    }
    return false;
}

// From src/World/0x0067A260_CCArea_ResetCreatureTreePools.cpp
// FUNCTION: 0x0067A260
void CCArea::ResetCreatureTreePools()
{
    treeNodesUsed[0] = 0;
    treeNodesUsed[1] = 0;
}

// From src/World/0x0067A370_CCArea_HandleMessage_OnMinimapScaleChangedMessage.cpp
// FUNCTION: 0x0067A370
bool CCArea::HandleMessage_OnMinimapScaleChangedMessage(const OnMinimapScaleChangedMessage* msg)
{
    minimapScale = msg->unk4;
    return true;
}

// From src/World/0x0067AE90_GetCCObjectById.cpp
// FUNCTION: 0x0067AE90
CCObject* CCArea::GetCCObjectById(unsigned int objectId)
{
    g_clientExoApp->objectArray->GetGameObject(objectId, reinterpret_cast<int*>(&objectId));
    if (objectId != 0) {
        return reinterpret_cast<CCObject*>(reinterpret_cast<CGameObject*>(objectId)->vf18());
    }
    return 0;
}

// From src/World/0x0067B210_CCArea_LoadStaticPhysicsFile.cpp
// FUNCTION: 0x0067B210
void CCArea::LoadStaticPhysicsFile(void* position)
{
    unsigned int size;
    void* volatile pos = position;
    EC::ChunkManager* cm = *(EC::ChunkManager* volatile*)&chunkManager_658;
    if (cm) {
        if (scene != 0) {
            Physics::IPhysicsScene* physics = static_cast<Physics::IPhysicsScene*>(scene->GetPhysicsScene(0));
            if (physics != 0) {
                cm = chunkManager_658;
                ECBase::ECString path = cm->layoutName + L".bin";
                size = 0;
                ECFileAccess::FileAccess file(path, DAT_00AF0444, DAT_00AF0458, 2);
                if (file.handle != INVALID_HANDLE_VALUE) {
                    file.Read(&size, 4, 1);
                    if (size != 0) {
                        void* buf = ::operator new(size);
                        if (buf != 0) {
                            file.Read(buf, 1, size);
                            physics->LoadStaticPhysics(buf, 0);
                            ::operator delete(buf);
                        }
                    }
                }
            }
        }
        chunkManager_658->LoadStatic(*(const Math::Vector4f*)pos);
    }
}

// From src/World/0x0067B390_CCArea_UnloadRooms.cpp
// FUNCTION: 0x0067B390
void CCArea::UnloadRooms()
{
    if (chunkManager_658)
        chunkManager_658->UnloadRooms();
}

// From src/World/0x0067B3D0_CCArea_GetRoomIdAt.cpp
// FUNCTION: 0x0067B3D0
int CCArea::GetRoomIdAt(void* point)
{
    // RoomAt returns the room (0x0067B3DE reads its id at +0x14); CCArea.h declares it as int
    int room = RoomAt(point);
    if (room != 0) {
        return *(int*)(room + 0x14);
    }
    return -1;
}

// From src/World/0x0067B860_CCArea_IsCurrentAreaRoomLevel.cpp
// FUNCTION: 0x0067B860
bool CCArea::IsCurrentAreaRoomLevel()
{
    CCArea* area = g_clientExoApp->GetControlledCreatureArea();
    if (area != 0 && area->chunkManager_658 != 0) {
        return area->chunkManager_658->layoutType == 2;
    }
    return false;
}

// From src/World/0x0067C070_CCArea_CreateVisual.cpp
// FUNCTION: 0x0067C070
int CCArea::CreateVisual(int request, int a, int b, int c, int d)
{
    if (!g_clientExoApp->GetModule())
        return -1;

    ((int*)request)[1] = CGameObject_data.Get();
    return VfxManager::Get()->Place((void*)request, a, b, c, d, 0);
}

// From src/World/0x0067C0D0_CCArea_RestoreStateOnObjects.cpp
// FUNCTION: 0x0067C0D0
void CCArea::RestoreStateOnObjects()
{
    for (unsigned int i = 0; i < objectIds.size(); ++i) {
        const ECBase::ECDynArray<unsigned int>& ids = objectIds;
        g_clientExoApp->GetObjectById(ids[i])->RestoreState();
    }
}

// From src/World/0x0067C160_CCArea_SetSoundsAndMusicActive.cpp
// FUNCTION: 0x0067C160
void CCArea::SetSoundsAndMusicActive(bool active)
{
    unsigned int count = objectIds.InlineSize();
    for (unsigned int i = 0; i < count; ++i) {
        CCSoundObject* snd = g_clientExoApp->GetSoundObjectById(objectIds[i]);
        if (snd != 0)
            snd->SetActive((unsigned char)active);
    }
    if (SoundManager::Get()->music != 0) {
        MusicController* mc = SoundManager::Get()->music;
        if (active) {
            mc->SetTheme(musicPreset, false);
            return;
        }
        mc->SetIntensity(0.0f, 0.0f);
    }
}

// From src/World/0x0067C2E0_CCArea_SetMusicVolumeStateByTag.cpp
// FUNCTION: 0x0067C2E0
unsigned char CCArea::SetMusicVolumeStateByTag(const ECBase::ECString& tag, int state)
{
    bool result = false;
    unsigned int count = objectIds.InlineSize();
    for (unsigned int i = 0; i < count; ++i) {
        CCTrigger* trig = g_clientExoApp->GetTriggerById(objectIds[i]);
        if (trig != 0 && trig->AsTriggerAudioMusicVolume() != 0 && trig->tagText == tag) {
            trig->AsTriggerAudioMusicVolume()->SetEnterState(state);
            result = true;
        }
    }
    return result;
}

// From src/World/0x0067C3B0_CCArea_SetSceneActive.cpp
// FUNCTION: 0x0067C3B0
void CCArea::SetSceneActive(bool active)
{
    if (active) {
        EclipseGame::Get()->SetCurrentScene(scene);
    } else {
        EclipseGame::Get()->SetCurrentScene(0);
    }
    SetCurrentFrameEffects(active);
    sceneActive = active;
}

// From src/World/0x0067CBA0_CCArea_DeleteListedObjects.cpp
// FUNCTION: 0x0067CBA0
void CCArea::DeleteListedObjects()
{
    while (!staticObjectIds.empty()) {
        DeleteObjectById(*staticObjectIds.GetOrDefault(0));
    }
}

// From src/World/0x0067CC00_CCArea_GetFirstObjectId.cpp
// FUNCTION: 0x0067CC00
int CCArea::GetFirstObjectId(unsigned int* outId)
{
    objectCursor = 0;
    if (objectIds.size() == 0) {
        return 0;
    }
    *outId = *objectIds.GetOrDefault(0);
    return 1;
}

// From src/World/0x0067CC80_CCArea_GetNextObjectId.cpp
// FUNCTION: 0x0067CC80
int CCArea::GetNextObjectId(unsigned int* outId)
{
    ++objectCursor;
    if (objectCursor < (int)objectIds.size()) {
        *outId = objectIds[objectCursor];
        return 1;
    }
    return 0;
}

// From src/World/0x0067CD00_CCArea_FindObjectIndexByX.cpp
// FUNCTION: 0x0067CD00
int CCArea::FindObjectIndexByX(unsigned int* outIndex, float x)
{
    int last = objectIds.InlineSize() - 1;
    int hi = last;
    int lo = 0;
    for (;;) {
        if (lo >= hi && lo != last) {
            if (lo == hi) {
                *outIndex = lo;
                return 1;
            }
            return 0;
        }
        int mid = (lo + hi) >> 1;
        CCObject* obj = GetCCObjectById(objectIds[mid]);
        if (obj == 0)
            break;
        if (obj->position.x >= x) {
            if (mid == hi) {
                *outIndex = mid;
                return 1;
            }
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    return 0;
}

// From src/World/0x0067E350_CCArea_SelectFrameBufferEffects.cpp
// FUNCTION: 0x0067E350
void CCArea::SelectFrameBufferEffects(void* source)
{
    Renderer::FrameBufferEffects* effects = this->frameEffects;
    if (source != 0) {
        Renderer::FrameBufferEffects* p = *(Renderer::FrameBufferEffects**)((char*)source + 0x260);
        if (p->effects.RawFirst() != 0) {
            long count = (char*)p->effects.RawLast() - (char*)p->effects.RawFirst();
            if ((unsigned)(count >> 2) > 0) {
                effects = p;
            }
        }
    }
    if (effects != 0 && effects != g_currentFrameBufferEffects) {
        effects->BlendValuesFrom(g_currentFrameBufferEffects, 2.0f);
    }
    g_currentFrameBufferEffects = effects;
}

// From src/World/0x0067F1C0_CCArea_RaiseAreaLoadSpecialEvent.cpp
// FUNCTION: 0x0067F1C0
void CCArea::RaiseAreaLoadSpecialEvent(void* player, bool saved)
{
    int day;
    unsigned int ms;
    if (player != 0) {
        CCPlayer* pl = (CCPlayer*)player;
        EC::WorldTimer* timer = g_clientExoApp->worldTimer;
        timer->WorldTime(&day, &ms);
        CScriptEvent* event = new CScriptEvent();
        CCCreature* creature = pl->GetControlledCreature();
        event->type = (saved != false) + 0x28;
        if (creature != 0) {
            event->creator = creature->CGameObject_data.Get();
        }
        HandleEvent(10, pl->playerId, (void**)event, day, ms);
    }
}

// From src/World/0x0067F9E0_CCArea_RegisterMessageHandlers.cpp
// FUNCTION: 0x0067F9E0
void CCArea::RegisterMessageHandlers()
{
    CCArea* self = (CCArea*)MessageRegistry::Get();
    self->RegisterHandler_OnMinimapScaleChangedMessage();
}

// From src/World/0x0067FAF0_CCArea_UnregisterEventListener.cpp
// FUNCTION: 0x0067FAF0
void CCArea::UnregisterEventListener(unsigned int listener_id, int event_id)
{
    void* pvVar1 = FindEventListenerEntry(event_id);
    if (pvVar1 != 0) {
        event_id = listener_id;
        ((ECBase::ECDynArray<int>*)((char*)pvVar1 + 4))->RemoveValue(event_id);
    }
}

// From src/World/0x0067FB20_CCArea_DestroyMobileObject.cpp
// FUNCTION: 0x0067FB20
void CCArea::DestroyMobileObject(unsigned int id)
{
    CGameObject* obj = g_clientExoApp->GetGameObjectById(id);
    if (obj) {
        delete obj;
    }
    if (creatures.VectorContains(id)) {
        creatures.RemoveValue(id);
    }
}

// From src/World/0x0067FB70_CCArea_RemoveFromStaticObjectList.cpp
// FUNCTION: 0x0067FB70
void CCArea::RemoveFromStaticObjectList(unsigned int id)
{
    staticObjectIds.RemoveValue(id);
}

// From src/World/0x0067FB90_CCArea_DestroyAllMobileObjects.cpp
// FUNCTION: 0x0067FB90
void CCArea::DestroyAllMobileObjects()
{
    while (!creatures.empty()) {
        DestroyMobileObject(*creatures.GetOrDefault(0));
    }
}

// From src/World/0x006863C0_CCArea_GetTeamMapForType.cpp
// FUNCTION: 0x006863C0
TeamMap* CCArea::GetTeamMapForType(int object_type)
{
    TeamMap* found = teamMaps.FindValue(object_type);
    if (found != 0) {
        return found;
    }
    TeamMap* value = new TeamMap();
    teamMaps.entries.insert(std::pair<const int, TeamMap*>(object_type, value));
    return value;
}

// From src/World/0x0073EFE0_CCArea_GetAreasOfEffectAffecting.cpp
// FUNCTION: 0x0073EFE0
int CCArea::GetAreasOfEffectAffecting(const Math::Vector4f& position, ECBase::ECDynArray<unsigned int>& outIds)
{
    int result = 0;
    for (unsigned int i = 0; i < triggerAndAreaOfEffectIds.InlineSize(); i += 1) {
        if (!outIds.VectorContains(triggerAndAreaOfEffectIds[i])) {
            CCObject* obj = g_clientExoApp->GetObjectById(triggerAndAreaOfEffectIds[i]);
            if (obj != 0) {
                if (obj->ContainsPoint(&position.x) != 0) {
                    result = 1;
                    outIds.push_back(triggerAndAreaOfEffectIds[i]);
                }
            }
        }
    }
    return result;
}

// From src/World/0x0067AA80_CCArea_ApplyEffectsAfterLoad.cpp
// FUNCTION: 0x0067AA80
int CCArea::ApplyEffectsAfterLoad()
{
    LocalRes local;
    memcpy(&local.ref, (char*)this + 0x80, 0x41);
    ECBase::ECString name(((ResRef*)&local.ref)->ToCString());
    ((SEffectsHolder*)((char*)this + 0xCC))->ApplyAllEffects(0);
    ((CGameObject*)this)->vf64();
    return 1;
}

// From src/World/0x0067AB40_CCArea_CreateVisualForEffect.cpp
// FUNCTION: 0x0067AB40
int CCArea::CreateVisualForEffect(void* effect)
{
    ScopedVisualEffectParams p;
    CGameEffect* obj = (CGameEffect*)effect;
    // 0x0079F540 is called with this override's own this (the SEffectsHolder base at +0xCC): the library files it under
    // CGameObject, as CCObject::CreateVisualForEffect 0x00695E70 calls it.
    reinterpret_cast<CGameObject*>((char*)this + 0xCC)->GetVisualParams(obj, &p, (int*)&effect);
    int h = obj->vfxHandle;
    return CreateVisual((int)&p, h, (int)effect, (int)obj->GetVector(0), (int)obj->GetVector(1));
}

// From src/World/0x0067AC00_CCArea_ReadStoreList.cpp
// FUNCTION: 0x0067AC00
int CCArea::ReadStoreList(unsigned int* tree, Gff4::BlockRef* structRef)
{
    struct {
        Gff4::BlockRef ref;
        Gff4::BlockRef elem;
    } data = { { 0, 0, 0 }, { 0, 0, 0 } };

    union {
        void* storage;
        unsigned int handle;
    } slot;
    Store* s0;
    struct {
        Gff4::BlockRef tmp;
        struct {
            unsigned int handle;
            char label[16];
        } list;
    } buffers;
    if (structRef->a != 0) {

        data.ref = *((Gff4::BlockRef*)structRef)->GetStructListField(&buffers.tmp, 0x3e91);
        if (data.ref.a != 0) {
            unsigned int count = data.ref.GetListCount();
            unsigned int n;
            (volatile unsigned int&)n = count;
            unsigned int index = 0;
            if (count > 0) {
                do {
                    data.elem = *(Gff4::BlockRef*)data.ref.GetStructListElement(&buffers.tmp, index);
                    if (data.elem.a != 0) {
                        reinterpret_cast<StoreConstruction*>(&slot.storage)->StoreConstruction::StoreConstruction(s0);
                        if (s0 != 0) {
                            if (s0->LoadFromAreaStruct(0, 0, &data.elem) == 0) {
                                delete s0;
                            } else {
                                s0->SetLocation(this, (char*)s0 + 0x120, 0);
                            }
                        }
                    }
                    index++;
                } while (index < (unsigned int)n);
            }
            return 1;
        }
    }

    if (CResGFF::GetList(&buffers.list, tree, "StoreList") != 0) {
        unsigned int index = 0;
        {

            for (; index < CResGFF::GetListCount(&buffers.list); ++index) {
                if (CResGFF::GetListElement(&slot.handle, &buffers.list.handle, index) != 0
                    && CResGFF::GetStructType(&slot.handle) == 0xb) {
                    Store* s2 = new Store();
                    if (s2 != 0) {
                        if (s2->LoadFromAreaStruct(static_cast<CResGFF*>(this), &slot.handle, &data.elem) == 0) {
                            delete s2;
                        } else {
                            s2->SetLocation(this, (char*)s2 + 0x120, 0);
                        }
                    }
                }
            }
        }
    }
    return 1;
}

// From src/World/0x0067B1B0_CCArea_SetCurrentFrameEffects.cpp
// FUNCTION: 0x0067B1B0
void CCArea::SetCurrentFrameEffects(bool active)
{
    if (active) {
        g_currentFrameBufferEffects = frameEffects;
        if (colorCurveName.size() == 0) {
            Renderer::FrameBufferEffects::ClearAreaColorCurve();
            return;
        }
        Renderer::FrameBufferEffects::SetAreaColorCurve(&colorCurveName);
        return;
    }
    g_currentFrameBufferEffects = 0;
}

// From src/World/0x0067C3F0_CCArea_LineOfSight.cpp
// FUNCTION: 0x0067C3F0
unsigned char CCArea::LineOfSight(void* from, void* to, Math::Vector4f* out, int ignoreId, int flags)
{
    int result = 0;
    if (scene != 0) {
        Physics::IPhysicsScene* ps = static_cast<Physics::IPhysicsScene*>(scene->GetPhysicsScene(0));
        if (ps != 0) {
            Math::CollisionOutputParameter co;
            if (ps->RaycastClosestSegment(
                    (Physics::RaycastResult*)&co, (const float*)from, (const float*)to, flags, 0)) {
                bool ok = true;
                if (co.i20 & 4) {
                    if (co.i28 == ignoreId) {
                        ok = false;
                    } else {
                        CCPlaceable* p = g_clientExoApp->GetPlaceableById(co.i28);
                        if (p != 0 && !(unsigned char)p->BlocksSight())
                            ok = false;
                    }
                }
                if (ok) {
                    result = 3;
                    if (out != 0) {
                        Math::Vector4f tmp;
                        Vector3 src;
                        src.x = co.point.x;
                        src.y = co.point.y;
                        src.z = co.point.z;
                        reinterpret_cast<Vector3*>(&tmp)->CopyXYZ(&src);
                        out->v = tmp.v;
                    }
                }
            }
        }
    }
    return result == 0;
}

// From src/World/0x0067D110_CCArea_StopVfxByKey.cpp
// FUNCTION: 0x0067D110
void CCArea::StopVfxByKey(int key)
{
    for (unsigned int i = 0; i < PooledVfxCount(pooledVfx); ++i) {
        if (PooledVfxAt(pooledVfx, i)->key == key) {
            CCVisualEffect* effect = VfxManager::Get()->Find(PooledVfxAt(pooledVfx, i)->handle);
            if (effect != 0) {
                effect->SetShownInRoom(0);
            }
            PooledVfxAt(pooledVfx, i)->free = 1;
            PooledVfxAt(pooledVfx, i)->key = -1;
            return;
        }
    }
}

// From src/World/0x0067F5C0_CCArea_SetFocusObject.cpp
// FUNCTION: 0x0067F5C0
void CCArea::SetFocusObject(void* object)
{
    if (scene != 0) {
        scene->SetFocusObject((unsigned int)object);
        SelectFrameBufferEffects(object);
    }
}

// From src/World/0x006823F0_CCArea_AddToStaticObjectList.cpp
// FUNCTION: 0x006823F0
void CCArea::AddToStaticObjectList(unsigned int id)
{
    ECBase::ECDynArray<unsigned int>* ids = &staticObjectIds;
    if (ids->IndexOf(id) == -1) {
        ids->push_back(id);
    }
}

// From src/World/0x00682420_CCArea_AddToMobileObjectList.cpp
// FUNCTION: 0x00682420
void CCArea::AddToMobileObjectList(unsigned int objectId)
{
    if (creatures.IndexOf(objectId) == -1) {
        creatures.push_back(objectId);
    }
}

// From src/World/0x00682450_CCArea_AddToObjectLists.cpp
// FUNCTION: 0x00682450
void CCArea::AddToObjectLists(volatile unsigned int objectId)
{
    unsigned int id = objectId;
    CCObject* obj = GetCCObjectById(id);
    if (obj != 0) {
        switch (obj->objectType) {
        case 6:
        case 7:
        case 9:
            AddToMobileObjectList(id);
            break;
        case 5:
        case 8:
        case 10:
        case 12:
        case 13:
        case 15:
            AddToStaticObjectList(id);
            break;
        default:
            break;
        }
        // one stack slot holds the x and then the index the search writes
        union {
            float x;
            unsigned int index;
        } slot;
        slot.x = obj->position.x;
        if (FindObjectIndexByX(&slot.index, slot.x) != 0) {
            objectIds.InsertAt(*(unsigned int*)&objectId, slot.index);
            return;
        }
        objectIds.push_back(*(unsigned int*)&objectId);
    }
}

// From src/World/0x006851D0_CCArea_RaycastAllSegmentWalk.cpp
// FUNCTION: 0x006851D0
bool CCArea::RaycastAllSegmentWalk(__m128* a, __m128* b, __m128* outA, __m128* outB, HitInfo* info)
{
    *outA = *a;
    *outB = *b;
    if (scene == 0)
        return true;
    PhysicsScene* ps = (PhysicsScene*)scene->GetPhysicsScene(0);
    if (ps == 0)
        return true;
    Frame frame;
    ECBase::ECDynArray<CollisionOutputParameter>& hits = frame.hits;
    ps->RaycastAll(&hits, a, b, 0x24, 0, 0);
    if (hits.Count() != 0) {
        unsigned count = hits.Count();
        unsigned idx = count - 1;
        CollisionOutputParameter* p = GetHit(hits, 0);
        Pos3 tmp;
        SegmentVector& vv = frame.vv;
        SegmentVector* v = &vv;
        tmp.x = p->f8;
        tmp.y = p->fC;
        tmp.z = p->f10;
        v->CopyXYZ(&tmp);
        *outA = *(__m128*)&vv;

        p = hits.RawFirst();
        if (p) {
            unsigned n = hits.RawLast() - p;
            if (idx < n)
                p += idx;
            else
                p = &g_collisionOutputParameter;
        } else
            p = &g_collisionOutputParameter;
        tmp.x = p->f8;
        tmp.y = p->fC;
        tmp.z = p->f10;
        v->CopyXYZ(&tmp);
        *outB = *(__m128*)&vv;

        if (info != 0) {
            CollisionOutputParameter* e = &hits.ElementAt(0);
            tmp.x = e->f8;
            tmp.y = e->fC;
            tmp.z = e->f10;
            v->CopyXYZ(&tmp);
            info->pos.x = v->x;
            info->pos.y = v->y;
            info->pos.z = v->z;
            *(volatile unsigned*)&info->flags |= 1;
            e = &hits.ElementAt(0);
            tmp.x = e->f14;
            tmp.y = e->f18;
            tmp.z = e->f1C;
            v->CopyXYZ(&tmp);
            info->normal.x = v->x;
            info->normal.y = v->y;
            info->normal.z = v->z;
            *(volatile unsigned*)&info->flags |= 2;
            info->unk20 = hits.ElementAt(0).i20;
            info->flags |= 4;
            int value = hits.ElementAt(0).i24;
            info->flags |= 8;
            info->unk24 = value;
            info->unk40 = 1;
            info->unk44 = 1;
        }
        return false;
    }
    return true;
}

// From src/World/0x00687360_CCArea_AddPooledObject.cpp
// FUNCTION: 0x00687360
void CCArea::AddPooledObject(const ECBase::ECString& templateName, unsigned int id)
{
    if (!templateName.empty()) {
        if (!(unsigned char)creaturePools.map.count(templateName)) {
            InsertPool(creaturePools, templateName, NewPool());
        }
        ECBase::ECDynArray<unsigned int>* ids = *creaturePools.FindOrDefault(templateName);
        if (ids != 0)
            ids->FindOrAppend(id);
    }
}

// From src/World/0x006880E0_CCArea_SetCurrent.cpp
// FUNCTION: 0x006880E0
void CCArea::SetCurrent(bool current)
{
    if (current) {
        if (isCurrent != current) {
            CCParty* party = g_clientExoApp->GetParty();
            if (party != 0) {
                party->inventoryFullTelemetrySent = 0;
            }
        }
    }
    isCurrent = current;
    for (unsigned int i = 0; i < objectIds.size(); ++i) {
        CCObject* obj = g_clientExoApp->GetObjectById(objectIds[i]);
        if (obj != 0) {
            obj->RequestAILevelUpdate(current);
        }
    }
    if (current) {
        if (exploredMap != 0) {
            exploredMap->MakeCurrent();
            CCCreature* c = g_clientExoApp->GetControlledCreature();
            if (c != 0) {
                exploredMap->MarkPosition(&c->position.x);
            }
        }
        SoundManager::Get()->SetReverbPresets(&reverbPresets);
        ApplyReverbPreset(0.0f);
        CCParty* party = g_clientExoApp->GetParty();
        if (party != 0) {
            party->UpdatePortraitsForArea();
        }
        int height;
        ECBase::ECString* name = minimapAttribute.GetValueAddress();
        {
            minimapTexture = TexManager::TextureManager::Get()->Load(*name, 1, 0);
        }
        int width = TexManager::GetTextureWidth(*name);
        height = TexManager::GetTextureHeight(*name);
        // the attributes' values through the folded getter 0x00478290 (Stub::GetFloat_0xC)
        mapPixelsX = reinterpret_cast<Stub*>(&minimapWidth)->GetFloat_0xC() * (float)width;
        mapPixelsY = reinterpret_cast<Stub*>(&minimapHeight)->GetFloat_0xC() * (float)height;
        return;
    }
    minimapTexture = (Graphics::Texture*)0;
}

// From src/World/0x0073F0E0_CCArea_ObjectsNearCreature.cpp
// FUNCTION: 0x0073F0E0
void CCArea::ObjectsNearCreature(CGameObject* creature, float radius, bool filter, std::vector<CGameObject*>* out)
{
    __declspec(align(16)) struct Wrapper {
        // Integer backing preserves the original stack-buffer security classification;
        // a direct Sphere member's opaque char padding would introduce a GS cookie.
        int storage[sizeof(Math::Sphere) / sizeof(int)];
        __forceinline Wrapper(float* p, float r)
        {
            Math::Sphere* sphere = new (storage) Math::Sphere;
            sphere->center.x = p[0];
            sphere->center.y = p[1];
            sphere->center.z = p[2];
            sphere->radius = r;
        }
        __forceinline ~Wrapper() { ((Math::Sphere*)storage)->Math::Sphere::~Sphere(); }
    } wrapper((float*)((char*)creature + 0x120), radius);

    int room = RoomAt((float*)((char*)creature + 0x120));
    if (room != 0) {
        Hdr* q = (Hdr*)(SpatialQuerySphere(room + 0x278, (QuerySphere*)((Math::Sphere*)wrapper.storage)));
        unsigned int count = q->size();
        Entry* base = q->data();
        for (unsigned int i = 0; i < count; ++i) {
            CGameObject* obj = base[i].obj;
            ScriptKey key;
            CGameObject* value = obj;
            key.b = 0;
            key.c = 4;
            ScriptVariableTable* sb = (ScriptVariableTable*)((char*)obj + 0x2e0);
            int v = sb->ForScript_GetLocalInt((const ScriptVariableKey*)(&key.b));
            if ((!filter || ((base[i].flags & 2) > 0)) && v <= 0 && obj != 0) {
                unsigned int a = obj->CGameObject_data.Get();
                unsigned int b = creature->CGameObject_data.Get();
                if (a != b) {
                    out->push_back(value);
                }
            }
        }
    }
}

// From src/World/0x0067D3B0_CCArea_RegisterHandler_OnMinimapScaleChangedMessage.cpp
namespace Messages
{
class MessageRegistry
{
public:
    void Register(void* ci, void* classInfo, void* handler);
};
}

namespace Registration
{
class CCArea : public ::CCArea
{
public:
    static void* GetClassInfo();
    bool HandleMessage_OnMinimapScaleChangedMessage(const OnMinimapScaleChangedMessage& msg);
    void RegisterHandler_OnMinimapScaleChangedMessage();
};
}

// Name the executable's shared handler vtable without emitting a new one.
namespace RegistrationMetadata
{
namespace Messages
{
    namespace Private
    {
        template <class Receiver, class MessageType, bool (Receiver::*Handler)(const MessageType&)>
        struct MemberFunctionMessageHandler {
            static void* vftable[];
        };
    }
}
}
typedef RegistrationMetadata::Messages::Private::MemberFunctionMessageHandler<Registration::CCArea,
    OnMinimapScaleChangedMessage, &Registration::CCArea::HandleMessage_OnMinimapScaleChangedMessage>
    HandlerMetadata;

struct MinimapScaleHandlerStorage {
    void** vtable;
    int unk4;
    bool (Registration::CCArea::*method)(const OnMinimapScaleChangedMessage&);
    MinimapScaleHandlerStorage()
        : vtable(HandlerMetadata::vftable)
        , method(&Registration::CCArea::HandleMessage_OnMinimapScaleChangedMessage)
    {
    }
};

// FUNCTION: 0x0067D3B0
void Registration::CCArea::RegisterHandler_OnMinimapScaleChangedMessage()
{
    void* h = new MinimapScaleHandlerStorage;
    if ((OnMinimapScaleChangedMessage::GetType::s_guard & 1) == 0) {
        OnMinimapScaleChangedMessage::GetType::s_guard |= 1;
        OnMinimapScaleChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    reinterpret_cast<Messages::MessageRegistry*>(this)->Register(
        GetClassInfo(), &OnMinimapScaleChangedMessage::s_classInfo, h);
}

// From src/World/0x0067C950_CCArea_GetGridClearance.cpp
// FUNCTION: 0x0067C950
float CCArea::GetGridClearance(int unused)
{
    int areaId;
    areaId = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                  SmartData::ObserverNotification>*)((char*)this + 4))
                 ->Get();
    Pathfinding::World* world = g_clientExoApp->pathfindingWorld;
    return world->GetClearance(&areaId);
}

// From src/World/0x0067D0F0_CCArea_RemoveFromCreatureTree.cpp
// FUNCTION: 0x0067D0F0
void CCArea::RemoveFromCreatureTree(void* creature)
{
    if (creatureTree != 0) {
        RemoveCreature(static_cast<KDCreatureNode*>(creatureTree), creature);
    }
}

// From src/World/0x0073D520_CCArea_GetGroundHeight.cpp
// FUNCTION: 0x0073D520
float CCArea::GetGroundHeight(const float* position)
{
    return GroundHeight((void*)position, (void*)0, (void*)0);
}

// From src/World/0x0067B4F0_KDCreatureTree_RemoveCreature.cpp
// FUNCTION: 0x0067B4F0
void CCArea::RemoveCreature(KDCreatureNode* node, void* creature)
{
    unsigned int entry[2];
    int branch = (*(NodeKindQuery**)node)[1](node);
    KDCreature* c = (KDCreature*)creature;
    if (branch) {
        do {
            float split;
            ((KDCreatureBranch*)node)->GetSplit((int*)&creature, &split);
            if (split >= (creature == 0 ? (double)c->f120 : (double)c->f124))
                node = (KDCreatureNode*)((KDCreatureBranch*)node)->left;
            else
                node = (KDCreatureNode*)((KDCreatureBranch*)node)->right;
        } while ((*(NodeKindQuery**)node)[1](node));
    }
    node->GetEntry(entry);
    if (entry[0] == (unsigned int)c)
        node->creature = 0;
}

// From src/World/0x0067F290_CCArea_LoadLayout.cpp
// FUNCTION: 0x0067F290
bool CCArea::LoadLayout(void* are_gff) {
    int success = 0;
    layoutName = ReadFieldCExoString(are_gff, "Layout", &success, L"");
    if (g_clientExoApp->GetModule() != 0 && !g_clientExoApp->GetModule()->unk174) {
        ECBase::ECString rim = layoutName + L".rim";
        ECResMan::Manager()->LoadRim(&rim, false, 0, 0, -1, -1, -1);
    }
    EC::ChunkManager* layout = chunkManager_658;
    if (layout != 0) {
        unsigned int id = CGameObject_data.Get();
        bool loaded = layout->Load(&layoutName, id);
        Resources res(layout->res420);
        if (loaded) {
            LoadPathfindExport(&res);
            LoadLevelPhysics(&res);
        }
        return loaded;
    }
    return false;
}
