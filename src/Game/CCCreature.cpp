// The original translation unit of the object 0x0069E260..0x006C21C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define NOMINMAX
#include "CCCreature.h"
#include <new>
#include <cstdlib>
#include "AI.h"
#include "Quaternion.h"
#include "Diagnostics.h"
#include "InventoryFlagsGuard.h"
#include <cstddef>
#include <cstring>
#include <algorithm>
#include <functional>
#include <utility>
#include <string>
#include <vector>
#include <map>
#include <list>
#include <hash_map>
#include "ECBase/ECString.h"
#include "ResRef.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "Map.h"
#include "Messages/ClassInfo.h"
#include "Messages/IObservable.h"
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
#include "Gff4/Field.h"
#include "Gff4/TypeWord.h"
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerArrayTraits.h"
#include "TlkString.h"

#include "CRules.h"
#include "CCParty.h"
#include "CreatureAbilities.h"
#include "CClientOptions.h"
#include "NoWinClassMacros.h"
#include "ECBase/ECStringHashParams.h"
#include "Gff4/FieldIds.h"
#include "Math/Vector3f.h"
#include "EffectVectorStorage.h"
#include "Graphics/IRenderableNode.h"
#include "Math/MathEpsilon.h"
#include "GdaTables.h"
#include "FloatyLayer.h"
#include "Physics/PhysicsControllerCapsule.h"
#include "Physics/SCtrlCapsuleDesc.h"
#include "GameModeController.h"
#include "CItem.h"
#include "CAppearance.h"
#include "AnimBase.h"
#include "SoundEmitter.h"
#include "CSCommandHandler.h"
#include "OnlineFeatures.h"
#include "CNetLayer.h"
#include "VfxManager.h"
#include "TwoDimArrayCache.h"
#include "SetQuickslotMessage.h"
#include "SwitchWeaponSetMessage.h"
#include "SwitchWeaponSetNowMessage.h"
#include "GameMode.h"
#include "CommandParameterBlock.h"
#include "SaveGame.h"
#include "Angle.h"
#include "Notifications.h"
#include "FormPackage.h"
#include "AnimationEvent.h"
#include "ShowAbilityHeaderMessage.h"
#include "Physics/IPhysicsScene.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/MaterialObjectInstance.h"
#include "PlayerSteering.h"
#include "CProjectile.h"
#include "CProjectileManager.h"
#include "ExploredAreaMap.h"
#include "Eclipse/IGraphicsInternal.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include "Conversation.h"
#include "EclipseGame.h"
#include "CCPlaceable.h"
#include "CClientExoApp.h"
#include "CCItem.h"
#include "CCArea.h"
#include "CExoGFF.h"
#include "GameModeDialog.h"
#include "MovementPath.h"
#include "GroupHostility.h"
#include "ObjectTimer.h"
#include "Clock.h"
#include "CameraRig.h"
#include "CScriptEvent.h"
#include "AppearanceCache.h"
#include "Location.h"
#include "AnimBaseWield.h"
#include "CCCombatData.h"
#include "ItemMove.h"
#include "CTlkTable.h"
#include "Math/Matrix4x4f.h"
#include "Physics/PhysicsActor.h"
#include "DisplayFloatyMessage.h"
#include "SubActionProgress.h"
#include "CreatureProperty.h"
#include "PartLookAtController.h"
#include "CurrentActionQueue.h"
#include "SubAction.h"
#include "dao_x87.h"
#include "CCAreaOfEffectObject.h"
#include "CAmbientDialogManager.h"
#include "AnimModelLods.h"
#include "Physics/PhysicsObject.h"
#include "InputModes.h"
#include "SoundManager.h"
#include "GraphicsStructures/ObjectNode.h"
#include "AcquireAllItemsMessage.h"
#include "GUI/InvokeCallbackMessage.h"
#include "CWalkHitInfo.h"
#include "MessageRegistry.h"
#include "AcquireItemMessage.h"
#include "Combat.h"
#include "CSSubActionHandler.h"
#include "ItemIteratorHandle.h"
#include "PartyFollow.h"
#include "GUI/GUIManager.h"
#include "IGUISystem.h"
#include "PlaySoundSetEntryMessage.h"
#include "UnequipItemMessage.h"
#include "EquipItemMessage.h"
#include "SetSoundSetMessage.h"
#include "DropItemMessage.h"
#include "CCModule.h"
#include "ClientAIMaster.h"
#include "EffectMatcherVector.h"
#include "EffectList.h"
#include "HideAbilityHeaderMessage.h"
#include "MoveUpdateFrame.h"
#include "Graphics/MaterialObject.h"
#include "LodManager.h"
#include "TutorialControl.h"
#include "Game/ScriptConstants.h"
#include "LookAt.h"
#include "PortraitRenderer.h"
#include "SaveLoadProxy.h"
#include "GraphicsStructures/MorphBuilderXML.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "CCPlayer.h"
#include "SubActions.h"
#include "CRoom.h"
#include "SoundEventInstance.h"
#include "Journal.h"
#include "GraphicsStructures/Morph.h"
#include "Gff4/Template.h"
#include "MapWithDescriptor.h"
#include "LocString.h"
#include "Input.h"
#include "World.h"
#include "Messages/DataStream.h"
#include "Animation/KeyedEntryList.h"
#include "Animation/AnimationTree.h"
#include <cmath>
#include "Gff4/Block.h"
#include "Gff4/File.h"
#include "SoundPlayParams.h"
#include "SaveSchema.h"
#include "Gff4/RootedFile.h"
#include "CCCreature/LockedQueue.h"

// Kept here (measured 2026-12-08): with the header's primary Get (non-inline template member, with or without its
// __assume) CCCreature::OnGroupChanged 0x006B8250 is 21 bytes off (the two Get() temporaries passed to push_back
// get two slots); not a declaration-count tie (declcount_probe --at top, k = 0..8: none match).
template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() const throw()
{
    return this->value;
}

// PlayAnimationEventSound calls the import thunk at 0x0041E870 directly.
extern "C" unsigned long __stdcall GetTickCount();

template __declspec(noinline) void ECBase::PoolString::resize(ECBase::PoolString::size_type);
template __declspec(noinline) void std::vector<int>::push_back(const int &);
// ChunkPool<ChunkRecord8>::Grow calls the one-argument overload at 0x0063D330.
template __declspec(noinline) void std::vector<ChunkRecord8 *>::resize(size_type);

// CCCreature tuning constants in .rdata (0x00B0F264..0x00B0F2AC, in this order; 0x00B0F280/84 are
// CreatePhysicsController's s_minHeight/s_minRadius, 0x00B0F2A4 is Math::EPSILON). External linkage keeps
// the non-COMDAT .rdata block intact.
extern const float g_lineOfSightEyeHeight = 1.8f; // 0x00B0F264
extern const float DAT_00B0F268 = 1.0f;           // 0x00B0F268
const float CCCreature::s_wieldBodyOverlayWeight = 0.05f; // 0x00B0F26C
extern const float kCreatureExtentStep = 0.1f; // 0x00B0F270
extern const float DAT_00B0F274 = -9.81f;      // 0x00B0F274 (CCCreature::UpdateController::s_gravity)
extern const float DAT_00B0F278 = 0.001f;      // 0x00B0F278 (CCCreature::UpdateController::s_minMoveDistance)
extern const float DAT_00B0F27C = 0.6f;        // 0x00B0F27C (PortraitProperties::PortraitProperties::s_defaultDistance)
extern const float kCreatureThrottleMaxStep = 1.0f;  // 0x00B0F288
extern const float kCreatureThrottleDefault = 0.5f;  // 0x00B0F28C (ThrottleUpdate default interval)
extern const float kCreatureThrottleLod0 = 0.1f;     // 0x00B0F290 (ThrottleUpdate LOD 0 interval)
extern const float kCreatureThrottleLod2 = 0.2f;     // 0x00B0F294 (ThrottleUpdate LOD 2 interval)
extern const float kCreatureMapIconSnapDist = 10.0f; // 0x00B0F298 (UpdateMapIconPosition snap threshold)
extern const float kCreatureMapIconMaxSpeed = 10.0f; // 0x00B0F29C (UpdateMapIconPosition paused/max speed)
extern const float kCreatureMapIconMinSpeed = 5.0f;  // 0x00B0F2A0 (UpdateMapIconPosition base speed)
extern const float kCreatureTuningSixty = 60.0f;     // 0x00B0F2A8
extern const float kCreatureTuningHalf = 0.5f;       // 0x00B0F2AC

static __forceinline void UpdateSurfaceRow(CClientExoApp *app, CCArea *area, Math::Vector4f &local,
                                           unsigned char &surfaceRow)
{
    Location location;
    Pathfinding::World *world = app->pathfindingWorld;
    location.orientation.x = 0.0f;
    location.orientation.y = 0.0f;
    location.orientation.z = 0.0f;
    location.areaId = area->CGameObject_data.Get();
    location.position.v = local.v;
    unsigned char cell = 0;
    if (world->GetCellData(location, &cell, 0))
    {
        surfaceRow = cell;
    }
}

extern const float DAT_00B58750;

CRules *g_rules;

extern AppearanceCache g_appearanceCache;

extern CTlkTable *g_tlkTable;

extern const bool DAT_00AF1111; // true (1): female gender argument for CTlkTable::SetGender

extern const bool DAT_00AF1110; // false (0): male gender argument for CTlkTable::SetGender

extern CClientOptions *g_ClientOptions;

template __declspec(noinline) __declspec(noalias) std::pair<std::list<Command *>::iterator, bool>::pair();

template __declspec(noinline) std::pair<std::list<SubAction *>::iterator, bool>::pair();

// Defined out of line in src/App/CClientOptions.cpp (0x005E06A0).
template <> SmartData::Attribute<int> *ECBase::ECDynArray<SmartData::Attribute<int> >::At(unsigned int);

template __declspec(noinline) void std::_Tree<
    std::_Tset_traits<unsigned long, std::less<unsigned long>, std::allocator<unsigned long>, true> >::clear();

extern const float g_defaultCreatureHeight;

// The node name is the caller's temporary, built before the lookup's receiver.
static __forceinline GraphicsStructures::ObjectNode *FindNodeNamed(Graphics::IAnimatable *animatable,
                                                                   const ECBase::ECString &name)
{
    return animatable->FindNodeByName(&name);
}

unsigned int g_inventoryFlags;

static __forceinline unsigned int InventoryOwnerId(CCCreature *owner)
{
    return owner->CGameObject_data.Get();
}

namespace Audio
{
unsigned char __cdecl ShouldPlayMovementSound(CCCreature *creature); // 0x007C4A80
}

static __forceinline const ResRef *TemplateResourceAddress(const ResRef &resource)
{
    return &resource;
}

template __declspec(noinline) void std::vector<ECBase::ECString>::resize(size_type count);

template __declspec(noinline) void std::vector<TintBlock>::push_back(const TintBlock &value);

static __forceinline void SetNodeHidden(Graphics::IRenderableNode *node, bool hidden)
{
    node->SetRenderFlag(0x400, hidden);
}

extern const unsigned int DAT_00AF0468;

template __declspec(noinline) CCCreature::SoundSetMap::iterator CCCreature::SoundSetMap::_Mybase::lower_bound(
    const ECBase::ECString &key);

extern Eclipse::IGraphicsInternal *g_graphics;

extern LodManager g_lodManager;

template __declspec(noinline) void std::list<unsigned int>::pop_front();
template __declspec(noinline) void std::list<SubAction *>::push_front(SubAction *const &);
template __declspec(noinline) void std::list<SubAction *>::push_back(SubAction *const &);

namespace Items
{
ECBase::ECString __cdecl GetVariationModelName(unsigned short baseItem, unsigned char variation);
}

using ECBase::ECString;
using GraphicsStructures::Morph;

template __declspec(noinline) void std::vector<unsigned int>::push_back(const unsigned int &);

extern const unsigned char DAT_00B593FC; // 6: creature game object type ID

template <class T, template <class> class L> static __forceinline void DeleteAttribute(SmartData::Attribute<T *, L> &a)
{
    if (a.Get())
    {
        delete a.Get();
        a.Set(0);
    }
}

static __forceinline Morph::NodeInfo &FindNode(Morph *morph, const ECString &name)
{
    Morph::NodeMap &nodes = morph->nodes;
    if (!nodes.empty())
    {
        Morph::NodeMap::Base::iterator it = nodes.find(name);
        if (it != nodes.end())
            return it->second;
    }
    return nodes.defaultValue;
}

static __forceinline CCPlayer *GetPlayer(CClientExoApp *app)
{
    return app->player;
}

static __forceinline float ReadPortraitFloat(Gff4::BlockRef &block, unsigned field)
{
    float fallback;
    memset(&fallback, 0, sizeof(fallback));
    return block.GetFloat(field, fallback);
}

template <class T> static __forceinline T &RingElement(FixedArray<T> &values, unsigned index)
{
    return index >= values.Size() ? FixedArray<T>::s_default : values.Data()[index];
}

template <bool ordered>
static __forceinline MeleeRing::Place *&StoreCornerAndGetPlace(FixedArray<MeleeRing::Place *> &places, unsigned index,
                                                               Vector4f &corner, const Vector4f &result)
{
    if (index >= places.Size())
    {
        if (ordered)
            _ReadWriteBarrier();
        corner.v = result.v;
        return FixedArray<MeleeRing::Place *>::s_default;
    }
    if (ordered)
        _ReadWriteBarrier();
    corner.v = result.v;
    return places.Data()[index];
}

unsigned __cdecl RandomBelow(unsigned limit);

inline SoundPlayParams::SoundPlayParams()
{
    flags = 0;
}

static __forceinline SoundPlayParams *ControlledPlaybackParams(SoundPlayParams &params)
{
    params.occludable = 0;
    params.flags = 0xc;
    params.cutscene = 1;
    return &params;
}

// FUNCTION: 0x005066E0 ECBase::ECHashMap<ECBase::ECString,Resources>::Contains
template bool CCCreature::SoundSetMap::Contains(const ECBase::ECString &key);

extern int g_timeBeforeDecay;

static __forceinline bool IteratorValid(const ItemIteratorHandle &it)
{
    return it.handle && it.handle->IsValidBool();
}

namespace Physics
{
RigidBodyPrototype *MakeCapsuleBody(float radius, float height, const Vector3f &pos, const Quaternion &orientation);

IPhysicsActor *GetActorOwner(NxActor *actor);

int GetActorRoomId(NxActor *actor);

void SetActorObjectId(NxActor *actor, int objectId);

} // namespace Physics

int __fastcall ControlledCreatureId(CCParty *party);

static __forceinline float CreatureProperties_GetFloat(CreatureProperties *props, unsigned int index)
{
    if (index < props->size() && (*props)[index] != 0)
        return (*props->GetProperty(index))->GetTotal();
    return 0.0f;
}

static __forceinline double ReadStatValue(SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> *attr,
                                          unsigned int idx)
{
    CCCreatureStats *st = attr->Get();
    CreatureProperties *props = &st->properties;
    if (idx < props->size() && (*props)[idx] != 0)
    {
        CreatureProperty *o = *props->GetProperty(idx);
        return o->GetTotal();
    }
    return 0.0f;
}

int __cdecl GetAbilityType(unsigned int ability, int hint);

static __forceinline float CreatureProperties_GetCurrent(CreatureProperties *props, unsigned int id)
{
    static CreatureProperty *const empty = 0;
    CreatureProperty *const *p = id < props->size() ? &(*props)[id] : &empty;
    if (*p)
        return (*props->GetProperty(id))->GetCurrent();
    return 0.0f;
}

static __forceinline void InitMovementWorld(MovementController &mc, Pathfinding::World *world)
{
    MovementPath *&current = mc.path;
    MovementPath *primary = mc.primaryPath;
    primary->world = world;
    current = mc.primaryPath;
}

static __forceinline void AddActionProgressMember(SmartData::IAttribute *self, const ECBase::ECString &name,
                                                  SubActionProgress *value)
{
    unsigned int key = Crc32Wide(name.c_str(), static_cast<int>(name.size()));
    self->AddMember(key, &value->progress);
    self->SetMemberName(&name, key);
}

static __forceinline void AddClassRank(ECBase::ECDynArray<ClassRank *> *arr, ClassRank *__restrict created,
                                       ClassRank *added, unsigned int classId, unsigned int value)
{
    created->classId.Set(classId);
    created->rank.Set(value);
    arr->push_back(added);
}

static __forceinline int GetLocalIntByMode(ScriptVariableTable *table, unsigned mode)
{
    ScriptVariableKey key;
    key.mode = mode;
    return table->ForScript_GetLocalInt(&key);
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
void SwitchWeaponSetMessage::vf1C(int, int)
{
}

void SwitchWeaponSetMessage::vf20(int, int, int, int)
{
}

void SwitchWeaponSetMessage::vf24(int, int)
{
}

void SwitchWeaponSetMessage::vf28(int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void SwitchWeaponSetMessage::Read(Messages::DataStream *stream)
{
    stream->ReadUInt32(&weaponSet);
}

Messages::ClassInfo SwitchWeaponSetMessage::s_classInfo = {-1, 0};

// FUNCTION: 0x0054B380 ECBase::ECDynArray<ECString>::FindOrAppend

// FUNCTION: 0x0069E280
ECBase::ECString CreaturePoolRef::GetName()
{
    ECBase::ECString result;

    if (ptr)
        result = ptr->nameMember;
    return result;
}

// FUNCTION: 0x0069E300
void CreaturePoolRef::SetAvailable(bool available)
{
    if (ptr != 0)
    {
        ptr->flag1C = available;
    }
}

// FUNCTION: 0x0069E310
unsigned char CreaturePoolRef::GetAvailable()
{
    unsigned char result = 0;
    if (ptr != 0)
    {
        result = ptr->flag1C;
    }
    return result;
}

// FUNCTION: 0x0069E320
Messages::ClassInfo *AcquireItemMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x0069E360
Messages::ClassInfo *DropItemMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x0069E3A0
Messages::ClassInfo *UnequipItemMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x0069E3E0
Messages::ClassInfo *SwitchWeaponSetMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x0069E420
void SwitchWeaponSetMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// FUNCTION: 0x0069E480
void CCCreature::SetIsPlayerCharacter(unsigned char isPlayerCharacter)
{
    charType = isPlayerCharacter;
}

// FUNCTION: 0x0069E490
void CCCreature::CreateOffscreenIndicatorFloaty()
{
    if (offscreenIndicatorFloaty == 0)
    {
        offscreenIndicatorFloaty = FloatyLayer::Get()->AddFloaty(this, 5);
    }
}

// FUNCTION: 0x0069E4C0
void CCCreature::RemoveFloaty()
{
    if (offscreenIndicatorFloaty != 0)
    {
        FloatyLayer::Get()->RemoveFloaty(offscreenIndicatorFloaty);
        offscreenIndicatorFloaty = 0;
    }
}

// FUNCTION: 0x0069E4F0
void CCCreature::CreateStatsFloaty()
{
    if (statsFloaty == 0)
    {
        statsFloaty = FloatyLayer::Get()->AddFloaty(this, 1);
    }
}

// FUNCTION: 0x0069E520
void CCCreature::DestroyStatsFloaty()
{
    if (statsFloaty != 0)
    {
        FloatyLayer::Get()->RemoveFloaty(statsFloaty);
        statsFloaty = 0;
    }
}

// FUNCTION: 0x0069E550
void CCCreature::SetLightSubsetIndex(int index)
{
    if (index != lightSubsetIndex)
    {
        AnimBase *anim = GetAnimation();
        if (anim != 0)
        {
            if (anim->SetFlaggedMeshValue(index))
            {
                lightSubsetIndex = index;
            }
        }
    }
}

// FUNCTION: 0x0069E590
void CCCreature::StopAllSounds()
{
    soundEmitter.StopAllInstances();
    soundEmitter2.StopAllInstances();
}

// FUNCTION: 0x0069E5B0
bool CCCreature::OnAttachPointEvent(AnimEvent *event)
{
    static int s_syncAlignAttachPointEnabled = 1;
    if (syncAlign.partnerId != -1 && s_syncAlignAttachPointEnabled != 0)
    {
        bool flag = event->type == 0x25;
        const wchar_t *str = event->value;
        ECBase::ECString s(str);
        float f = ((&s))->WideToFloat();
        float zero = 0.0f;
        if (f > zero)
        {
            syncAlign.AttachRecord(flag);
        }
        syncAlign.SetRate(f);
    }
    return true;
}

// FUNCTION: 0x0069E690
bool CCCreature::SwingIsMainHand(AnimEvent *event)
{
    ECBase::ECString text(event->value);
    return text.Find(L"|Left", 0) == -1;
}

// FUNCTION: 0x0069E720
bool CCCreature::EventStringHasPlayHit(AnimEvent *event)
{
    ECBase::ECString text(event->value);
    return text.Find(L"|PlayHit", 0) >= 0;
}

// FUNCTION: 0x0069E7B0
unsigned int CCCreature::GetHandWeaponSoundMaterial(AnimEvent *event, const bool *hand)
{
    bool mainHand = hand ? *hand : SwingIsMainHand(event);
    return mainHand ? mainHandSoundMaterial : offHandSoundMaterial;
}

// FUNCTION: 0x0069E7F0
bool CCCreature::BuildMovementSoundKey(AnimEvent *event, unsigned int *key)
{
    if (Audio::ShouldPlayMovementSound(this))
    {
        const wchar_t *name = event->value;
        unsigned int crc = ECBase::ECString(name).Trim(L" \t").ToLowerAscii().Crc32();
        key[0] = 2;
        key[2] = bodySoundMaterial;
        key[1] = crc;
        return true;
    }
    return false;
}

// FUNCTION: 0x0069E8E0
bool CCCreature::BuildProjectileLoadSoundKey(AnimEvent *event, unsigned int *key)
{
    key[0] = 3;
    key[1] = 0x5ff7e447;
    key[2] = GetHandWeaponSoundMaterial(event, 0);
    return true;
}

// FUNCTION: 0x0069E910
bool CCCreature::BuildProjectileFireSoundKey(AnimEvent *event, unsigned int *key)
{
    key[0] = 3;
    key[1] = 0x85e1df32;
    key[2] = GetHandWeaponSoundMaterial(event, 0);
    return true;
}

// FUNCTION: 0x0069E940
bool CCCreature::BuildSwishSoundKey(AnimEvent *event, unsigned int *key)
{
    key[0] = 3;
    key[1] = 0xa3347e2b;
    key[2] = GetHandWeaponSoundMaterial(event, 0);
    return true;
}

// FUNCTION: 0x0069E970
bool CCCreature::BuildEquipSoundKey(AnimEvent *event, unsigned int *key, bool right)
{
    key[0] = 3;
    key[1] = 0xf8eb75ab;
    key[2] = GetHandWeaponSoundMaterial(event, &right);
    return true;
}

// FUNCTION: 0x0069E9A0
bool CCCreature::BuildUnequipSoundKey(AnimEvent *event, unsigned int *key, bool right)
{
    key[0] = 3;
    key[1] = 0x8dfc4c37;
    key[2] = GetHandWeaponSoundMaterial(event, &right);
    return true;
}

// FUNCTION: 0x0069E9D0
LookAt *CCCreature::GetLookAt()
{
    if (lookAt == 0)
    {
        lookAt = new LookAt(this);
    }
    return lookAt;
}

// FUNCTION: 0x0069EA50
void CCCreature::SetLookAtEnabled(bool enabled)
{
    if (lookAtEnabled)
    {
        if (!enabled)
        {
            if (GetLookAt() != 0)
            {
                LookAt *l = GetLookAt();
                l->ResetToNeutral();
            }
        }
        lookAtEnabled = enabled;
        return;
    }
    lookAtEnabled = enabled;
}

// FUNCTION: 0x0069EAA0
void CCCreature::SetLookAtTarget(int id, int slot)
{
    GetLookAt()->SetTargetSlot(id, slot);
}

// FUNCTION: 0x0069EAC0
void CCCreature::SetLookAtOffset(float yaw, float pitch)
{
    GetLookAt()->SetNeutralOffset(yaw, pitch);
}

// FUNCTION: 0x0069EAF0
void CCCreature::UpdateLookAt(float dt)
{
    if (lookAtEnabled)
    {
        if (GetLookAt())
        {
            GetLookAt()->Update(dt);
        }
    }
}

// FUNCTION: 0x0069EB30
void CCCreature::MarkEffectsDirty()
{
    effectsDirty = true;
}

// FUNCTION: 0x0069EB40
void CCCreature::SEffectsHolder_SetAbilityUpkeepCost(float value)
{
    abilityUpkeepCost.Set(value);
}

// FUNCTION: 0x0069EB60
void CCCreature::ApplyControllerInteraction(unsigned char flag)
{
    if (physicsController == 0)
    {
        return;
    }
    if (flag && visible != 0)
    {
        physicsController->SetInteraction(0);
        return;
    }
    physicsController->SetInteraction(1);
}

// FUNCTION: 0x0069EBB0
void CCCreature::SetControllerInteractionCount(unsigned char count)
{
    controllerInteractionCount = count;
    ApplyControllerInteraction(count);
}

// FUNCTION: 0x0069EBD0
void CCCreature::RefreshControllerInteraction()
{
    ApplyControllerInteraction(controllerInteractionCount > 0);
}

// FUNCTION: 0x0069EBF0
CastRecord &CastRecord::operator=(const CastRecord &other)
{
    const CastRecord *o = &other;
    ability = o->ability;
    targetId = o->targetId;
    result = o->result;
    impactCounter = o->impactCounter;
    _mm_store_ps(&location.x, _mm_load_ps(&o->location.x));
    eventName = o->eventName;
    itemId = o->itemId;
    targetHook = o->targetHook;
    return *this;
}

// FUNCTION: 0x0069EC40
void CCItem::RemoveAllEffectsCallback(CCItem *item)
{
    item->RemoveAllEffects();
}

// FUNCTION: 0x0069EC50
void CCItem::ApplyAllEffectsCallback(CCItem *item)
{
    item->ApplyAllEffects(0);
}

// FUNCTION: 0x0069EC70
TintBlock::TintBlock(const TintBlock &src) : name(src.name)
{
    Colour(0).Math::VectorUA4f::VectorUA4f(src.Colour(0));
    Colour(1).Math::VectorUA4f::VectorUA4f(src.Colour(1));
    Colour(2).Math::VectorUA4f::VectorUA4f(src.Colour(2));
    Colour(3).Math::VectorUA4f::VectorUA4f(src.Colour(3));
    Colour(4).Math::VectorUA4f::VectorUA4f(src.Colour(4));
    Colour(5).Math::VectorUA4f::VectorUA4f(src.Colour(5));
    Colour(6).Math::VectorUA4f::VectorUA4f(src.Colour(6));
    Colour(7).Math::VectorUA4f::VectorUA4f(src.Colour(7));
    Colour(8).Math::VectorUA4f::VectorUA4f(src.Colour(8));
    Colour(9).Math::VectorUA4f::VectorUA4f(src.Colour(9));
}

// FUNCTION: 0x0069ED50
unsigned char CCCreature::RenderPortrait()
{
    unsigned char result = 1;
    if (portraitRenderer != 0)
        result = portraitRenderer->Render(0, 1, 1);
    return result;
}

// FUNCTION: 0x0069ED70
Messages::ClassInfo *HideAbilityHeaderMessage::GetType() const
{
    return StaticClassInfo();
}

// CreatePhysicsController unwinds its local capsule descriptor through this destructor.
// FUNCTION: 0x0069EDB0 Physics::SCtrlCapsuleDesc::~SCtrlCapsuleDesc

// FUNCTION: 0x0069EDC0
void CCCreature::DestroyPhysicsController()
{
    if (physicsController != 0)
    {
        Physics::IControllerHitHandler *obj = physicsController->GetUserObject();
        if (obj != 0)
        {
            physicsController->SetUserObject(0);
            delete obj;
        }
        physicsController->QueueRelease();
        physicsController = 0;
    }
}

// FUNCTION: 0x0069EE10
float CCCreature::GetControllerHeight()
{
    float r;
    if (GetHeight(false) < 1.7000000476837158)
    {
        r = GetHeight(false);
    }
    else
    {
        r = 1.7f;
    }
    return r;
}

// FUNCTION: 0x0069EE60
void CCCreature::MarkPlacementDirty(bool applyAtOnce)
{
    placementDirty = 1;
    this->applyAtOnce = applyAtOnce;
}

// FUNCTION: 0x0069EE80
int CCCreature::QueueStartConversation(int targetId, void *name, int a, ECBase::ECString *b)
{
    CDataArrays *arr = new CDataArrays();
    arr->SetObject(0, targetId);
    arr->SetString(0, b);
    QueueNewCommand(ScriptConst::COMMAND_TYPE_START_CONVERSATION, arr, (int)name, a, 0, -1, 1);
    return 1;
}

// FUNCTION: 0x0069EF30
int CCCreature::QueueMoveToLocation(void *pos, int run, float f, int a, int b, int c, int d, int e, int g, int h, int i)
{
    CDataArrays *arr = new CDataArrays();
    arr->SetFlag(1, run);
    arr->SetFloat(0, f);
    arr->SetVector(0, (Math::Vector4f *)pos);
    arr->SetFlag(6, a);
    arr->SetInteger(0, b);
    arr->SetFlag(9, h);
    arr->SetFlag(0xc, i);
    QueueNewCommand(ScriptConst::COMMAND_TYPE_MOVE_TO_LOCATION, arr, c, d, e, g, 1);
    return 1;
}

// FUNCTION: 0x0069F030
bool CAppearance::IsCombatHumanoid(unsigned int aprRow)
{
    bool found = false;
    ECBase::ECString rowText;
    if (g_rules != 0)
    {
        if (g_rules->GetString(2, aprRow, 0xde80b418, &rowText))
        {
            bool hit;
            {
                hit = rowText.find("combat_humanoid", 0) != -1;
            }
            if (hit)
            {
                found = true;
            }
        }
    }
    return found;
}

// FUNCTION: 0x0069F110
bool CCCreature::HasEquippableSlotMatch(CCItem *item)
{
    return (item->GetEquippableSlots() & equippableSlotMask) != 0;
}

// FUNCTION: 0x0069F140
bool CCCreature::InPartyByte()
{
    return inPartyByte;
}

// FUNCTION: 0x0069F150
bool CCCreature::UpdateApproachTimeout()
{
    bool active = approachTimer > 0;
    approachTimerActive = active;
    return !active;
}

// FUNCTION: 0x0069F170
void CCCreature::UpdateModelLoads()
{
    CCObject::UpdateModelLoads();
}

// FUNCTION: 0x0069F180
unsigned char CCCreature::SetModelLodLevel(int level)
{
    unsigned char r;
    if (pendingAppearance != 0)
    {
        r = 1;
    }
    else
    {
        r = CCObject::SetModelLodLevel(level);
    }
    if (r)
    {
        UpdateAILevel();
    }
    return r;
}

// FUNCTION: 0x0069F1D0
void CCCreature::SetModelLodMask(unsigned int mask)
{
    CCObject::SetModelLodMask(mask);
}

// FUNCTION: 0x0069F1E0
void CCCreature::SetPlotDestination(bool value)
{
    if (isPlotDestination != static_cast<unsigned char>(value))
    {
        isPlotDestination = value;
        UpdatePlotMarker();
    }
}

// FUNCTION: 0x0069F200
void CCCreature::RefreshInputEffectGroups()
{
    {
        PopInputMode(L"Effect_DisableInput");
    }
    {
        PopInputMode(L"Effect_DisableMovement");
    }
    unsigned int flags = GetEffectsFlags();
    if (flags & 0x80)
    {
        PushInputMode(L"Effect_DisableInput");
    }
    if (flags & 1)
    {
        PushInputMode(L"Effect_DisableMovement");
    }
}

// Caps a ranged attack's reach at 60.0f. Defined as a __thiscall member even
// though it never reads `this`, matching the exe callers that load ecx.
// FUNCTION: 0x0069F330
float CCCreature::ClampReach60(float value)
{
    return value < 60.0 ? value : 60.0f;
}

// FUNCTION: 0x0069F360
void CCCreature::SetDecayDelay(int delay)
{
    int now = g_timeBeforeDecay;
    int fade = s_corpseFadeMs;
    int elapsed = now - decayTime;
    decayDelaySet = true;
    if (elapsed >= fade)
    {
        decayTime = now - fade - delay - 1;
    }
}

// FUNCTION: 0x0069F3A0
void CCCreature::SnapshotAppearance()
{
    if (appearanceSnapshot != 0)
    {
        delete appearanceSnapshot;
        appearanceSnapshot = 0;
    }
    appearanceSnapshot = new CAppearance();
    appearanceSnapshot->CopyFrom(appearance);
}

// FUNCTION: 0x0069F440
void CCCreature::ForScript_InitHeartbeat(float interval)
{
    heartbeatPeriod = interval;
    heartbeatTimer = 0.0f;
}

// FUNCTION: 0x0069F460
void CCCreature::ForScript_EndHeartbeat()
{
    heartbeatPeriod = 0.0f;
    heartbeatTimer = 0.0f;
}

// FUNCTION: 0x0069F470
bool CCCreature::ReleasePortrait()
{
    if (portraitRenderer != 0)
    {
        delete portraitRenderer;
        portraitRenderer = 0;
    }
    return true;
}

// FUNCTION: 0x0069F4A0
void CCCreature::SetIsStatue(bool on)
{
    isStatue = on;
    if (on)
    {
        ForScript_ClearAllCommands(1, 1);
        SetAnimationPaused(true);
        Play(GetNextAnimation(), 1.0f, -2.0f, 1);
        SetMovementSpeedMultiplier(0.0f);
        return;
    }
    SetAnimationPaused(false);
    SetMovementSpeedMultiplier(1.0f);
}

// FUNCTION: 0x0069F530
int CCCreature::MergeAttackResults(int a, int b)
{
    int r = 0;
    if (a == 2)
        a = 1;
    if (b == 2)
        b = 1;
    else if (b == 0)
        r = a;
    if (b != 0)
    {
        if (a == 0)
            r = b;
        else
        {
            if (a == 1)
            {
                if (b == 1 || b == 3)
                    r = 1;
                else
                    _ReadWriteBarrier();
            }
            else if (a == 3)
            {
                if (b == 1)
                    r = 1;
                else if (b == 3)
                    r = a;
            }
            else if (a == 4)
                r = 1;
        }
    }
    return r;
}

// The base slot is a no-op (Stub::NoOp_4's body); CCCreature and CCPlaceable override it.
void CCObject::SetPlotDestination(bool)
{
}

// FUNCTION: 0x0069F590
void CCCreature::SetAnimationPaused(unsigned char paused)
{
    CCObject::SetAnimationPaused(paused);
    if (paused)
        GetLookAt()->Disable();
    else
        GetLookAt()->Enable();
}

// FUNCTION: 0x0069F5C0 SoundPlayParams::SoundPlayParams

// FUNCTION: 0x0069F5E0
void SoundEmitter::SetPosition(const Math::Vector4f *pos)
{
    if (Vector3::NotEquals(&position, pos))
    {
        position.v = pos->v;
        dirty = 1;
    }
}

// FUNCTION: 0x0069F620
void AnimBase::SetWeightRequest(int slot, int mode, float value, float blend)
{
    weightRequests.SetRequest(slot, mode, value, blend);
}

// FUNCTION: 0x0069F670
CommandParameterBlock::CommandParameterBlock()
{
    speed = 1.0f;
    animationId = 0;
    playFlag = 0;
    animationType = 1;
}

// FUNCTION: 0x0069F6A0
TintBlock &TintBlock::operator=(const TintBlock &source)
{
    name = source.name;
    Colour(0).Math::VectorUA4f::VectorUA4f(source.Colour(0));
    Colour(1).Math::VectorUA4f::VectorUA4f(source.Colour(1));
    Colour(2).Math::VectorUA4f::VectorUA4f(source.Colour(2));
    Colour(3).Math::VectorUA4f::VectorUA4f(source.Colour(3));
    Colour(4).Math::VectorUA4f::VectorUA4f(source.Colour(4));
    Colour(5).Math::VectorUA4f::VectorUA4f(source.Colour(5));
    Colour(6).Math::VectorUA4f::VectorUA4f(source.Colour(6));
    Colour(7).Math::VectorUA4f::VectorUA4f(source.Colour(7));
    Colour(8).Math::VectorUA4f::VectorUA4f(source.Colour(8));
    Colour(9).Math::VectorUA4f::VectorUA4f(source.Colour(9));
    return *this;
}

// Compiler-emitted COMDAT: the base destructor of CWalkHitInfo (its constructor 0x006A43F0 emits the vftable).
// FUNCTION: 0x0069F740 Math::CollisionOutputParameter::~CollisionOutputParameter

// FUNCTION: 0x0069F750 MoveUpdateFrame::MoveUpdateFrame

// FUNCTION: 0x0069F780 std::pair<ECBase::ECString const,Resources>::~pair

// FUNCTION: 0x0069F7E0
CombatTreeSetRecord &CombatTreeSetRecord::operator=(const CombatTreeSetRecord &source)
{
    this->weaponSet = source.weaponSet;
    name = source.name;
    this->desc = source.desc;
    return *this;
}

// FUNCTION: 0x0069F810
bool SyncAlign::IsRatePositive()
{
    if (record != 0)
    {
        return record->rate > Math::EPSILON ? 1 : 0;
    }
    return false;
}

// FUNCTION: 0x0069F840
bool SyncAlign::IsRateNegative()
{
    if (record != 0)
    {
        return record->rate < -9.999999974752427e-07f ? 1 : 0;
    }
    return false;
}

float SyncAlign::s_dwarfOffset = 1.0f;

// FUNCTION: 0x0069F870
CreaturePool::CreaturePool(const ECBase::ECString &name)
{
    nameMember = name;
    flag1C = true;
}

// FUNCTION: 0x0069F8D0
void SubActionProgress::SetValue(float value)
{
    if (value != 0.0f && value != 1.0f)
    {
        interrupted = 0;
    }
    float r;
    if (value > 0.0f && value < 1.0f)
        r = value;
    else if (!(value > 0.0f))
        r = 0.0f;
    else
        r = 1.0f;
    progress.Set(r);
}

// FUNCTION: 0x0069F930
inline __declspec(noinline) Messages::ClassInfo *CCCreature::StaticClassInfo(){
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())}

SubActionProgress *CCObject::GetOrCreateSubActionProgress()
{
    return 0;
}

// FUNCTION: 0x0069F990 std::pair<ECBase::ECString const,Resources>::pair
template __declspec(noinline) std::pair<const ECBase::ECString, Resources>::pair(const ECBase::ECString &,
                                                                           const Resources &);

// FUNCTION: 0x0069F9F0
void Gff4::Handle::SetReferenceNull()
{
    block->RemoveChild(blockOffset);
}

// FUNCTION: 0x0069FA00
int ItemLocation::CountItemsIf(unsigned char (*predicate)(CCItem *))
{
    int count = 0;
    ItemIteratorHandle handle(this);

    while (handle.handle ? handle.handle->IsValidBool() : false)
    {
        if (!handle.handle)
            break;
        CCItem *item = handle.handle->Current();
        if (item && predicate(item))
            ++count;
        if (!handle.handle)
            break;
        handle.handle->Next();
    }
    return count;
}

// FUNCTION: 0x0069FAB0 std::pair<ECBase::ECString const,Resources>::pair

// Compiler-emitted COMDAT: the copy GOG keeps is this object's (its EH unwind code calls it).
// FUNCTION: 0x0069FB10 std::vector<TintBlock,std::allocator<TintBlock> >::size

// FUNCTION: 0x0069FB40 SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0069FC20 SmartData::operator==<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>

// FUNCTION: 0x0069FC90 PartLookAtController::~PartLookAtController

// FUNCTION: 0x0069FCC0
void CreaturePoolRef::Ensure(const ECBase::ECString &name)
{
    if (ptr == 0)
    {
        ptr = new CreaturePool(name);
    }
}

// FUNCTION: 0x0069FD40
Messages::Message *SwitchWeaponSetMessage::Clone()
{
    return new SwitchWeaponSetMessage(*this);
}

// FUNCTION: 0x0069FDB0
ECBase::ECString *SwitchWeaponSetMessage::GetName()
{
    static ECBase::ECString s_name(L"SwitchWeaponSetMessage");
    return &s_name;
}

// FUNCTION: 0x0069FE20
CCCreatureStats *CCCreature::GetStats()
{
    CCCreatureStats *s = stats.Get();
    if (s->creatureAbilities != 0)
    {
        return stats.Get();
    }
    return 0;
}

// FUNCTION: 0x0069FE50
void CCCreature::PlaySoundSetVoice(int strId, unsigned char force)
{
    if (!soundSetName.empty())
    {
        ECBase::ECString local_2c(soundSetName);
        ECBase::ECString local_28;
        ECBase::ECString local_0c;
        Conversation::BuildVoiceOverName(strId, soundSetName, &local_28, &local_0c);
        local_2c = local_0c;
        AnimBase *anim = GetAnimation();
        if (anim != 0)
        {
            if (force != 0 && anim->HasVoice())
            {
                anim->StopVoice(false, true);
            }
            EclipseGame *game = GetEclipseGame();
            int nonZero = (game->captureFrameRate != 0.0f) ? 1 : 0;
            anim->PlayVoice(local_2c, local_0c, local_28, ((unsigned char)nonZero == 0), true,
                            &soundEmitter.reverbPreset);
        }
    }
}

// FUNCTION: 0x0069FFB0
void CCCreature::SetHighlighted(bool value)
{
    CCObject::SetHighlighted(value);
    CCPlaceable *p = g_clientExoApp->GetPlaceableById(bodyBagId);
    if (p != 0 && p->isBodyBag != 0)
    {
        p->SetHighlighted(value);
    }
}

// FUNCTION: 0x0069FFF0
void CCCreature::SetMouseOver(int value)
{
    mouseOver = (unsigned char)value;
    UpdateGlow();
    CCPlaceable *bag = g_clientExoApp->GetPlaceableById(bodyBagId);
    if (bag != 0 && bag->isBodyBag != 0)
    {
        bag->SetMouseOver(value);
    }
}

// FUNCTION: 0x006A0040
void CCCreature::ResumeLookAt()
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        if (GdaTables::GetAnimDisableLookAt(anim->currentAnimId))
        {
            LookAt *look = GetLookAt();
            look->ResetToNeutralNoRestart();
            return;
        }
        if (GetLookAt()->state != 1)
        {
            if (GetLookAt()->state != 2)
            {
                LookAt *look = GetLookAt();
                look->Enable();
            }
        }
    }
}

// FUNCTION: 0x006A00B0
void CCCreature::OnCommandStarted(int commandType)
{
    if (commandType != 0x20)
    {
        syncAlign.SetRate(0.0f);
    }
}

// FUNCTION: 0x006A00D0
void CCCreature::SetEquippedItemsEffectsActive(bool active)
{
    unsigned int count = equipment.Get()->CountItems();
    unsigned int i = 0;
    if (active)
    {
        if (count > 0)
        {
            do
            {
                CCItem *item = equipment.Get()->GetItemByIndex(i);
                if (item != 0)
                {
                    item->ApplyAllEffects(0);
                }
                i = i + 1;
            } while (i < count);
            return;
        }
    }
    else if (count > 0)
    {
        do
        {
            CCItem *item = equipment.Get()->GetItemByIndex(i);
            if (item != 0)
            {
                item->RemoveAllEffects();
            }
            i = i + 1;
        } while (i < count);
    }
}

// FUNCTION: 0x006A0160
AttackRecord *CCCreature::GetMainHandAttackRecord()
{
    return attackRecords.Get(0);
}

// FUNCTION: 0x006A0170
AttackRecord *CCCreature::GetOffHandAttackRecord()
{
    return attackRecords.Get(1);
}

// FUNCTION: 0x006A0180
CastRecord *CCCreature::GetCastRecord()
{
    return attackRecords.GetCastRecord();
}

// FUNCTION: 0x006A0190
void CCCreature::OnOrientationChanged()
{
    CCObject::OnOrientationChanged();
    MarkPlacementDirty(false);
}

// FUNCTION: 0x006A01B0
void CCCreature::ForScript_EnableWeaponTrail(bool enable)
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        weaponTrailsEnabled = (unsigned char)enable;
        anim->SetWeaponTrailsEnabled(enable);
    }
}

// FUNCTION: 0x006A01E0
int CCCreature::PickPauseTwitchAnimation()
{
    int result = 0;
    int mode = g_clientExoApp->GetGameMode();
    if (mode >= 0 && (mode <= 1 || mode == 3))
    {
        result = rand() % 5 + 0x280;
    }
    return result;
}

// FUNCTION: 0x006A0220
void CCCreature::PlayImpactSound(int weaponMaterial, Math::Vector4f *position)
{
    bool bVar2 = false;
    int local_88;

    local_88 = appearance->GetSlotMaterialType(bVar2);
    C2DASource *table = g_rules->gdaStore->FindTable(0x59);
    if (table != 0)
    {
        table->GetIntByRowId(local_88, 0xbb8ad13b, &local_88);
    }
    ECBase::ECString name;
    table = g_rules->gdaStore->FindTable(0x99);
    if (table != 0)
    {
        table->GetStringByRowId(local_88, 0xb49ca166, &name);
    }
    if (name.size() == 0 || name == "INVALID")
        name = ECBase::ECString("Unknown");
    unsigned int crc = name.Trim(L" \t").ToLowerAscii().Crc32();
    ECBase::ECString result;
    table = g_rules->gdaStore->FindTable(0x9a);
    if (table != 0)
    {
        if (table->GetStringByRowId(weaponMaterial, crc, &result))
        {
            (SoundManager::Get())->PlayOneShot(&result, position, false, 0);
        }
    }
}

// FUNCTION: 0x006A0480
CCObject *CCCreature::GetAttackTarget(AttackRecord *record)
{
    if (record == 0)
        return 0;
    return g_clientExoApp->GetObjectById(record->targetId);
}

// FUNCTION: 0x006A04A0
bool CCCreature::BuildAttackImpactSoundKey(AnimEvent *event, unsigned int *key)
{
    unsigned int uVar5 = 0;
    unsigned int uVar4 = 0;
    unsigned int local = 0;
    AttackRecord *record;
    if (SwingIsMainHand(event))
    {
        record = GetMainHandAttackRecord();
    }
    else
    {
        record = GetOffHandAttackRecord();
    }
    if (record != 0)
    {
        int type = record->result;
        if (type == 0 || type == 3 || type == 8)
        {
            return true;
        }
        CCObject *target = GetAttackTarget(record);
        if (target != 0)
        {
            if (target->GetCreature() != 0)
            {
                uVar4 = target->GetCreature()->bodySoundMaterial;
                uVar5 = 0x9a;
                local = GetHandWeaponSoundMaterial(event, 0);
            }
            else
            {
                if (target->AsPlaceable() != 0)
                {
                    uVar4 = GetHandWeaponSoundMaterial(event, 0);
                    uVar5 = 0x5d;
                    local = target->AsPlaceable()->appearance;
                }
            }
        }
    }
    unsigned int *k = key;
    k[0] = 4;
    k[1] = uVar5;
    k[2] = uVar4;
    k[3] = local;
    return true;
}

// FUNCTION: 0x006A0590
unsigned int CCCreature::GetSurfaceSoundRow()
{
    return surfaceSoundRow & 0xf;
}

// FUNCTION: 0x006A05A0
unsigned int CCCreature::GetVegetationSoundRow()
{
    return surfaceSoundRow >> 4;
}

// FUNCTION: 0x006A05B0
void CCCreature::ForwardAnimationEventToMovementController(AnimEvent *event)
{
    movementController.OnAnimEvent(event);
}

// FUNCTION: 0x006A05C0
bool CCCreature::OnHideShowNodeEvent(AnimEvent *event)
{
    AnimBase *anim = GetAnimation();
    int type = event->type;
    const wchar_t *nameStr = event->value;
    int isHide = (type == 0x27);
    int isShow = (type == 0x28);
    ECBase::ECString nodeName(nameStr);
    Graphics::IBaseObject *model = anim->modelLods->currentModel;
    if (model != 0)
    {
        Graphics::IRenderableNode *node = model->FindRenderableNodeByName(&nodeName);
        if (node != 0)
        {
            if (isHide)
            {
                node->SetRenderFlag(0x400, true);
            }
            else if (isShow)
            {
                node->SetRenderFlag(0x400, false);
            }
        }
    }
    return true;
}

// FUNCTION: 0x006A06B0
void CCCreature::ReleaseAnimationState()
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        anim->Unload();
        anim->modelActivatedCallback = 0;
        anim->modelActivatedCallbackArg = 0;
    }
    if (pendingAppearance != 0)
    {
        delete pendingAppearance;
        pendingAppearance = 0;
    }
    movementController.ReleaseAnimController();
}

// FUNCTION: 0x006A0710
void CCCreature::ReloadHeldItemModels()
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        if (anim->flags & 2)
        {
            ((AnimBaseWield *)anim)->UnloadWeapons();
        }
    }
}

// FUNCTION: 0x006A0730
void CCCreature::ReloadHeldItemModel(unsigned char slot)
{
    AnimBaseWield *anim = static_cast<AnimBaseWield *>(GetAnimation());
    if (anim != 0 && (anim->flags & 2) != 0)
    {
        anim->ResetWeaponLods(slot);
    }
}

// FUNCTION: 0x006A0750
void CCCreature::MakeAmmunition(int ammoBaseItem, CCItem *launcher, int weaponSet)
{
    if ((g_inventoryFlags & 0x200) == 0)
    {
        CCItem *item = new CCItem(-1, (int)ammoBaseItem);
        item->defaultAmmo.Set(true);
        item->droppable = 0;
        ECBase::ECString str;
        g_rules->GetString(6, item->GetBaseItem(), 0x575cb751, &str);
        if (!str.empty())
        {
            item->LoadTemplate(TemplateResourceAddress(str), false, 0);
        }
        int tableId;
        g_rules->GetInt(6, launcher->GetBaseItem(), 0x43b54707, &tableId);
        GdaStore *store = g_rules->gdaStore;
        C2DASource *table = store->FindTable(tableId);
        if (table != 0)
        {
            unsigned char app = launcher->variation;
            int variation = 1;
            table->GetIntByRowId(app, 0xefce6d44, &variation);
            item->SetVariation((unsigned char)variation);
        }
        Equip(item, 2, weaponSet);
    }
}

// FUNCTION: 0x006A0910
void CCCreature::SetSoundMaterials(bool keepFootstepAndSize)
{
    CAppearance *app = appearance;
    unsigned short appearanceType = app->appearanceType;
    if (!keepFootstepAndSize)
    {
        ECBase::ECString name1("Unknown");
        g_rules->GetString(2, appearanceType, 0xda48e219, &name1);
        field950 = name1.Trim(L" \t").ToLowerAscii().Crc32();
        ECBase::ECString name2("Unknown");
        g_rules->GetString(2, appearanceType, 0xc7cb6561, &name2);
        movementSoundMaterial = name2.Trim(L" \t").ToLowerAscii().Crc32();
    }
    mainHandSoundMaterial = -1;
    offHandSoundMaterial = -1;
    unsigned int row = appearanceType;
    unsigned char flag9a = 0;
    g_rules->GetBool(2, row, 0x5b8d212, &flag9a);
    int slot = 3;
    unsigned short base3 = app->GetSlotBaseItem(slot);
    if (flag9a != 0 || base3 == 0xffff)
    {
        g_rules->GetInt(2, row, 0x7d86f95a, &mainHandSoundMaterial);
    }
    unsigned short base4 = app->GetSlotBaseItem(4);
    if (flag9a != 0 || base4 == 0xffff)
    {
        g_rules->GetInt(2, row, 0x7d86f95a, &offHandSoundMaterial);
        if (flag9a != 0)
            goto LAB_006a0bff;
    }
    {
        int a;
        int b;
        int c;
        int d;
        g_rules->GetInt(6, base3, 0x1de44006, &a);
        b = -1;
        g_rules->GetInt(6, base3, 0x7e0505a1, &b);
        unsigned int row2 = base4;
        g_rules->GetInt(6, row2, 0x1de44006, &c);
        d = -1;
        g_rules->GetInt(6, row2, 0x7e0505a1, &d);
        if (base3 != 0xffff)
        {
            mainHandSoundMaterial = b;
        }
        if (base4 != 0xffff)
        {
            offHandSoundMaterial = d;
        }
    }
LAB_006a0bff:
    int *out = &bodySoundMaterial;
    *out = 0;
    int iVar6 = app->GetSlotMaterialType(0);
    g_rules->GetInt(2, row, 0x8ea8dc24, out);
    unsigned char flag99 = 0;
    g_rules->GetBool(2, row, 0x429ca38f, &flag99);
    if (flag99 == 0 && 0 < iVar6)
    {
        C2DASource *table = g_rules->gdaStore->FindTable(0x59);
        if (table != 0)
        {
            table->GetIntByRowId(iVar6, 0xbb8ad13b, out);
        }
        iVar6 = app->GetSlotSoundMatType(0);
        if (0 < iVar6)
        {
            *out = iVar6;
        }
    }
    iVar6 = *out;
    if (iVar6 < 10 || iVar6 == 0xe || iVar6 == 0xf || (0x13 <= iVar6 && iVar6 <= 0x16) || 0x1a <= iVar6)
    {
        *out = 0x10;
    }
}

// FUNCTION: 0x006A0CE0
void CCCreature::ReserveAreaSlot(Math::Vector4f *a, const Math::Vector4f &b)
{
    if (GetArea() != 0)
    {
        // CGameObject slot 2: the object as an area (CCArea's 0x0079AF30 returns
        // this)
        CCArea *area = GetArea()->AsArea();
        if (area != 0)
        {
            unsigned int v = area->PlacePooledVfx(CGameObject_data.Get(), a, &b);
            pooledVfxHandle = v;
        }
    }
}

// FUNCTION: 0x006A0D40
void CCCreature::ReleaseAreaSlot()
{
    if (pooledVfxHandle != -1)
    {
        if (GetArea() != 0)
        {
            // CGameObject slot 2: the object as an area (CCArea's 0x0079AF30 returns
            // this)
            CCArea *area = GetArea()->AsArea();
            if (area != 0)
            {
                int key = CGameObject_data.Get();
                area->StopVfxByKey(key);
            }
        }
        pooledVfxHandle = -1;
    }
}

// FUNCTION: 0x006A0DA0
bool CCCreature::SetItemObjectForAbility(CDataArrays *data, int ability, int objectId, int index)
{
    if (GetAbilityType(ability, 0) == 4)
    {
        data->SetObject(index, objectId);
        return true;
    }
    data->SetObject(index, -1);
    return false;
}

// FUNCTION: 0x006A0DF0
void CCCreature::DisableControllerCollision()
{
    animBase->rootMotion.runWithoutClip = 1;
    SetControllerInteractionCount(0);
    manualPlacement = 1;
}

// FUNCTION: 0x006A0E10
void CCCreature::EnableControllerCollision()
{
    SetControllerInteractionCount(1);
    EndManualPlacement();
}

// FUNCTION: 0x006A0E30
void CCCreature::AdjustControllerInteractionCount(bool param)
{
    int count = controllerInteractionCount;
    bool wasPositive = count > 0;
    int step = param ? 1 : -1;
    count += step;
    controllerInteractionCount = count;
    bool isPositive = count > 0;
    param = isPositive;
    if (wasPositive != isPositive)
    {
        ApplyControllerInteraction(param);
    }
}

// FUNCTION: 0x006A0E70
bool CCCreature::GetShownInRoom()
{
    return CCObject::GetShownInRoom() && (isInParty.Get() || stealthMode == 0);
}

// FUNCTION: 0x006A0EA0
void CCCreature::SetShownInRoom(bool on)
{
    if (on != shownInRoom)
    {
        CCObject::SetShownInRoom(on);
        if (on)
        {
            timeSinceFullUpdate = -1.0f;
        }
    }
}

// FUNCTION: 0x006A0ED0
void CCCreature::ForEachHandSlotItem(void(__cdecl *callback)(CCItem *))
{
    static const unsigned int s_handSlots[3] = {0, 1, 2};
    for (unsigned int i = 0; i < 3; ++i)
    {
        unsigned int slot = s_handSlots[i];
        Equipment *eq = equipment.Get();
        CCItem *item = eq->slots.ItemIn(slot);
        if (item != 0)
        {
            callback(item);
        }
    }
}

// FUNCTION: 0x006A0F10
void CCCreature::SetEffectsActive(bool run)
{
    if (run)
    {
        ApplyAllEffects(0);
        unsigned int i = 0;
        do
        {
            Equipment *eq = equipment.Get();
            CCItem *item = eq->slots.ItemIn(i);
            if (item != 0)
            {
                item->ApplyAllEffects(0);
            }
            i = i + 1;
        } while (i < 0x14);
        return;
    }
    RemoveAllEffects();
    unsigned int i = 0;
    do
    {
        Equipment *eq = equipment.Get();
        CCItem *item = eq->slots.ItemIn(i);
        if (item != 0)
        {
            item->RemoveAllEffects();
        }
        i = i + 1;
    } while (i < 0x14);
}

// FUNCTION: 0x006A0FA0
void __cdecl ApplyFacialHairColor(CAppearance *appearance, AnimBase *model, const ECString *part, TintBlock *block)
{
    static ECBase::ECString s_facialHairColourParamName(L"g_vFacialHairColour");
    Graphics::IRenderableNode *node = model->modelLods->currentModel->FindRenderableNodeByName(part);
    if (node != 0)
    {
        Math::VectorUA4f *v = node->GetMaterialInstance()->GetVector4Parameter(&s_facialHairColourParamName);
        if (v != 0)
        {
            v->Math::VectorUA4f::VectorUA4f(&block->Colour(3));
            return;
        }
        node->GetMaterialInstance()->SetParameter(s_facialHairColourParamName, block->Colour(3), false);
    }
}

// FUNCTION: 0x00AD1310 `dynamic initializer for 'DAT_00c354d8''
ECBase::ECString DAT_00c354d8[3] = {L"ArmorM1", L"RobeM1", "ClothesM1"};

// FUNCTION: 0x006A1090
Graphics::IRenderableNode *FindEquipmentPartNode(CAppearance *app, AnimBase *obj, unsigned char part)
{
    ECBase::ECString name;
    Graphics::IRenderableNode *node = 0;
    if (obj != 0 && obj->modelLods->currentModel != 0)
    {
        app->EquipmentPartName(&name, part);
        if (name.size() != 0)
        {
            if ((&name)->operator==(L"<chest>"))
            {
                ECBase::ECString *p = DAT_00c354d8;
                unsigned i = 0;
                do
                {
                    node = obj->modelLods->currentModel->FindRenderableNodeByName(p);
                    if (node != 0)
                        break;
                    i += 0x1c;
                    p += 1;
                } while (i < 0x54);
            }
            else
            {
                node = obj->modelLods->currentModel->FindRenderableNodeByName(&name);
            }
        }
    }
    return node;
}

// FUNCTION: 0x006A1180
bool AnimBase::LoadAppearanceModels(AnimBase *animBase, ECBase::ECDynArray<ECBase::ECString> *nameList, int mask,
                                    bool async, CAppearance *appearance)
{
    Graphics::IBaseObject *readyModel = 0;
    Math::Vector4f position;
    Quaternion rotation;
    unsigned int key;

    key = 0xffffffff;
    if (appearance != 0)
    {
        if (appearance->originalAppearanceType == appearance->appearanceType)
        {
            readyModel = KeyedEntryList::TakeByKey(mask, &key);
        }
        else
        {
            KeyedEntryList::Replace(mask, animBase->modelLods->currentModel, animBase->ownerLodLevel);
        }
    }
    rotation.x = 0.0f;
    rotation.y = 0.0f;
    rotation.z = 0.0f;
    rotation.w = 1.0f;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    bool success = animBase->LoadModels(nameList, mask, mask, 2, &position, &rotation, async, readyModel);
    if (readyModel != 0 && key != 0xffffffff)
    {
        animBase->SetOwnerLodLevel(key);
    }
    return success;
}

// FUNCTION: 0x006A1240
bool __cdecl LoadWeaponAndApplyTint(AnimBaseWield *animBase, ECBase::ECString *a2, TintBlock *tint, unsigned char slot,
                                    int a5, int a6)
{
    bool r = false;
    if (animBase != 0 && (animBase->flags & 2) != 0)
    {
        r = animBase->LoadWeapon(a2, slot, a5, a5, a6);
        if (r == true)
        {
            animBase->ApplyWeaponTint(tint, slot);
        }
    }
    return r;
}

// FUNCTION: 0x006A1290
bool AnimBaseWield::ApplyHeraldry(AnimBaseWield *wield, unsigned char slot, unsigned char heraldryId)
{
    bool result = false;
    if (wield != 0 && (wield->flags & 2) != 0)
    {
        ECBase::ECString text;
        C2DASource *table = g_rules->gdaStore->FindTable(99);
        table->GetStringByRowId(heraldryId, 0x34312823, &text);
        result = wield->SetWeaponHeraldryMap(slot, text);
    }
    return result;
}

// FUNCTION: 0x006A1350
bool AttachWeaponPart(AnimBaseWield *animation, CAppearance *appearance, unsigned char slot, unsigned char attachment)
{
    bool attached = false;
    if (animation != 0 && (animation->flags & 2) != 0 && appearance != 0)
    {
        unsigned char gender = appearance->gender;
        unsigned short appearanceType = appearance->appearanceType;
        unsigned int primaryItem = appearance->GetSlotBaseItem(0);
        unsigned int slotItem = appearance->GetSlotBaseItem(slot);
        attached = animation->AttachWeaponToNode(slot, attachment, appearanceType, gender, primaryItem, slotItem);
    }
    return attached;
}

// Sets the animation translation scale via AnimBase slot 0x7C -> animatable slot 0x30
// (applied to translation keys of clips without AnimationIgnoreScale); does not scale model geometry.
// FUNCTION: 0x006A13C0
bool __cdecl CAppearance::ApplyModelScale(const CAppearance *appearance, AnimBase *model)
{
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;

    if (g_rules->GetFloat(2, appearance->GetAppearanceType(), 0xa3977767, &v.x))
    {
        if (g_rules->GetFloat(2, appearance->GetAppearanceType(), 0xba8c4626, &v.y))
        {
            if (g_rules->GetFloat(2, appearance->GetAppearanceType(), 0x91a115e5, &v.z))
            {
                model->ForwardAnimatable30(&v);
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: 0x006A1470
bool __cdecl AnimBase::LoadAppearanceTree(AnimBase *animBase, int row, int arg3, unsigned int columnHash,
                                          unsigned char gender, unsigned char gender2, unsigned char isOverride)
{
    ECBase::ECString oldTree;
    ECBase::ECString newTree;
    bool hasOld = g_rules->GetString(2, row, columnHash, &oldTree);
    bool hasNew = g_rules->GetString(2, arg3, columnHash, &newTree);
    bool changed = false;

    if (hasOld && gender2 == 2 && oldTree.size() != 0)
    {
        unsigned int idx = oldTree.find(L'.', 0);
        if (idx != 0xffffffff)
        {
            ECBase::ECString femTree = oldTree.Left(idx) + L"_fem.anb";
            if (ECResMan::Manager()->HasResource(femTree))
            {
                oldTree = femTree;
            }
        }
    }
    if (hasNew && gender == 2 && newTree.size() != 0)
    {
        unsigned int idx = newTree.find(L'.', 0);
        if (idx != 0xffffffff)
        {
            ECBase::ECString femTree = newTree.Left(idx) + L"_fem.anb";
            if (ECResMan::Manager()->HasResource(femTree))
            {
                newTree = femTree;
            }
        }
    }
    bool diff = oldTree != &newTree;
    int position = 0;
    if (hasOld && (!hasNew || diff))
    {
        position = animBase->FindTreeIndex(oldTree);
        animBase->RemoveTree(&oldTree, 0xf);
        changed = true;
    }
    if (hasNew)
    {
        unsigned int flags = 0x0f;
        if (isOverride != 0)
        {
            flags = 0x1f;
        }
        animBase->AddTree(newTree, flags);
        if (changed)
        {
            animBase->SetBlendTreePriority(&newTree, position);
        }
        changed = true;
    }
    return changed;
}

// FUNCTION: 0x006A1730
void CCCreature::CreateCoarseSelectionActor()
{
    static wchar_t s_actorName[] = L"CoarseSelectionActor";
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        Graphics::IBaseObject *model = anim->modelLods->currentModel;
        if (model != 0)
        {
            Physics::ISimulatable *simulatable = model->AsSimulatable();
            if (simulatable != 0)
            {
                GraphicsStructures::Object *object =
                    static_cast<GraphicsStructures::Object *>(simulatable->GetAnimatable());
                if (object != 0)
                {
                    Physics::PhysicsObject *physicsObject = object->physicsObject;
                    if (physicsObject != 0)
                    {
                        bool found = physicsObject->FindActorByLooseName(ECBase::ECString(s_actorName)) != 0;
                        if (!found)
                        {
                            float radius = appearance->radius;
                            Physics::RigidBodyPrototype *rb =
                                Physics::MakeCapsuleBody(radius, GetHeight(false), Vector3f::Zero(), Quaternion(true));
                            float h2 = GetHeight(false);
                            Math::Vector4f offset(0.0f, 0.0f, h2);
                            _mm_store_ps(&rb->position.x, _mm_add_ps(position.v, offset.v));
                            if (rb != 0)
                            {
                                rb->SetName(s_actorName);
                                rb->SetName(L"CoarseSelectionActor");
                                rb->collisionGroup = 3;
                                rb->bodyType = 1;
                                rb->collisionResponseEnabled = 0;
                                Physics::PhysicsActor *actor;
                                actor = physicsObject->CreateActor(rb, L"", false);
                                delete rb;
                                if (actor != 0)
                                {
                                    unsigned int id = simulatable->vf20();
                                    Physics::SetActorObjectId(actor->GetNxActor(0), id);
                                    actor->SetGroupsMask(0x20000);
                                    Physics::IPhysicsActor *owner = Physics::GetActorOwner(actor->GetNxActor(0));
                                    Physics::ISimulatable *ownerSimulatable = owner->GetOwnerSimulatable();
                                    Physics::GetActorRoomId(actor->GetNxActor(0));
                                    if (ownerSimulatable != 0)
                                    {
                                        ownerSimulatable->GetAnimatable();
                                    }
                                    UpdateCoarseSelectionActor();
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x006A19E0
Physics::PhysicsActor *CCCreature::FindCoarseSelectionActor()
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        Graphics::IBaseObject *model = anim->modelLods->currentModel;
        if (model != 0)
        {
            Physics::ISimulatable *simulatable = model->AsSimulatable();
            if (simulatable != 0)
            {
                GraphicsStructures::Object *object =
                    static_cast<GraphicsStructures::Object *>(simulatable->GetAnimatable());
                if (object != 0)
                {
                    Physics::PhysicsObject *physicsObject = object->physicsObject;
                    if (physicsObject != 0)
                    {
                        return physicsObject->FindActorByName(s_coarseSelectionActorName);
                    }
                }
            }
        }
    }
    return 0;
}

// FUNCTION: 0x006A1A30
float CCCreature::GetHeight(bool a)
{
    CAppearance *app = appearance;
    if (app != 0 && !a)
    {
        return app->height;
    }
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        Graphics::IBaseObject *n = anim->modelLods->currentModel;
        if (n != 0 && n->AsAnimatable() != 0)
        {
            GraphicsStructures::ObjectNode *e;
            {
                e = FindNodeNamed(n->AsAnimatable(), L"head");
            }
            if (e != 0)
            {
                Math::Vector4f vec;
                vec.x = 0.0f;
                vec.y = 0.0f;
                vec.z = 0.0f;
                vec.w = 1.0f;
                e->EnsureTransformsUpdated();
                e->GetWorldTranslation(&vec.x);
                double z = vec.z;
                return (float)(z - n->GetPlace().z);
            }
        }
    }
    return g_defaultCreatureHeight;
}

// FUNCTION: 0x006A1B80
void CCCreature::SetGlow(int param_1)
{
    static float s_glowColorHostile[3] = {130.0f / 255.0f, 40.0f / 255.0f, 40.0f / 255.0f};
    static float s_glowColorFriendly[3] = {120.0f / 255.0f, 100.0f / 255.0f, 50.0f / 255.0f};
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        switch (param_1)
        {
        case 0:
            anim->SetTintColor(&Vector3::Zero(), false);
            return;
        case 1:
            if (isHostile.Get())
                anim->SetTintColor((const Vector3 *)s_glowColorHostile, false);
            else
                anim->SetTintColor((const Vector3 *)s_glowColorFriendly, false);
            return;
        }
    }
}

// FUNCTION: 0x006A1BF0
Vector3 *CCCreature::EyesLocal(Vector3 *out)
{
    Math::Matrix4x4f m;
    Math::Matrix4x4f e;
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        Graphics::IBaseObject *model = anim->modelLods->currentModel;
        if (model != 0 && model->AsAnimatable() != 0)
        {
            GraphicsStructures::ObjectNode *left;
            GraphicsStructures::ObjectNode *right;
            left = FindNodeNamed(model->AsAnimatable(), L"eye_Left");
            right = FindNodeNamed(model->AsAnimatable(), L"eye_Right");
            if (left == 0 || right == 0)
            {
                left = FindNodeNamed(model->AsAnimatable(), L"LeftEye");
                right = FindNodeNamed(model->AsAnimatable(), L"RightEye");
            }
            if (left != 0 && right != 0)
            {
                Math::Vector4f v1;
                Math::Vector4f v2;
                left->GetBindMatrices(&m, &e);
                Math::Matrix4x4f::MultiplyVector4(&v1, m, *Math::Vector4f::UnitW());
                right->GetBindMatrices(&m, &e);
                Math::Matrix4x4f::MultiplyVector4(&v2, m, *Math::Vector4f::UnitW());
                out->x = (v1.x + v2.x) * 0.5f;
                out->y = (v1.y + v2.y) * 0.5f;
                out->z = (v1.z + v2.z) * 0.5f;
                return out;
            }
            GraphicsStructures::ObjectNode *head;
            head = FindNodeNamed(model->AsAnimatable(), L"Head");
            if (head != 0)
            {
                Math::Vector4f v;
                head->GetBindMatrices(&m, &e);
                Math::Matrix4x4f::MultiplyVector4(&v, m, *Math::Vector4f::UnitW());
                out->x = v.x;
                out->y = v.y;
                out->z = v.z;
                return out;
            }
        }
    }
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = g_defaultCreatureHeight;
    return out;
}

// FUNCTION: 0x006A1EF0
bool CCCreature::HeadTransform(float *out)
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        Graphics::IBaseObject *model = anim->modelLods->currentModel;
        if (model != 0)
        {
            if (model->AsAnimatable() != 0)
            {
                GraphicsStructures::ObjectNode *child;
                {
                    child = FindNodeNamed(model->AsAnimatable(), L"head");
                }
                if (child != 0)
                {
                    child->EnsureTransformsUpdated();
                    child->GetWorldTranslation(out);
                    return true;
                }
            }
        }
    }
    return false;
}

// FUNCTION: 0x006A1FD0
bool CCCreature::HandleMessage(const AcquireAllItemsMessage &msg)
{
    InventoryFlagsGuard guard(0x424);
    ItemMove move = MoveAllItemsIn(msg.sourceId);
    if (!move.success)
    {
        Messages::Send(
            &GUI::InvokeCallbackMessage(L"inventory", L"Inventory.FlashFullOverlay", *move.message.GetText()),
            g_clientExoApp->guiSystem);
    }
    return move.success;
}

// FUNCTION: 0x006A2150
void CCCreature::ResetRootMotion()
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        anim->rootMotion.Reset();
    }
}

// FUNCTION: 0x006A2170
void CCCreature::SetTag(ECBase::ECString *tagValue)
{
    CCObject::SetTag(tagValue);
    tag.Set(tagText);
}

void CCObject::OnCommandStarted(int)
{
}

// FUNCTION: 0x006A21A0
float CCCreature::PersonalSpace()
{
    if (appearance != 0)
        return appearance->radius;
    return 0.0f;
}

// FUNCTION: 0x006A21C0
int CCCreature::QueueDriveCommand(float x, float y, float z, bool playerIssued)
{
    CDataArrays *data = new CDataArrays();
    data->SetVector(0, &position);
    data->SetFloat(0, x);
    data->SetFloat(1, y);
    data->SetFloat(2, z);
    data->SetFlag(0, false);
    data->SetFlag(1, playerIssued);
    Command *cmd = g_clientExoApp->aiMaster->commandHandler->NewCommand();
    cmd->SetType(0x21);
    cmd->data = data;
    cmd->isStatic = 0;
    cmd->playerIssued = 1;
    AddCommand(cmd, 0, -1);
    return 1;
}

// FUNCTION: 0x006A22D0
int CCCreature::QueueTurnCommand(float angle)
{
    unsigned char result = 0;
    if (GetCurrentCommandType() == ScriptConst::COMMAND_TYPE_INVALID)
    {
        float rad = (float)(-angle * 0.017453279346227646);
        float s, c;
        DAO_SinCos(rad, &s, &c);
        Math::Vector4f v(s, c, 0.0f);
        CDataArrays *arr = new CDataArrays();
        arr->SetVector(0, &v);
        Command *cmd = g_clientExoApp->aiMaster->commandHandler->NewCommand();
        cmd->SetType(0x29);
        cmd->data = arr;
        cmd->isStatic = 0;
        AddCommand(cmd, 0, -1);
        result = true;
    }
    return result;
}

// FUNCTION: 0x006A2400
void CCCreature::SetStealthEnabled(int enabled)
{
    if (enabled == stealthMode)
    {
        if (g_clientExoApp->GetGameMode() != 9)
            return;
    }
    float volume = 0.0f;
    stealthMode = enabled;
    if (enabled != 0)
    {
        timeSinceFullUpdate = -1.0f;
        volume = SoundManager::Get()->settings.stealthVolumeDb;
        if (g_clientExoApp->GetGameMode() != 9)
        {
            if (isInParty.Get() != 0)
            {
                if (EclipseGame::Get() != 0)
                {
                    ECBase::ECString s(L"1");
                    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x47535448, s, 0);
                }
            }
        }
    }
    offHandSwingSound->SetVolume(volume);
    mainHandSwingSound->SetVolume(volume);
    alternatingSoundB->SetVolume(volume);
    alternatingSoundA->SetVolume(volume);
    handItemStealthDirty = 1;
}

// FUNCTION: 0x006A2570
MovementPath *CCCreature::Movement()
{
    return movementController.path;
}

// FUNCTION: 0x006A2580
bool CCCreature::IsInCombat()
{
    return combatData->combatState == 1;
}

// FUNCTION: 0x006A25A0
bool CCCreature::ForScript_IsHumanoid()
{
    bool humanoid = false;
    if (appearance != 0)
    {
        unsigned short row = appearance->appearanceType;
        humanoid = CAppearance::IsCombatHumanoid(static_cast<unsigned int>(row));
    }
    return humanoid;
}

// FUNCTION: 0x006A25C0
void CCCreature::EventHandler(int event, int a, void *data, int b, int c)
{
    if (event == 0x1b)
    {
        CNetLayer *net = g_clientExoApp->netLayer;
        net->RemovePlayer(playerId, 0xf6fb, 1, 1);
        return;
    }
    if (event == 0xb)
    {
        if (charType == 1)
        {
            return;
        }
    }
    else if (event == 0x18)
    {
        CDataArrays *arr = (CDataArrays *)data;
        float x = arr->GetFloat(0);
        float y = arr->GetFloat(1);
        float z = arr->GetFloat(2);
        unsigned int id = arr->GetObject(0);
        CCObject *creature = g_clientExoApp->GetCreatureById(id);
        CCArea *area = Area();
        if (creature != 0 && area != 0)
        {
            Math::Vector4f pos;
            pos.x = x;
            pos.y = y;
            pos.z = z;
            creature->SetLocation(area, &pos, 0);
        }
        if (data == 0)
        {
            return;
        }
        delete arr;
        return;
    }
    CCObject::EventHandler(event, a, data, b, c);
}

// FUNCTION: 0x006A26D0
void CCCreature::ChooseAmbientIdle()
{
    ScriptVariableTable *sb = &scriptVariables;
    if (sb != 0)
    {
        int r;
        {
            ScriptVariableKey flagsKey;
            flagsKey.mode = 1;
            r = sb->ForScript_GetLocalInt(&flagsKey);
        }
        if ((r & 1) > 0 && (r & 2) > 0)
        {
            ScriptVariableKey rowKey;
            rowKey.mode = 3;
            int n = sb->ForScript_GetLocalInt(&rowKey);
            float animation = 0.0f;
            if (n > 0 && g_rules->GetFloat(0xaa, n, 0x52be3c5e, &animation) == true)
            {
                int v = (int)animation;
                if (v >= 0)
                {
                    CCObject *obj = this;
                    int i = 0;
                    unsigned char looping = obj->IsAnimationLooping(v);
                    while (looping == 0 && i < 5)
                    {
                        v = GdaTables::GetAnimTransitionTo(v);
                        i = i + 1;
                        looping = obj->IsAnimationLooping(v);
                    }
                    if (v != 0)
                    {
                        obj->SetNextAnimation(v);
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x006A27B0
int CCCreature::LoadTemplate(const ResRef *resref, bool flag, ECBase::ECString *tag)
{
    CExoGFF *gff = new CExoGFF(resref, 0x7eb);
    if (gff->loaded == 0)
    {
        delete gff;
        {
            ECBase::ECString s(resref->ToCString());
        }
        return 0;
    }
    unsigned int root;
    gff->GetRootStruct(&root);
    this->ReadFields(gff, &root, flag ? 9u : 1u);
    const char *text = resref->ToCString();
    {
        ECBase::ECString converted(text);
        wsA = converted;
    }
    if (tag != 0 && tag->size() != 0)
    {
        this->SetTag(tag);
    }
    delete gff;
    return 1;
}

// FUNCTION: 0x006A2900
int CCCreature::LoadTemplateAndFinish(const ResRef *resref, bool async, ECBase::ECString *tag)
{
    bool saved = modelBuildAllowed;
    modelBuildAllowed = false;
    int ok = LoadTemplate(resref, false, tag);
    modelBuildAllowed = saved;
    if (ok)
    {
        OnCreated(async);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x006A2960
bool CCCreature::IsInConversation()
{
    bool result = false;
    GameModeController *gmc = g_clientExoApp->gameModeController;
    GameMode *mode = gmc->currentModeObject;
    if (mode != 0 && mode->modeNumber == 4)
    {
        unsigned int id = CGameObject_data.Get();
        GameModeDialog *dlg = static_cast<GameModeDialog *>(gmc->modes[4]);
        result = dlg->IsParticipant(id);
    }
    return result;
}

// FUNCTION: 0x006A29A0
void CCCreature::CreateBackpack()
{
    Inventory *inv = 0;
    inv = new Inventory(InventoryOwnerId(this), 9, 12);
    inventory.Set(inv);
}

// FUNCTION: 0x006A2A20
void CCCreature::DropWalk()
{
    Movement()->Clear();
    movementController.SetState(0);
}

// FUNCTION: 0x006A2A40
void CCCreature::SetupMovementPath()
{
    MovementPath *path = Movement();
    if (path != 0)
    {
        double r = appearance->radius * 0.6000000238418579;
        if (r < 0.10000000149011612)
            r = 0.10000000149011612;
        float fVar1 = (float)r;
        path->SetRadius(fVar1, areaId);
        float h = GetHeight(false);
        path->parameters->height = h;
        path->parameters->modelLodLevel = GetModelLodLevel();
        path->parameters->moverId = CGameObject_data.Get();
    }
}

// FUNCTION: 0x006A2AD0
int CCCreature::HasRangedWeapon()
{
    int result = 0;
    if (ForScript_IsHumanoid())
    {
        Equipment *eq = equipment.Get();
        CCItem *item = eq->slots.ItemIn(result);
        if (item != 0)
        {
            int rank = result;
            if (g_rules != 0)
            {
                g_rules->GetInt(6, item->baseItemRow, 0x12a02374, &rank);
                if (rank == 6)
                    result = result + 1;
                else if (rank == 5)
                    result = 1;
            }
        }
    }
    return result;
}

// FUNCTION: 0x006A2B40
void CCCreature::GetHandItems(unsigned int *mainHand, unsigned int *offHand)
{
    Equipment *e = equipment.Get();
    *mainHand = e->slots.GetItemIdAt(0);
    e = equipment.Get();
    *offHand = e->slots.GetItemIdAt(1);
}

// FUNCTION: 0x006A2B80
int CCCreature::IsHostileTo(int otherId)
{
    GroupHostility *hostility = g_clientExoApp->groupHostility;
    int result = 0;
    if (hostility != 0)
    {
        unsigned int id = CGameObject_data.Get();
        result = hostility->ForScript_IsObjectHostile(id, (unsigned int)otherId);
    }
    return result;
}

// FUNCTION: 0x006A2BB0
int CCCreature::CanPerceive(unsigned int id, CCArea *area, CRoom *r, const float *pos)
{
    if (area != 0 && r != 0)
    {
        CCCreature *other = g_clientExoApp->GetCreatureById(id);
        if (other != 0 && other->areaId == this->areaId)
        {
            CRoom *otherRoom = other->room;
            if (r->SeesRoom(otherRoom))
            {
                if (this->IsDead() != 1)
                {
                    if (other->IsActive())
                    {
                        if (other->IsDead() != 1)
                        {
                            Math::Vector4f p;
                            Math::Vector4f q;
                            p.x = pos[0];
                            p.y = pos[1];
                            p.z = pos[2];
                            q.x = other->position.x;
                            q.y = other->position.y;
                            q.z = other->position.z;
                            float d = Math::Vector4f::Distance2D(&q, &p);
                            if ((double)d < 60.0)
                            {
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

// FUNCTION: 0x006A2CC0
CCParty *CCCreature::GetParty()
{
    CCPlayer *p = g_clientExoApp->player;
    if (p != 0)
    {
        return p->party;
    }
    return 0;
}

// FUNCTION: 0x006A2CE0
bool CCCreature::IsActivePartyMember()
{
    if (GetParty() != 0)
    {
        unsigned int id = CGameObject_data.Get();
        int r = GetParty()->IsInParty(id);
        if (r == 1)
            return true;
        return false;
    }
    return false;
}

// FUNCTION: 0x006A2D10
void CCCreature::TickApproachTimer()
{
    if (approachTimerActive)
        approachTimer -= objectTimer->deltaMilliseconds;
}

// FUNCTION: 0x006A2D30
void CCCreature::CheckRoamDistance()
{
    if (roamDistance != 0.0f)
    {
        if (roamCheckTimer > 2000)
        {
            float d = Math::Vector4f::Distance(roamCenter, position);
            float a = fabsf(d);
            if (a > roamDistance)
            {
                if (!roamReturnPending)
                {
                    CScriptEvent *ev = new CScriptEvent();
                    ev->type = ScriptConst::EVENT_TYPE_ROAM_DIST_EXCEEDED;
                    g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, CGameObject_data.Get(), CGameObject_data.Get(),
                                                                10, ev);
                    roamReturnPending = true;
                }
            }
            else
            {
                roamReturnPending = false;
            }
            roamCheckTimer = 0;
        }
        roamCheckTimer = roamCheckTimer + objectTimer->deltaMilliseconds;
    }
}

// FUNCTION: 0x006A2E60
CCItem *CCCreature::FindItemByTag(ECBase::ECString *tag)
{
    CCItem *result = inventory.Get()->FindByTag(*tag);
    if (result == 0)
    {
        result = equipment.Get()->FindByTag(*tag);
    }
    return result;
}

// FUNCTION: 0x006A2EA0
int CCCreature::CountItemsByTag(ECBase::ECString *tag)
{
    int a = inventory.Get()->CountByTag(*tag);
    int b = equipment.Get()->CountByTag(*tag);
    return a + b;
}

// FUNCTION: 0x006A2EE0
void CCCreature::OnItemAdded(CCItem *item)
{
    if (GetParty() != 0)
    {
        unsigned int id = CGameObject_data.Get();
        if (GetParty()->IsInParty(id))
        {
            ItemPossessor::OnItemAdded(item);
            return;
        }
    }
    InventoryFlagsGuard guard(2);
    ItemPossessor::OnItemAdded(item);
}

// FUNCTION: 0x006A2FA0
void CCCreature::OnItemRemoved(CCItem *item)
{
    if (GetParty() != 0)
    {
        unsigned int id = CGameObject_data.Get();
        if (!GetParty()->IsInParty(id))
        {
            InventoryFlagsGuard scope(2);
            ItemPossessor::OnItemRemoved(item);
            return;
        }
    }
    ItemPossessor::OnItemRemoved(item);
}

// FUNCTION: 0x006A3060
void CCCreature::UpdateMeleeRingCentre(int ringIndex)
{
    Math::Vector4f tmp;
    MeleeRing *ring = meleeRings.At(ringIndex);
    Math::Vector4f p;
    p.x = position.x;
    float py = position.y;
    float pz = position.z;
    int node = ring->crustId;
    p.y = py;
    p.z = pz;
    __m128 base;
    Graphics::IAnimatableNode *crust = 0;
    if (node != 0)
    {
        AnimBase *anim = GetAnimation();
        if (anim != 0)
        {
            Graphics::IBaseObject *obj = anim->modelLods->currentModel;
            if (obj != 0)
                crust = obj->FindCrustHookNode(node);
        }
    }
    if (crust != 0)
    {
        Math::Vector4f v(0.0f, 0.0f, 0.0f, 1.0f);
        crust->GetWorldTranslation(&v.x);
        base = tmp.FromHomogeneous(&v)->v;
    }
    else
    {
        base = p.v;
    }
    float off = ring->offset;
    Math::Vector4f d;
    d.x = orientation.x * off;
    d.y = orientation.y * off;
    d.z = orientation.z * off;
    ring->centre.v = _mm_add_ps(base, d.v);
}

namespace
{
struct RootMotionModelPose
{
    Quaternion rotation;
    Math::Vector4f position;
};

struct ApplyRootMotionState
{
    Quaternion rotation;
    volatile float absRate;
    Math::VectorUA4f adjusted, source;
};

struct RootMotionGoalPose
{
    Math::Vector4f pos;
    Quaternion rot;
};
} // namespace

// FUNCTION: 0x006A3150
void CCCreature::ApplyRootMotion(float dt)
{
    AnimBase *anim = GetAnimation();
    if (anim == 0 || CCObject::GetCurrentModel() == 0)
    {
        return;
    }
    RootMotionModelPose model;
    Math::Vector4f &modelPosition = model.position;
    Quaternion &modelRotation = model.rotation;
    __declspec(align(16)) Quaternion angles;
    Graphics::IBaseObject *currentModel = CCObject::GetCurrentModel();
    modelPosition.Math::Vector4f::Vector4f(currentModel->GetPlace());
    currentModel = CCObject::GetCurrentModel();
    modelRotation.Quaternion::Quaternion(currentModel->GetOrientation());
    RootMotion *rootMotion = &anim->rootMotion;
    ApplyRootMotionState motion;
    Math::Vector4f &adjustedPosition = reinterpret_cast<Math::Vector4f &>(motion.adjusted);
    adjustedPosition.x = 0.0f;
    adjustedPosition.y = 0.0f;
    adjustedPosition.z = 0.0f;
    adjustedPosition.w = 1.0f;
    Quaternion &adjustedRotation = motion.rotation;
    adjustedRotation.w = 1.0f;
    adjustedRotation.x = 0.0f;
    adjustedRotation.y = 0.0f;
    adjustedRotation.z = 0.0f;
    Math::Vector4f &sourcePosition = reinterpret_cast<Math::Vector4f &>(motion.source);
    sourcePosition.x = position.x;
    sourcePosition.y = position.y;
    sourcePosition.z = position.z;
    Math::Vector4f destination;
    destination.x = sourcePosition.x;
    destination.y = sourcePosition.y;
    destination.z = sourcePosition.z;
    Math::Vector4f direction;
    direction.x = orientation.x;
    direction.y = orientation.y;
    direction.z = orientation.z;
    Math::Vector4f motionPosition;
    motionPosition.x = sourcePosition.x;
    motionPosition.y = sourcePosition.y;
    motionPosition.z = sourcePosition.z;
    Math::Vector4f motionOrientation;
    motionOrientation.x = orientation.x;
    motionOrientation.y = orientation.y;
    motionOrientation.z = orientation.z;
    bool moved = rootMotion->Update(&motionPosition, &motionOrientation, (int)(dt * 1000.0));
    if (moved)
        sourcePosition.v = rootMotion->position.v;
    SyncAlign *alignment = &syncAlign;
    SyncRecord *record = alignment->record;
    bool updateModel;
    if (record == 0 || !((motion.absRate = (float)fabs((double)record->rate)) > 1e-06f))
    {
        updateModel = false;
        if (!moved)
            return;
    }
    else
        updateModel = true;
    record = alignment->record;
    unsigned char reachedGoal = 0;
    Math::Vector4f stepPosition;
    if (record == 0 || !(record->rate > 1e-06f))
    {
        if (alignment->IsRateNegative())
        {
            RootMotionGoalPose goal;
            Quaternion &goalRot = goal.rot;
            Math::Vector4f &goalPos = goal.pos;
            goalRot.x = 0.0f;
            goalRot.y = 0.0f;
            goalRot.z = 0.0f;
            goalRot.w = 1.0f;
            goalPos.w = 1.0f;
            goalPos.x = 0.0f;
            goalPos.y = 0.0f;
            goalPos.z = 0.0f;
            stepPosition.x = motionPosition.x;
            stepPosition.y = motionPosition.y;
            stepPosition.z = motionPosition.z;
            stepPosition.w = 1.0f;
            alignment->StepToGoal(dt, &modelPosition, &modelRotation, &stepPosition,
                                  &angles.Quaternion::Quaternion(
                                      Quaternion::FromYawPitchRoll(Vector3::ToAngle(motionOrientation), 0.0f, 0.0f)),
                                  -1.0f, &goalPos, &goalRot);
            float *fp = Vector3::FromAngle(&angles.x, Quaternion::Yaw(&goalRot));
            direction.v = _mm_load_ps(fp);
            destination.NormalizedW(&goalPos.x);
        }
        else
        {
            destination.v = motionPosition.v;
            direction.v = motionOrientation.v;
        }
    }
    else
    {
        alignment->AdjustRootMotion(dt, &modelPosition, &modelRotation, &adjustedPosition, &adjustedRotation);
        float *fp = Vector3::FromAngle(&stepPosition.x, Quaternion::Yaw(&adjustedRotation));
        direction.v = _mm_load_ps(fp);
        destination.NormalizedW(&adjustedPosition.x);
    }
    RefreshGroundCache();
    destination.z = groundHeight;
    if (manualPlacement == 0)
        MoveTo(dt, &destination, &sourcePosition);
    else
        SetPosition(&destination, false);
    direction.z = 0.0f;
    Vector3 *nv = Vector3::Normalized((Vector3 *)&angles, (const Vector3 *)&direction);
    direction.v = *(__m128 *)nv;
    SetOrientation(&direction);
    record = alignment->record;
    if (record != 0 && record->rate < -1e-06f)
    {
        RefreshGroundCache();
        motionPosition.z = groundHeight;
        stepPosition.x = motionPosition.x;
        stepPosition.y = motionPosition.y;
        stepPosition.z = motionPosition.z;
        stepPosition.w = 1.0f;
        reachedGoal = alignment->StepToGoal(dt, &modelPosition, &modelRotation, &stepPosition,
                                            &angles.Quaternion::Quaternion(Quaternion::FromYawPitchRoll(
                                                Vector3::ToAngle(motionOrientation), 0.0f, 0.0f)),
                                            -1.0f, &adjustedPosition, &adjustedRotation);
    }
    if (updateModel)
    {
        currentModel = CCObject::GetCurrentModel();
        currentModel->SetPlace(&adjustedPosition);
        currentModel = CCObject::GetCurrentModel();
        currentModel->SetOrientation(&adjustedRotation);
        if (reachedGoal)
        {
            alignment->SetRate(0.0f);
            return;
        }
    }
}

// FUNCTION: 0x006A3610
void CCCreature::ReleaseMeleeRingClaim(int targetId)
{
    CCCreature *target = g_clientExoApp->GetCreatureById(targetId);
    if (target != 0)
    {
        unsigned int id = CGameObject_data.Get();
        target->meleeRings.ReleaseClaim(id);
    }
}

// FUNCTION: 0x006A3650
unsigned char CCCreature::GetGender()
{
    return appearance->gender;
}

// FUNCTION: 0x006A3660
int CCCreature::IsDead()
{
    if (stats.Get() != 0)
    {
        int health = GetHealth();
        return health <= 0;
    }
    return true;
}

// FUNCTION: 0x006A3690
void CCCreature::ResetStealthCheckCountdown(int otherId, bool force)
{
    if (force || stealthCheckCountdown <= 0)
    {
        CCParty *party = GetParty();
        int b = isInParty.Get();
        int in = party->IsInParty(otherId);
        if (b != 0)
        {
            if (in == 0)
            {
            }
            else
            {
                return;
            }
        }
        else
        {
            if (in == 0)
            {
                return;
            }
        }
        float v = CRules::GetGlobalFloat(0xb, 0x3fc13de1, 0.0f);
        stealthCheckCountdown = (int)v;
    }
}

// FUNCTION: 0x006A3700
void CCCreature::SetMovementSpeedMultiplier(float value)
{
    movementController.speedMultiplier = value;
}

// FUNCTION: 0x006A3710
void CCCreature::DestroyTactics()
{
    if (tactics.Get() != 0)
    {
        PartyTactics *t = tactics.Get();
        if (t != 0)
        {
            delete t;
        }
        tactics.Set(0);
    }
}

// FUNCTION: 0x006A3750
int CCCreature::IsImmortal()
{
    bool isType = GetCurrentCommandType() == ScriptConst::COMMAND_TYPE_DEATHBLOW;
    if (immortal != 0 || isType)
        return 1;
    return 0;
}

// FUNCTION: 0x006A3780
int CCCreature::FindDeathblowSyncPlacement(CCCreature *target)
{
    static float s_deathblowSyncMaxDistance = 1.5f;
    int chosen = 0;
    int row = 0;
    if (target->appearance != 0)
        row = target->appearance->appearanceType;
    float best = 65505.0f;
    for (unsigned n = 0; n < 5; ++n)
    {
        int i = n + 1;
        float angTgt, dist, pct;
        if (!GdaTables::GetSyncPlacement(i + 0x75, row, &pct, &pct, &angTgt, &dist))
            return chosen;
        __declspec(align(16)) Vector3 rot;
        Quaternion q = Quaternion::FromYawPitchRoll(-angTgt, 0.0f, 0.0f);
        Quaternion::RotateVector(&rot, &q, (Vector3 *)&target->orientation);
        Math::Vector4f scaled;
        scaled.x = dist * rot.x;
        scaled.y = rot.y * dist;
        scaled.z = dist * rot.z;

        Math::Vector4f off;
        off.v = _mm_sub_ps(_mm_add_ps(target->position.v, scaled.v), position.v);
        float d = off.x * off.x + off.y * off.y + off.z * off.z;
        if (d < (float)(s_deathblowSyncMaxDistance * s_deathblowSyncMaxDistance) && best > d)
        {
            best = d;
            chosen = i;
            double a = PersonalSpace();
            double b = PersonalSpace();
            float prod = (float)(b * a);
            if (d < prod)
                break;
        }
    }
    return chosen;
}

// FUNCTION: 0x006A3920
void CCCreature::QueueInteractCommand(int otherId, bool initiator, bool skipReposition)
{
    AIMaster *ai = g_clientExoApp->aiMaster;
    CSCommandHandler *pool = ai->commandHandler;
    if (pool != 0)
    {
        CDataArrays *arr = new CDataArrays();
        arr->SetObject(0, otherId);
        arr->SetInteger(0, interaction.action);
        arr->SetInteger(1, interaction.variant);
        arr->SetInteger(2, interaction.loopCount);
        arr->SetFlag(2, initiator);
        arr->SetFlag(4, interaction.repeat);
        arr->SetFlag(1, skipReposition);
        Command *cmd = pool->NewCommand();
        cmd->SetType(0x25);
        cmd->data = arr;
        AddCommand(cmd, 1, -1);
    }
}

// FUNCTION: 0x006A3A30
bool CCCreature::CanBleed()
{
    C2DASource *table = g_rules->gdaStore->FindTable(2);
    unsigned short type = appearance->appearanceType;
    int value = 1;
    table->GetIntByRowId(type, 0x423ad260, &value);
    return value != 0;
}

// FUNCTION: 0x006A3A80
int CCCreature::GetDecayBehaviour()
{
    C2DASource *table = g_rules->gdaStore->FindTable(2);
    unsigned short row = appearance->appearanceType;
    int result;
    result = 0;
    table->GetIntByRowId(row, 0x98BFB469, &result);
    return result;
}

// FUNCTION: 0x006A3AD0
bool CCCreature::CanCorpseDecay()
{
    if (!decayDelaySet)
    {
        if ((!noPermanentDeath || creaturePoolRef) && !combatantType &&
            (!g_clientExoApp->GetParty() || !g_clientExoApp->GetParty()->IsInPartyPool(CGameObject_data.Get())))
        {
            ScriptVariableTable *sb = &scriptVariables;
            if (!sb || GetLocalIntByMode(sb, 4) <= 0)
            {
                int behaviour = GetDecayBehaviour();
                return behaviour == 0 || behaviour == 3;
            }
        }
        return false;
    }
    return true;
}

// FUNCTION: 0x006A3B90
void CCCreature::FillCastRecordFromEffect(CDataArrays *effect)
{
    CGameEffect *gameEffect = static_cast<CGameEffect *>(effect);
    if (gameEffect->abilityId != 0)
    {
        CastRecord *record = GetCastRecord();
        if (record != 0)
        {
            record->ability = gameEffect->abilityId;
            record->targetId = gameEffect->GetObject(1);
        }
    }
}

// FUNCTION: 0x006A3BC0
void CCCreature::PlaceObstacle()
{
    if (!IsDead() && active != 0)
    {
        unsigned char flagB;
        if (movementController.state == 2)
            flagB = 1;
        else
        {
            flagB = 0;
            if (movementController.state == 1)
                flagB = 1;
        }
        Movement()->SetObstacle(&position, areaId, ghost != 0, flagB);
    }
}

// FUNCTION: 0x006A3C30
int CCCreature::GetWeaponStyle()
{
    CCCombatData *pCVar1 = combatData;
    if (pCVar1 != 0)
    {
        return pCVar1->weaponStyle;
    }
    return 0;
}

// FUNCTION: 0x006A3C50
void CCCreature::StartRootMotionLunge(__m128 *pos)
{
    if ((GetEffectsFlags() & 1) == 0)
    {
        AnimBase *anim = GetAnimation();
        if (anim != 0)
        {
            anim->rootMotion.hasTargetPosition = 0;
            anim->rootMotion.hasTargetYaw = 0;
            anim->rootMotion.runWithoutClip = 1;
            anim->rootMotion.targetPosition.v = *pos;
            anim->rootMotion.hasTargetPosition = 1;
            anim->rootMotion.endTimeMs = 0x1f4;
        }
    }
}

// FUNCTION: 0x006A3CB0
unsigned char CCCreature::IsRootMotionLunging()
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        return anim->rootMotion.runWithoutClip;
    }
    return 0;
}

// FUNCTION: 0x006A3CD0
void CCCreature::ClearRootMotionFlags()
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        anim->rootMotion.hasTargetPosition = 0;
        anim->rootMotion.hasTargetYaw = 0;
        anim->rootMotion.runWithoutClip = 0;
        anim->rootMotion.endTimeMs = 0;
    }
}

// FUNCTION: 0x006A3D00
bool CCCreature::InMeleeReach(CCCreature *other, Math::Vector4f *param_2)
{
    float fVar3 = (float)(CCObject::PersonalSpaces(other, this) + (double)1.2f);
    __m128 d = _mm_sub_ps(other->position.v, position.v);
    float d2 = (d.m128_f32[1] * d.m128_f32[1] + d.m128_f32[0] * d.m128_f32[0]) + d.m128_f32[2] * d.m128_f32[2];
    float dist = sqrtf(d2);
    return dist <= fVar3 && SubActions::WithinBand(&other->position, param_2, 1.2f, 0.0f);
}

// FUNCTION: 0x006A3DC0
bool CCCreature::InStrikingReach(CCObject *target)
{
    bool result = true;
    if (target->objectType == 6)
    {
        float reach = (float)(CCObject::PersonalSpaces(this, target) + 1.2000000476837158);
        Math::Vector4f out;
        target->GetStrikePoint(&out, &position);
        out.v = _mm_sub_ps(position.v, out.v);
        float zero = 0.0f;
        float d = out.y * out.y + out.x * out.x + zero * zero;
        d = sqrtf(d);
        if (d > (float)(reach + 1.0))
        {
            result = false;
        }
    }
    return result;
}

// FUNCTION: 0x006A3E80
bool CCCreature::IsWithinCameraRange()
{
    if (!CCObject::IsWithinCameraRange())
    {
        return false;
    }
    if (GetParty() == 0)
    {
        return false;
    }
    if (seenByParty != 0)
    {
        return true;
    }
    return false;
}

// FUNCTION: 0x006A3EB0
void CCCreature::LoadEquipmentLayout()
{
    CCCreature *self = this;
    C2DASource *table = g_rules->gdaStore->FindTable(0xa1);
    if (table)
    {
        int count = table->vf14();
        for (int row = 0; row < count; ++row)
        {
            ECBase::ECString str;
            table->GetStringByRowIndex(row, 0x88578372, &str);
            if (tagText == str || row == 0)
            {
                int layout;
                table->GetIntByRowIndex(row, 0x35a753c0, &layout);
                int flag;
                table->GetIntByRowIndex(row, 0xaf79ba5c, &flag);
                equipmentLayout.Set(layout);
                canSwitchWeaponSets.Set(flag != 0);
                table->GetIntByRowIndex(row, 0xbf749e61, (int *)&equippableSlotMask);
            }
        }
    }
}

// FUNCTION: 0x006A4000
void CCCreature::SignalAttackPending(unsigned int targetId)
{
    unsigned int id = CGameObject_data.Get();
    CScriptEvent *ev = new CScriptEvent();
    ev->creator = id;
    ev->type = ScriptConst::EVENT_TYPE_COMMAND_PENDING;
    ev->SetInteger(0, ScriptConst::COMMAND_TYPE_ATTACK);
    ev->SetInteger(1, 1);
    ev->SetObject(0, id);
    ev->SetObject(1, targetId);
    RunEventScript(ev);
}

// FUNCTION: 0x006A40D0
bool CCCreature::GetSwingResults(int *result, int *wieldMask)
{
    unsigned mainType = 0;
    unsigned offType = 0;
    AttackRecord *mainRec = GetMainHandAttackRecord();
    if (mainRec != 0)
    {
        mainType = mainRec->result;
    }
    AttackRecord *offRec = GetOffHandAttackRecord();
    if (offRec != 0)
    {
        offType = offRec->result;
    }
    if (mainType != 0 || offType != 0)
    {
        _ReadWriteBarrier();
        if (mainType != 4 && offType != 4)
        {
            if (mainType == 2)
            {
                mainType = 1;
            }
            if (offType == 2)
            {
                offType = 1;
            }
            *wieldMask = 3;
            if (GetWeaponStyle() == 2)
            {
                unsigned mask = (offType == 9);
                mask |= (offType == 3);
                mask |= (offType == 1);
                mask += mask;
                mask |= (mainType == 9);
                mask |= (mainType == 3);
                mask |= (mainType == 1);
                *wieldMask = mask;
            }
            int merged = MergeAttackResults(mainType, offType);
            *result = merged;
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x006A41A0
int CCCreature::PlayAttackAnimationRow(int row)
{
    if (!HasAnimation(row))
    {
        row = 0x6b;
    }
    float speed = 1.0f;
    int blend;
    int lengthMs = AnimationLength(row);
    blend = BlendLength(lengthMs, -2.0f);
    CCCombatData *cd = combatData;
    if (cd != 0)
    {
        int dur = cd->attackDuration;
        if (dur > 0)
        {
            blend = BlendLength(dur, -2.0f);
            int diff = lengthMs - blend;
            lengthMs = blend + dur;
            speed = (float)diff / (float)dur;
        }
    }
    Play(row, speed, (float)(1000.0 / (float)blend), 1);
    return lengthMs - blend;
}

// FUNCTION: 0x006A4270
int CCCreature::GetMinimapFlags()
{
    int flags = 0;
    unsigned int controlled;
    if (g_clientExoApp == 0)
        controlled = (unsigned int)-1;
    else
        controlled = g_clientExoApp->GetControlledCreatureId();

    flags += (controlled == CGameObject_data.Get()) ? 8 : 0;
    flags += showAsAllyOnMap.Get() ? 4 : 0;
    flags += isInParty.Get() ? 2 : 0;
    flags += isHostile.Get() ? 1 : 0;
    return flags;
}

// FUNCTION: 0x006A42E0
void CCCreature::UpdateModelOnScreen()
{
    modelOnScreen = 0;
    Graphics::IBaseObject *model = CCObject::GetCurrentModel();
    if (model == 0)
    {
        return;
    }
    if ((model->GetFlags() & 0x20) == 0)
    {
        CAppearance *app = appearance;
        if (app == 0 || app->appearanceType != 0xe)
        {
            int handle = selectionVfxHandle;
            if (handle == -1)
            {
                return;
            }
            CCObject *obj = g_clientExoApp->GetObjectById(handle);
            if (obj == 0)
            {
                return;
            }
            Graphics::IBaseObject *m2 = obj->CCObject::GetCurrentModel();
            if (m2 == 0)
            {
                return;
            }
            if ((m2->GetFlags() & 0x20) == 0)
            {
                return;
            }
        }
    }
    modelOnScreen = 1;
}

// FUNCTION: 0x006A4360
void EffectGUIInfo::SyncFromEffect(CGameEffect *e)
{
    a58.Set(e->abilityId);
    if (e->duration == 0)
    {
        a68.Set(0.0f);
    }
    else
    {
        a68.Set((float)(e->duration - e->elapsed) / (float)e->duration);
    }
    a78.Set(e->duration - e->elapsed);
    a88.Set(e->ConsidersHostile());
}

// FUNCTION: 0x006A43F0
CWalkHitInfo::CWalkHitInfo()
{
    unk40 = 0;
    unk44 = 0;
}

// FUNCTION: 0x006A4440
unsigned char CCItem::IsDroppableByte(CCItem *item)
{
    return item->droppable;
}

// FUNCTION: 0x006A4450
CombatTreeSetRecord::CombatTreeSetRecord()
{
    weaponSet = CCCombatData::s_weaponSetNone.weaponSet;
    name = CCCombatData::s_weaponSetNone.name;
    desc = CCCombatData::s_weaponSetNone.desc;
}

// FUNCTION: 0x006A44D0
int CCCreature::IsStealthedHostileTo(int otherId)
{
    if (stealthMode != 0)
    {
        if (IsHostileTo(otherId) != 0)
        {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x006A4500 CCPlaceable::IsInventoryEmpty
// FUNCTION: 0x006A4520 SmartData::Attribute<PortraitProperties *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006A4550 SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::HasMember
// FUNCTION: 0x006A4570 SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberCount
// FUNCTION: 0x006A4590 SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetOwner
// FUNCTION: 0x006A45C0 SmartData::Attribute<CCCreatureStats *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006A45F0 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromAttribute
// FUNCTION: 0x006A4650 SmartData::Attribute<Equipment *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006A4680 SmartData::Attribute<Equipment *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberCount

// FUNCTION: 0x006A46A0 SmartData::IndexedPointerMemberLookup<Equipment *>::GetMemberName

// FUNCTION: 0x006A4720 SmartData::Attribute<Inventory *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x006A4750 SmartData::PointerArrayMemberIteratorImpl<Equipment>::GetValue

// FUNCTION: 0x006A4770 SmartData::IndexedPointerMemberLookup<Inventory *>::GetMemberName

// FUNCTION: 0x006A47F0 SmartData::Attribute<PartyTactics *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x006A4830 ECBase::ECDynArray<CGameEffect *>::At

// FUNCTION: 0x006A4860
void Gff4::BlockRef::SetSint16(unsigned int fieldId, const short &value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = view.FindFieldById(fieldId);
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
        if ((t & 0xffff) != 3)
            return;
        block->WriteUInt16(GetFieldOffset(field) + blockOffset, reinterpret_cast<const unsigned short *>(&value));
    }
}

// FUNCTION: 0x006A48D0 SmartData::Attribute<PortraitProperties *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006A4990 SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::FindMember
// FUNCTION: 0x006A49B0 SmartData::Attribute<CCCreatureStats *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006A4A10 SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::RemoveMember
// FUNCTION: 0x006A4A40 SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetMemberName
// FUNCTION: 0x006A4A60 SmartData::Attribute<Equipment *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006A4AC0 SmartData::Attribute<Equipment *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006A4AE0 SmartData::Attribute<Equipment *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x006A4B10 SmartData::Attribute<Inventory *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006A4B70 SmartData::Attribute<Inventory *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006A4B90 SmartData::Attribute<Inventory *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x006A4BC0 SmartData::Attribute<PartyTactics *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006A4C20 SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::AddMember

// FUNCTION: 0x006A4CF0 Messages::Private::MemberFunctionMessageHandler<CCCreature,AcquireAllItemsMessage,{CCCreature::HandleMessage,0}>::Handle

// FUNCTION: 0x006A4D50
unsigned short Gff4::Block::ReadUInt16(Gff4::Block *block, int offset)
{
    return *(unsigned short *)((unsigned char *)block->data + offset);
}

// FUNCTION: 0x006A4DC0 std::_Find<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *,SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >

// FUNCTION: 0x006A4E00 std::_Uninit_copy<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *,SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *,std::allocator<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >

// FUNCTION: 0x006A4EA0
Math::Vector4f *CCCreature::GetStrikePoint(Math::Vector4f *out, const Math::Vector4f *from)
{
    MeleeRing *r;
    out->x = position.x;
    out->y = position.y;
    out->z = position.z;
    r = meleeRings.NearestUsableRing(from);
    if (r)
    {
        Math::Vector4f t;
        t.x = r->centre.x;
        t.y = r->centre.y;
        t.z = r->centre.z;
        out->v = t.v;
    }
    return out;
}

// FUNCTION: 0x006A4F00
bool __cdecl CAppearance::LoadFromCreatureTemplate(CAppearance *appearance, ECBase::ECString *resref)
{
    CResGFF::ListRef list;
    unsigned int root;
    unsigned int elem;
    int success;
    unsigned char slot;
    unsigned int index;
    CExoGFF *gff = new CExoGFF(TemplateResourceAddress(*resref), 0x7eb);

    if (gff->loaded == 0)
    {
        delete gff;
        return false;
    }

    gff->GetRootStruct(&root);
    ReadFromGff3(appearance, gff, &root, 0);
    CCItem item(-1, 0);

    if (gff->GetList(&list, &root, "Equip_ItemList") == 1)
    {
        index = 0;
        if (gff->GetListCount(&list) > 0)
        {
            do
            {
                gff->GetListElement(&elem, &list, index);
                success = 0;
                if (gff->ReadFieldINT(&elem, "SetNumber", &success, -1) != 1)
                {
                    slot = SlotOfInventorySlot((unsigned char)gff->GetStructType(&elem));
                    ResRef slotRes = gff->ReadFieldCResRef(&elem, "TemplateResRef", &success, ResRef(""));
                    if (success != 0)
                    {
                        if (item.CCItem::LoadTemplate(&slotRes, false, 0) &&
                            slot != ScriptConst::INVENTORY_SLOT_INVALID)
                        {
                            appearance->SetSlotBaseItem(slot, item.baseItemRow);
                            (appearance)->SetSlotVariation(slot, item.variation);
                            appearance->SetSlotMaterialType(slot, item.materialType.Get());
                            appearance->SetSlotTintOverride(slot, item.tintOverride);
                            (appearance)->SetSlotHeraldry(slot, item.heraldry);
                        }
                    }
                }
                index = index + 1;
            } while (index < gff->GetListCount(&list));
        }
        delete gff;
        return true;
    }
    delete gff;
    return false;
}

static __forceinline AppearanceCache::AppearanceEntry *AppearanceRow(CAppearance *appearance)
{
    unsigned int type = appearance->appearanceType;
    return static_cast<AppearanceCache::AppearanceEntry *>(g_appearanceCache.GetEntry(type));
}

// FUNCTION: 0x006A51C0
bool CCCreature::GetSyncTreeName(ECBase::ECString *outName)
{
    CAppearance *a = appearance;
    bool result = false;
    if (a != 0)
    {
        *outName = AppearanceRow(a)->s60;
        result = *outName != &g_emptyString;
    }
    return result;
}

// FUNCTION: 0x006A5200
bool CCCreature::ThrottleUpdate(float *param_1)
{
    static unsigned char s_throttleUpdates = 1;
    UpdateModelOnScreen();
    if (timeSinceFullUpdate < 0.0f)
    {
        timeSinceFullUpdate = *param_1;
    }
    else
    {
        timeSinceFullUpdate = *param_1 + timeSinceFullUpdate;
        if (!modelOnScreen)
        {
            if (!isInParty.Get() && s_throttleUpdates)
            {
                float thr = 0.5f;
                int lod = GetModelLodLevel();
                if (lod == 0)
                    thr = 0.1f;
                else if (lod == 2)
                    thr = 0.2f;
                if (timeSinceFullUpdate < thr)
                    return false;
            }
        }
    }
    *param_1 = timeSinceFullUpdate;
    timeSinceFullUpdate = 0.0f;
    return true;
}

// FUNCTION: 0x006A52C0
void CCCreature::UpdateInteractionMarker(bool force, bool highlightHeld)
{
    bool create = false;
    if (cursorTargeted != 0 || highlighted != 0 || force)
    {
        bool active = IsActive();
        active = active && deactivationPending == 0;
        bool ok = !IsDead() && IsPickable() && CanGlow();
        if (active && ok && visible != 0 && IsWithinCameraRange() && IsObjectNearCameraFocus(this))
            create = true;
    }
    if (create)
        CreateStatsFloaty();
    else
        DestroyStatsFloaty();
    {
        SubActionProgress *p = GetOrCreateSubActionProgress();
        float v = p->progress.Get();
        if (v == 0.0f && GetOrCreateSubActionProgress()->interrupted == 0)
            return;
    }
    if (interactionFloaty == 0)
    {
        interactionFloaty = FloatyLayer::Get()->AddFloaty(this, 4);
    }
}

// FUNCTION: 0x006A53D0
void CCCreature::OnAnimationPlayed()
{
    CCObject::OnAnimationPlayed();
    ResumeLookAt();
}

// FUNCTION: 0x006A53E0
void CCCreature::UpdateAILevel()
{
    int level = -1;
    unsigned int id = CGameObject_data.Get();
    if ((unsigned int)g_clientExoApp->GetControlledCreatureId() == id)
    {
        level = 4;
    }
    else
    {
        if (combatData != 0 && combatData->combatState != 0)
        {
            level = AI::AdjustAILevelForBand(this, 2);
        }
        else
        {
            bool handled = false;
            if (g_clientExoApp->GetParty() != 0)
            {
                unsigned int id2 = CGameObject_data.Get();
                if (g_clientExoApp->GetParty()->IsInParty(id2))
                {
                    level = 3;
                    handled = true;
                }
            }
            if (!handled)
            {
                unsigned int myArea = areaId;
                if (myArea == g_clientExoApp->GetControlledCreatureAreaId())
                    level = AI::AdjustAILevelForBand(this, 1);
            }
        }
    }
    g_clientExoApp->aiMaster->ForScript_SetAILevel(this, level);
}

// FUNCTION: 0x006A5490
void CCCreature::UpdateLightSubsetIndex()
{
    CCArea *area = GetArea();
    if (area != 0)
    {
        Location loc;
        int subset = -1;
        loc.orientation.x = 0.0f;
        loc.orientation.y = 0.0f;
        loc.orientation.z = 0.0f;
        loc.areaId = area->CGameObject_data.Get();
        loc.position.v = position.v;
        g_clientExoApp->pathfindingWorld->GetCellData(loc, 0, &subset);
        SetLightSubsetIndex(subset);
    }
}

// FUNCTION: 0x006A5510
void CCCreature::UpdateVegetationSound(const float *position)
{
    if (Audio::ShouldPlayMovementSound(this))
    {
        Math::Vector4f pos;
        pos.x = this->position.x;
        pos.y = this->position.y;
        pos.z = this->position.z;
        if (position != 0)
        {
            pos.v = _mm_load_ps(position);
        }
        {
            __m128 diff = _mm_sub_ps(vel9F0.v, pos.v);
            float dist = diff.m128_f32[0] * diff.m128_f32[0] + diff.m128_f32[1] * diff.m128_f32[1] +
                         diff.m128_f32[2] * diff.m128_f32[2];
            if (dist > vegetationSoundDistance)
            {
                unsigned int rowId = GetVegetationSoundRow();
                if (0 < (int)rowId && g_rules != 0)
                {
                    GdaStore *gda = g_rules->gdaStore;
                    C2DASource *table = gda->FindTable(0x9b);
                    if (table != 0)
                    {
                        ECBase::ECString s;
                        bool ok = table->GetStringByRowId(rowId, movementSoundMaterial, &s);
                        if (ok)
                        {
                            SoundManager::Get()->PlayOneShot(&s, &pos, false, 0);
                        }
                        vel9F0.v = pos.v;
                        int r = rand() % 100;
                        vegetationSoundDistance = (float)((double)r * 0.004f + 0.8f);
                    }
                }
            }
        }
    }
}

static __forceinline void SetDrawn(CCCombatData *data, unsigned char drawn, int which)
{
    data->SetWeaponsDrawn(drawn, which);
}

// FUNCTION: 0x006A56B0
void CCCreature::UpdateWeaponTrees(unsigned char isEquip, int eventId)
{
    ECBase::ECString *p1 = &AppearanceRow(appearance)->s28;
    ECBase::ECString *p2 = &AppearanceRow(appearance)->s44;
    CCCombatData *data1 = combatData;
    ECBase::ECString name1(data1->GetCombatTreeSetRecord().name);
    if (name1.size() == 0)
    {
        Equipment *eq = equipment.Get();
        CCItem *it = eq->slots.ItemIn(ScriptConst::INVENTORY_SLOT_MAIN);
        if (it != 0)
        {
            ECBase::ECString tmp;
            g_rules->GetString(6, it->GetBaseItem(), 0x8bf8fc78, &tmp);
            if (tmp.size() != 0)
            {
                name1 = tmp;
            }
        }
    }
    ECBase::ECString name2(combatData->GetCombatTreeSetRecord().desc);
    if (name2.size() == 0)
    {
        Equipment *eq = equipment.Get();
        CCItem *it = eq->slots.ItemIn(ScriptConst::INVENTORY_SLOT_MAIN);
        if (it != 0)
        {
            ECBase::ECString tmp;
            g_rules->GetString(6, it->GetBaseItem(), 0x543cc507, &tmp);
            if (tmp.size() != 0)
            {
                name2 = tmp;
            }
        }
    }
    int which = 0;
    if (eventId == 3 || eventId == 5)
    {
        which = 1;
    }
    else if (eventId == 4 || eventId == 6)
    {
        which = 2;
    }
    AnimBase *anim = GetAnimation();
    if (isEquip)
    {
        SetDrawn(combatData, 1, which);
        if (anim == 0)
            return;
        anim->MoveTreeBefore(&name1, p1);
        anim->MoveTreeBefore(&name2, p2);
    }
    else
    {
        CCCombatData *cd = combatData;
        SetDrawn(cd, 0, which);
        if (anim == 0)
            return;
        anim->MoveTreeBefore(p1, &name1);
        anim->MoveTreeBefore(p2, &name2);
    }
}

// FUNCTION: 0x006A59D0
void CCCreature::ResetTwitchCountdown(int initial)
{
    static float s_twitchCountdownSpreadFraction = 0.5f;
    int base;
    if (g_clientExoApp->GetGameMode() != 3)
    {
        if (GetParty() != 0 && GetParty()->IsInParty(CGameObject_data.Get()))
        {
            base = (int)CRules::GetGlobalFloat(0xc, 0x3fc13de1, 0.0f);
        }
        else if (IsHostileTo(g_clientExoApp->GetControlledCreatureId()))
        {
            base = (int)CRules::GetGlobalFloat(0xd, 0x3fc13de1, 0.0f);
        }
        else
        {
            base = (int)CRules::GetGlobalFloat(0xe, 0x3fc13de1, 0.0f);
        }
    }
    else
    {
        base = (int)CRules::GetGlobalFloat(0xf, 0x3fc13de1, 0.0f);
    }
    if (base > 0)
        idleTwitchCountdown = rand() % (int)((float)base * s_twitchCountdownSpreadFraction) + base;
    else
        idleTwitchCountdown = 0;
    idleTwitchCountdown += initial;
}

// FUNCTION: 0x006A5AD0
bool CCCreature::MakeBodyfallSoundKey(unsigned int *key)
{
    key[0] = 1;
    key[1] = movementSoundMaterial;
    key[2] = GetSurfaceSoundRow();
    key[3] = bodySoundMaterial;
    return true;
}

// FUNCTION: 0x006A5B00
bool CCCreature::MakeAbilityCastSoundKey(AnimEvent *eventString, unsigned int *key)
{
    if (EventStringHasPlayHit(eventString))
    {
        unsigned int uVar4 = 0;
        CastRecord *rec = GetCastRecord();
        if (rec != 0)
        {
            unsigned int casterId = rec->targetId;
            if (CGameObject_data.Get() == casterId)
            {
                return true;
            }
            CCCreature *c = g_clientExoApp->GetCreatureById(casterId);
            if (c != 0)
            {
                uVar4 = (unsigned int)c->bodySoundMaterial;
            }
        }
        key[0] = 4;
        key[1] = 0x9a;
        key[2] = uVar4;
        key[3] = GetHandWeaponSoundMaterial(eventString, 0);
    }
    return true;
}

// FUNCTION: 0x006A5B70
bool CCCreature::OnAnimEventWeaponBlocked(AnimEvent *event)
{
    if (Lod::IsModelLevelAtMost2(this) != 0)
    {
        VisualEffectParams buf;
        buf.row = 8;
        buf.owner = CGameObject_data.Get();
        VfxManager::Get()->Place(&buf, -1, 0, 0, 0, 0);
    }
    return true;
}

// FUNCTION: 0x006A5C10
bool CCCreature::OnAnimEventDecapitateVFX(AnimEvent *event)
{
    if (CanBleed())
    {
        VisualEffectParams p;
        p.row = 0x402;
        p.owner = CGameObject_data.Get();
        int r = VfxManager::Get()->Place(&p, -1, 0, 0, 0, 0);
        return r != -1;
    }
    return true;
}

// FUNCTION: 0x006A5CD0
void CCCreature::DestroyMadeAmmo(int weaponSet)
{
    if (g_inventoryFlags & 0x200)
        return;
    ItemLocationKey key(0, 0, ItemLocationKeySlotSet(ScriptConst::INVENTORY_SLOT_RANGEDAMMO, weaponSet));
    CCItem *item = equipment.Get()->GetItemAt(key);
    if (item != 0 && item->defaultAmmo.Get() != 0)
    {
        ItemMove move = ItemLocation::RemoveItemFromItsLocation(item, 1);
        if (move.success == 1)
        {
            move.item->ForScript_DestroyObject(0);
        }
    }
}

// FUNCTION: 0x006A5DE0
void CCCreature::SnapToGround(Math::Vector4f *position)
{
    if (GetArea() != 0)
    {
        RefreshGroundCache();
        float previousHeight = groundHeight;
        float z = this->position.z;
        position->z = z;
        position->z = GetArea()->GroundHeight(position, 0, 0);
        float height = GetHeight(0);
        float diff = position->z - previousHeight;
        if (fabs(diff) > height)
        {
            CWalkHitInfo hit;
            Math::Vector4f lastHit;
            Math::Vector4f target;
            target.x = position->x;
            target.y = position->y;
            Math::Vector4f firstHit;
            firstHit.x = 0;
            firstHit.y = 0;
            firstHit.z = 0;
            lastHit.x = 0;
            lastHit.y = 0;
            lastHit.z = 0;
            target.z = height + previousHeight;
            if (!GetArea()->RaycastAllSegmentWalk(&this->position, &target, &firstHit, &lastHit, &hit))
            {
                position->z = previousHeight;
            }
        }
    }
}

// FUNCTION: 0x006A5F40
void CCCreature::ForScript_SetControllable(bool value)
{
    controllable = value;
    if (!value)
    {
        CCParty *party = GetParty();
        if (party != 0)
        {
            unsigned int id = CGameObject_data.Get();
            party->Deselect(id);
            if (g_clientExoApp == 0 || g_clientExoApp->GetControlledCreatureId() == -1)
            {
                party->SelectFirstControllable();
            }
        }
    }
}

// FUNCTION: 0x006A5F90
void CCCreature::SetSelectionVfx(int param_1, bool param_2)
{
    if (selectionVfxRow != param_1 || param_2)
    {
        int id = selectionVfxHandle;
        if (id != -1)
        {
            VfxManager::Get()->Remove(id, false);
            selectionVfxRow = 0;
            selectionVfxHandle = -1;
        }
        if (param_1 != 0)
        {
            VisualEffectParams args;
            args.row = param_1;
            args.owner = CGameObject_data.Get();
            selectionVfxHandle = VfxManager::Get()->Place(&args, -1, 0, 0, 0, 0);
        }
        selectionVfxRow = param_1;
    }
}

// FUNCTION: 0x006A6080
void CCCreature::RaiseAttackImpact(AnimEvent *swing, AttackRecord *impact)
{
    if (swing == 0 || impact == 0 || impact->result == 0)
        return;
    unsigned int id = CGameObject_data.Get();
    CScriptEvent *ev = new CScriptEvent();
    ev->type = ScriptConst::EVENT_TYPE_ATTACK_IMPACT;
    ev->creator = id;
    ev->SetObject(0, id);
    ev->SetObject(1, impact->targetId);
    ev->target = impact->targetId;
    ev->SetInteger(0, impact->result);
    ev->SetInteger(1, impact->effectId);
    g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, CGameObject_data.Get(), CGameObject_data.Get(), 10, ev);
    if (impact->result == 0 || impact->result == 3)
        return;
    Equipment *eq = equipment.Get();
    CCItem *pc = eq->slots.ItemIn(ScriptConst::INVENTORY_SLOT_BITE);
    if (pc == 0)
    {
        bool mainHand = SwingIsMainHand(swing);
        eq = equipment.Get();
        pc = eq->slots.ItemIn(mainHand ? ScriptConst::INVENTORY_SLOT_MAIN : ScriptConst::INVENTORY_SLOT_OFFHAND);
    }
    if (pc != 0)
        pc->QueueOnHitEvents(impact, CGameObject_data.Get());
    CCCreature *other = g_clientExoApp->GetCreatureById(impact->targetId);
    if (other != 0)
    {
        Equipment *oq = other->equipment.Get();
        CCItem *chest = oq->slots.ItemIn(ScriptConst::INVENTORY_SLOT_CHEST);
        if (chest != 0)
            chest->QueueOnHitEvents(impact, impact->targetId);
    }
}

// FUNCTION: 0x006A6230
void CCCreature::OnAnimEventAttackImpact(AnimEvent *event)
{
    bool useMain = true;
    if (event != 0)
    {
        ECBase::ECString s(event->value);
        if (s.Find(L"Left", 0) != -1)
            useMain = false;
    }
    AttackRecord *impact;
    if (useMain)
        impact = GetMainHandAttackRecord();
    else
        impact = GetOffHandAttackRecord();
    RaiseAttackImpact(event, impact);
}

// FUNCTION: 0x006A62F0
void CCCreature::OnAnimEventDeathblowDamage(AnimEvent *event)
{
    if (!CanBleed())
        return;
    int iVar3 = 0x3f7;
    if (event != 0)
    {
        const wchar_t *value = event->value;
        ECBase::ECString s(value);
        int r = s.WideToLongSigned();
        if (r != 0)
            iVar3 = r;
    }
    CGameEffect *effect = new CGameEffect(4);
    if (effect != 0)
    {
        effect->durationType = ScriptConst::EFFECT_DURATION_TYPE_INSTANT;
        effect->SetInteger(0, iVar3);
        effect->duration = 0; // duration at +0x2c
        unsigned int id = CGameObject_data.Get();
        CGameEffect::SetCreatorFromObjectId(effect, id);
        AddEffect(effect);
    }
}

// FUNCTION: 0x006A6400
CCItem *CCCreature::FindAbilityItem(int abilityId, ECBase::ECString *tag, bool allowAny)
{
    CCItem *fallback = 0;
    ItemLocation *loc = inventory.Get()->backpack.Get();
    unsigned int count = loc->CountItems();
    for (unsigned int i = 0; i < count; ++i)
    {
        CCItem *item = loc->GetItemByIndex(i);
        if (item != 0 && item->abilityId.Get() == (unsigned int)abilityId)
        {
            if (tag->size() == 0)
                return item;
            if (item->tagText.EqualsNoCase(*tag))
                return item;
            if (fallback == 0)
                fallback = item;
        }
    }
    if (!allowAny && fallback != 0)
        return fallback;
    return 0;
}

// FUNCTION: 0x006A64B0
void CCCreature::HandleEquipAnimationEvent(unsigned int eventId)
{
    unsigned int id = eventId;
    unsigned char local_12 = 0;
    unsigned char local_11 = 0;
    g_rules->GetBool(0x5f, id, 0x1bfdf3bc, &local_11);
    g_rules->GetBool(0x5f, id, 0x6dbfe040, &local_12);
    unsigned char slot = (local_12 == 0) + 3;
    unsigned char value = 0;
    if (appearance != 0)
    {
        unsigned int row = appearance->GetSlotBaseItem(slot);
        int a4, a3, a1, a2;
        a1 = -1;
        a2 = -1;
        a4 = -1;
        a3 = -1;
        if (g_rules->GetInt(6, row, 0x7083f7d4, &a1) && g_rules->GetInt(6, row, 0xa4c2c80b, &a2) &&
            g_rules->GetInt(6, row, 0x9cc4a4af, &a3) && g_rules->GetInt(6, row, 0x48859b70, &a4))
        {
            if (local_11 != 0)
                value = (local_12 != 0) ? (unsigned char)a4 : (unsigned char)a3;
            else
                value = (local_12 != 0) ? (unsigned char)a1 : (unsigned char)a2;
        }
    }
    AttachWeaponPart(static_cast<AnimBaseWield *>(animBase), appearance, slot, value);
    value = (id == 3 || id == 4);
    UpdateWeaponTrees(value, id);
    SetSoundMaterials(true);
}

// FUNCTION: 0x006A6640
void CCCreature::RefreshWieldedWeapons(int slot)
{
    unsigned char weaponsDrawn = combatData->WeaponsDrawn();
    bool handSlot = slot == ScriptConst::INVENTORY_SLOT_MAIN || slot == ScriptConst::INVENTORY_SLOT_OFFHAND;
    if (weaponsDrawn != 0 && !handSlot)
    {
        HandleEquipAnimationEvent(3);
        HandleEquipAnimationEvent(4);
        return;
    }
    UpdateWeaponTrees(0, 0);
}

// FUNCTION: 0x006A6690
void __cdecl ApplyGhostVfxToItem(CCItem *item)
{
    CGameEffect *effect = new CGameEffect(4);
    if (effect != 0)
    {
        effect->durationType = 4;
        effect->SetInteger(0, 0xbbf);
        effect->abilityId = 0x249f4;
        int creatorId = item->CGameObject_data.Get();
        CGameEffect::SetCreatorFromObjectId(effect, creatorId);
        item->AddEffect(effect);
    }
}

// FUNCTION: 0x006A6740
void CCCreature::ConsumeAmmunition()
{
    Equipment *eq = equipment.Get();
    CCItem *loc = eq->slots.ItemIn(ScriptConst::INVENTORY_SLOT_RANGEDAMMO);
    if (loc != 0)
    {
        if (!loc->defaultAmmo.Get())
        {
            int rule = 0;
            unsigned short row = loc->baseItemRow;
            g_rules->GetInt(6, row, 0x15032bb, &rule);
            if (rule != 0)
            {
                ItemMove move = ItemLocation::RemoveItemFromItsLocation(loc, 1);
                if (move.success == 1 && move.item != 0)
                {
                    delete move.item;
                }
                eq = equipment.Get();
                if (eq->slots.ItemIn(ScriptConst::INVENTORY_SLOT_RANGEDAMMO) == 0)
                {
                    eq = equipment.Get();
                    CCItem *w = eq->slots.ItemIn(ScriptConst::INVENTORY_SLOT_MAIN);
                    if (w != 0)
                    {
                        int ammo = 0;
                        unsigned short row2 = w->baseItemRow;
                        g_rules->GetInt(6, row2, 0xe6203b7e, &ammo);
                        if (ammo != 0)
                        {
                            int ws = equipment.Get()->GetActiveWeaponSet();
                            MakeAmmunition(ammo, w, ws);
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x006A68C0
void CCCreature::SetGender(unsigned char gender)
{
    appearance->SetGender(gender);
    unsigned int a = GetParty()->leader.Get();
    unsigned int b = CGameObject_data.Get();
    if (a != b)
        return;
    if (appearance->gender == 2)
    {
        g_tlkTable->SetGender(DAT_00AF1111); // 1 (female)
        return;
    }
    g_tlkTable->SetGender(DAT_00AF1110); // 0 (male)
}

// FUNCTION: 0x006A6940
bool EquipWeaponModel(unsigned char slot, CAppearance *app, AnimBaseWield *wield, unsigned int ownerId)
{
    ECBase::ECString name;
    name = Items::GetVariationModelName(app->GetSlotBaseItem(slot), app->GetSlotVariation(slot));
    if (name.size() != 0)
    {
        ECBase::ECString::Format(&name, L"%s%s", L"w_", name.c_str());
    }
    TintBlock tint;
    app->LoadSlotTints(&tint, slot);
    bool ok = LoadWeaponAndApplyTint(wield, &name, &tint, slot, ownerId, 1);
    if (!ok)
    {
        return false;
    }
    AnimBaseWield::ApplyHeraldry(wield, slot, app->GetSlotHeraldry(slot));
    int c1 = -1;
    int c2 = -1;
    if (g_rules->GetInt(6, app->GetSlotBaseItem(slot), 0x7083f7d4, &c1))
    {
        if (g_rules->GetInt(6, app->GetSlotBaseItem(slot), 0xa4c2c80b, &c2))
        {
            unsigned char part = (slot == 3) ? (unsigned char)c1 : (unsigned char)c2;
            if (!AttachWeaponPart(wield, app, slot, part))
            {
                return false;
            }
        }
    }
    return true;
}

// FUNCTION: 0x006A6B90
void CAppearance::UpdateHeadPartVisibility(CAppearance *appearance, AnimBase *model)
{
    if (appearance != 0 && model != 0)
    {
        Graphics::IBaseObject *holderModel = (model)->modelLods->currentModel;
        if (holderModel != 0)
        {
            unsigned char decap = (appearance)->decapitated;
            unsigned char part = 0;
            for (; part < 6; ++part)
            {
                ECBase::ECString name;
                (appearance)->HeadPartName(&name, part);
                if (name.size() == 0)
                    continue;
                {
                    int i;
                    for (i = 1; i < 10; ++i)
                    {
                        ECBase::ECString key = name.Left(name.size() - 1) + static_cast<long>(i);
                        Graphics::IRenderableNode *node = holderModel->FindRenderableNodeByName(&key);
                        if (node == 0)
                        {
                            break;
                        }
                        if (decap == 1)
                        {
                            if (part == 4)
                                SetNodeHidden(node, false);
                            else
                                SetNodeHidden(node, true);
                        }
                        else
                        {
                            if (part == 4)
                                SetNodeHidden(node, true);
                            else
                                SetNodeHidden(node, false);
                        }
                    }
                }
            }

            Graphics::IRenderableNode *n = FindEquipmentPartNode(appearance, model, 5);
            if (n != 0)
            {
                if (decap == 1)
                    SetNodeHidden(n, true);
                else
                    SetNodeHidden(n, false);
            }
        }
    }
}

// FUNCTION: 0x006A6D90
void CCCreature::SetBodyOverlayWeightSlot0(float blend)
{
    if (animBase == 0)
        return;
    unsigned short appearanceType = appearance->appearanceType;
    bool isType3 = appearanceType == 3;
    bool femaleType3 = isType3 && GetGender() == ScriptConst::GENDER_FEMALE;
    bool combatSpeed = movementController.combatSpeed;
    if (!femaleType3)
    {
        Equipment *equipped = equipment.Get();
        CCItem *chest = equipped->slots.ItemIn(ScriptConst::INVENTORY_SLOT_CHEST);
        bool useDefaultWeight = true;
        if (chest != 0)
        {
            ECBase::ECString overlay;
            unsigned short baseItem = chest->baseItemRow;
            g_rules->GetString(6, baseItem, 0x543cc507, &overlay);
            if (overlay.size() != 0 && !combatSpeed)
            {
                animBase->SetWeightRequest(0, 1, CRules::GetGlobalFloat(0x13, 0x3fc13de1, 0.1f), blend);
                useDefaultWeight = false;
            }
        }
        if (!useDefaultWeight)
            return;
        animBase->weightRequests.SetRequest(0, 1, 0.0f, blend);
    }
    else
    {
        Equipment *equipped = equipment.Get();
        CCItem *chest = equipped->slots.ItemIn(ScriptConst::INVENTORY_SLOT_CHEST);
        float weight = 0.0f;
        if (!combatSpeed && chest != 0)
        {
            int baseItem = chest->baseItemRow;
            if (baseItem >= 9)
            {
                if (baseItem > 11)
                {
                    if (baseItem == 12)
                        weight = 0.2f;
                    else
                        weight = 0.1f;
                }
                else
                    weight = 0.15f;
            }
            else
                weight = 0.1f;
        }
        animBase->weightRequests.SetRequest(0, 1, weight, blend);
    }
}

// FUNCTION: 0x006A6F60
void CCCreature::SetBodyOverlayWeightSlot1(float blend)
{
    if (animBase != 0)
    {
        float local = 0.0f;
        bool isT3 = false;
        if (!movementController.combatSpeed)
            isT3 = appearance->appearanceType == 3;
        if (isT3)
        {
            if (GetGender() == ScriptConst::GENDER_MALE)
                local = CRules::GetGlobalFloat(0x14, 0x3fc13de1, 0.2f);
            else
                local = 0.1f;
        }
        animBase->weightRequests.SetRequest(1, 1, local, -1.0f);
    }
}

// FUNCTION: 0x006A6FF0
void CCCreature::UpdateCoarseSelectionActor()
{
    Physics::PhysicsActor *actor = FindCoarseSelectionActor();
    if (actor == 0)
    {
        CreateCoarseSelectionActor();
        return;
    }
    Math::Vector4f pos(position.x, position.y, position.z, 1.0f);
    if (IsDead())
    {
        pos.z = pos.z - GetHeight(0);
    }
    else
    {
        float r = appearance->radius;
        if (GetHeight(0) >= r * 2.0f)
            pos.z = (float)(pos.z - appearance->radius * 1.600000023841858);
        else
            pos.z = (float)(pos.z - appearance->radius * 1.7999999523162842);
    }
    Math::Matrix4x4f m = Math::Matrix4x4f::TranslationFromVector4(pos);
    actor->SetGlobalPose(m.Floats());
}

// FUNCTION: 0x006A70E0
bool CCCreature::HandleMessage(const AcquireItemMessage &msg)
{
    CCItem *item = g_clientExoApp->GetItemById(msg.itemId);
    if (item != 0)
    {
        GUI::GUIManager::Get()->PlayGUISound(0x12, L"Click");
        InventoryFlagsGuard restore(0x424);
        ItemLocation *holder = item->location;
        ItemMove result = MoveItemIn(item);
        if (result.success == 0)
        {
            {
                Messages::Send(
                    &GUI::InvokeCallbackMessage(L"inventory", L"Inventory.FlashFullOverlay", *result.message.GetText()),
                    g_clientExoApp->GetGUISystem());
            }
            __pragma(inline_depth(0)) if (!result.displaced.empty())
            {
                __pragma(inline_depth()) result.MoveItemsTo(holder);
            }
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x006A72E0
bool CCCreature::HandleMessage(const DropItemMessage &msg)
{
    CCItem *item = g_clientExoApp->GetItemById(msg.itemId);
    if (item != 0)
    {
        InventoryFlagsGuard scope(0x400);
        ItemMove move = ItemLocation::RemoveItemFromItsLocation(item, -1);
        if (move.success)
        {
            stats.Get()->UpdateQuickbarUsable();
            CCItem *old = move.item;
            if (old != 0)
            {
                delete old;
            }
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x006A73E0
bool CCCreature::HandleMessage(const DisplayFloatyMessage &msg)
{
    CCParty *party = g_clientExoApp->GetParty();
    if (party == 0)
    {
        return false;
    }
    bool inParty = party->IsInParty(CGameObject_data.Get()) == 1;
    int style = msg.style;
    if (style != 1 && style != 2)
    {
        FloatyLayer::Get()->AddMessageFloaty(this, &msg.text, style, msg.colour, msg.duration);
        return true;
    }
    CClientOptions *opts = g_ClientOptions;
    if (!inParty || !opts->attrD8.Get())
    {
        if (!isHostile.Get())
        {
            return true;
        }
        if (!opts->attrE8.Get())
        {
            return true;
        }
    }
    FloatyLayer::Get()->AddMessageFloaty(this, &msg.text, style, msg.colour, msg.duration);
    return true;
}

static __forceinline CCCreatureStats *QuickslotStats(
    SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> &attribute)
{
    return attribute.Get();
}

// FUNCTION: 0x006A74B0
bool CCCreature::HandleMessage(const SetQuickslotMessage &m)
{
    QuickslotStats(stats)->SetQuickslot(m.slotIndex, m.abilityId, m.itemTag, m.itemTemplateResRef);
    stats.Get()->RebuildQuickbar();
    stats.Get()->UpdateQuickbarUsable();
    return true;
}

// The sums are temporaries: the exe builds them, Scale3's results and the FromTo
// and Multiply products in the slots of dead locals (offset, front, back)
static __forceinline Math::Vector4f AddVectors(const Math::Vector4f &a, const Math::Vector4f &b)
{
    return Math::Vector4f(_mm_add_ps(a.v, b.v));
}

static __forceinline float DegreesToRadians(float degrees)
{
    return degrees * 0.017453279346227646;
}

// By reference: the rates are reloaded at each use, not kept across the stores
template <class T> static __forceinline T TiltLerp(const T &from, const T &to, float t)
{
    return (1.0f - t) * from + t * to;
}

// FUNCTION: 0x006A7520
void CCCreature::UpdateTerrainTilt()
{
    static float s_terrainTiltMinLimitDegrees = 60.0f;
    static float s_terrainTiltMaxRate = 720.0f;
    static float s_terrainTiltMinRate = 180.0f;
    int gameMode = g_clientExoApp->GetGameMode();
    if (gameMode == 5 || gameMode == 4 || !placementDirty)
        return;
    unsigned int type = appearance->appearanceType;
    AppearanceCache::AppearanceEntry::TerrainTilt tilt =
        static_cast<AppearanceCache::AppearanceEntry *>(g_appearanceCache.GetEntry(type))->terrainTilt;
    if (GdaTables::GetAnimState(GetPlayingAnimation()) == 1)
    {
        if (!(tilt.pitchLimit > s_terrainTiltMinLimitDegrees))
            tilt.pitchLimit = s_terrainTiltMinLimitDegrees;
        if (!(tilt.rollLimit > s_terrainTiltMinLimitDegrees))
            tilt.rollLimit = s_terrainTiltMinLimitDegrees;
        tilt.mode = 1;
    }
    CCArea *area = GetArea();
    if (!area)
        return;
    float pitch = 0.0f, roll = 0.0f;
    // The ground probe offset: the creature's height above its position
    Math::Vector4f offset;
    offset.x = 0.0f;
    offset.y = 0.0f;
    const Math::Vector4f &direction = orientation;
    offset.z = GetHeight(false);
    float angle = DegreesToRadians(Vector3::ToAngle(direction));
    Quaternion yaw;
    yaw.FromAxisAngle(&Vector3f::UnitZ().x, angle);
    if (tilt.mode == 0)
    {
        RefreshGroundCache();
        Quaternion q;
        Quaternion::Multiply(
            &q, Quaternion::FromTo((Vector3 *)&Vector3f::UnitZ(), reinterpret_cast<const Vector3 *>(&groundVector)),
            yaw);
        pitch = Quaternion::Pitch(&q);
        roll = Quaternion::Roll(q);
    }
    else if (tilt.mode == 1)
    {
        // Sample the ground one personal space ahead and behind, average the tilts
        Math::Vector4f front(AddVectors(position, Vector3::Scale3(&direction.x, PersonalSpace())));
        Math::Vector4f back(
            AddVectors(position, Vector3::Scale3(Vector3f(-direction.x, -direction.y, -direction.z), PersonalSpace())));
        bool found = false;
        const Vector3f &up1 = Vector3f::UnitZ();
        Math::Vector4f normal1;
        normal1.x = up1.x;
        normal1.y = up1.y;
        normal1.z = up1.z;
        {
            Math::Vector4f probe = AddVectors(offset, front);
            area->GroundHeight(&probe, &found, &normal1);
        }
        if (found)
        {
            const Vector3f &up2 = Vector3f::UnitZ();
            Math::Vector4f normal2;
            normal2.x = up2.x;
            normal2.y = up2.y;
            normal2.z = up2.z;
            {
                Math::Vector4f probe = AddVectors(offset, back);
                area->GroundHeight(&probe, &found, &normal2);
            }
            if (found)
            {
                Quaternion q;
                Quaternion::Multiply(
                    &q, Quaternion::FromTo((Vector3 *)&Vector3f::UnitZ(), reinterpret_cast<const Vector3 *>(&normal1)),
                    yaw);
                pitch = Quaternion::Pitch(&q);
                roll = Quaternion::Roll(q);
                Quaternion product;
                q = *Quaternion::Multiply(
                    &product,
                    Quaternion::FromTo((Vector3 *)&Vector3f::UnitZ(), reinterpret_cast<const Vector3 *>(&normal2)),
                    yaw);
                pitch += Quaternion::Pitch(&q);
                roll += Quaternion::Roll(q);
                pitch *= 0.5;
                roll *= 0.5;
            }
        }
    }
    float pitchLimit = tilt.pitchLimit;
    float low = -pitchLimit;
    pitch = (pitch > low ? pitch : low) < pitchLimit ? (pitch > low ? pitch : low) : pitchLimit;
    float rollLimit = tilt.rollLimit;
    low = -rollLimit;
    roll = (roll > low ? roll : low) < rollLimit ? (roll > low ? roll : low) : rollLimit;
    bodyTiltA = pitch;
    bodyTiltB = roll;
    if (!applyAtOnce)
    {
        Quaternion q;
        animBase->GetOrientation(&q);
        float curPitch = Quaternion::Pitch(&q);
        float curRoll = Quaternion::Roll(q);
        float t = fabsf(pitch - curPitch);
        t = (float)(t / 180.0 < 1.0 ? t / 180.0 : 1.0);
        bodyTiltRateA = TiltLerp(s_terrainTiltMinRate, s_terrainTiltMaxRate, t);
        t = fabsf(roll - curRoll);
        t = (float)(t / 180.0 < 1.0 ? t / 180.0 : 1.0);
        bodyTiltRateB = TiltLerp(s_terrainTiltMinRate, s_terrainTiltMaxRate, t);
    }
    placementDirty = false;
}

// FUNCTION: 0x006A7AE0
void CCCreature::UpdateBodyTilt(float dt)
{
    static float s_bodyTiltRateScaleMode2 = 0.2f;
    static float s_bodyTiltRateScaleMode1 = 0.8f;
    static float s_bodyTiltRateScaleRootMotion = 0.1f;
    UpdateTerrainTilt();
    float rate = 1.0f;
    if (movementController.state == 2)
        rate = s_bodyTiltRateScaleMode2;
    else if (movementController.state == 1)
        rate = s_bodyTiltRateScaleMode1;
    else if (movementController.state == 0 && IsRootMotionClipHeld())
        rate = s_bodyTiltRateScaleRootMotion;
    float pitch, roll, yaw;
    Quaternion q;
    animBase->GetOrientation(&q);
    yaw = Quaternion::Yaw(&q);
    pitch = Quaternion::Pitch(&q);
    roll = Quaternion::Roll(q);
    float newPitch;
    float diff = fabsf(bodyTiltA - pitch);
    if (diff < Math::EPSILON || applyAtOnce)
        newPitch = bodyTiltA;
    else
    {
        float step = bodyTiltRateA * rate * dt < diff ? bodyTiltRateA * rate * dt : diff;
        if (bodyTiltA < pitch)
            step = (float)(step * -1.0);
        newPitch = step + pitch;
    }
    float newRoll;
    diff = fabsf(bodyTiltB - roll);
    if (diff < Math::EPSILON || applyAtOnce)
        newRoll = bodyTiltB;
    else
    {
        float step = bodyTiltRateB * rate * dt < diff ? bodyTiltRateB * rate * dt : diff;
        if (bodyTiltB < roll)
            step = (float)(step * -1.0);
        newRoll = step + roll;
    }
    if (newPitch == pitch && newRoll == roll)
        return;
    Quaternion o = Quaternion::FromYawPitchRoll(yaw, newPitch, newRoll);
    animBase->SetOrientation(&o);
}

// FUNCTION: 0x006A7D30
bool CCCreature::IsControlled()
{
    int a = CGameObject_data.Get();
    if (a == g_clientExoApp->GetControlledCreatureId())
        return true;
    return false;
}

// FUNCTION: 0x006A7D50
void CCCreature::SetRacialType(int race)
{
    if (stats.Get() != 0)
    {
        stats.Get()->SetRacialType(race);
    }
    if (appearance != 0)
    {
        appearance->SetUnk54(race);
    }
}

// FUNCTION: 0x006A7D90
int CCCreature::GetRacialType()
{
    if (stats.Get() != 0)
    {
        return stats.Get()->GetRacialType();
    }
    if (appearance != 0)
    {
        return appearance->dw54;
    }
    return -1;
}

// FUNCTION: 0x006A7DD0
void CCCreature::SetCurrentHealth(int value, bool playEffects)
{
    if (stats.Get())
    {
        (*stats.GetValueAddress())->SetCurrent(7, (float)value, playEffects);
    }
}

// FUNCTION: 0x006A7E10
int CCCreature::PathBlocker()
{
    static const double s_blockerDistanceSquared = 25.0;
    CCPlaceable *pl;
    unsigned int result = (unsigned int)-1;
    CCArea *area = GetArea();
    if (area != 0)
    {
        MovementPath *mp = Movement();
        Math::Vector4f *bp = mp->path->GetBarredPosition();
        Math::Vector4f pos;
        pos.x = bp->x;
        pos.y = bp->y;
        pos.z = bp->z;
        ECBase::ECDynArray<unsigned int> *objs = &area->objectIds;
        for (unsigned int i = 0; i < objs->size(); ++i)
        {
            pl = g_clientExoApp->GetPlaceableById((*objs)[i]);
            if (pl != 0)
            {
                Math::Vector4f diff;
                diff.v = _mm_sub_ps(pos.v, pl->position.v);
                float dsq = (diff.y * diff.y + diff.x * diff.x) + diff.z * diff.z;
                if (dsq <= s_blockerDistanceSquared)
                {
                    if (pl->Covers(&pos.x))
                    {
                        result = pl->CGameObject_data.Get();
                        break;
                    }
                }
            }
        }
    }
    return result;
}

static __forceinline void Replay(CCCreature *creature, int clip)
{
    creature->Play(clip, 1.0f, 2.5f, 1);
}

// FUNCTION: 0x006A7F30
void CCCreature::SetCombatTrees(int on)
{
    AnimBase *anim = GetAnimation();
    movementController.SetCombatSpeed(on != 0);
    SetBodyOverlayWeightSlot0(3.0f);
    SetBodyOverlayWeightSlot1(3.0f);
    LookAt *look = GetLookAt();
    look->followBody = 0;
    if (on == 0)
    {
        look->followEyes = 1;
        look->followHead = 1;
    }
    else
    {
        look->followEyes = 0;
        look->followHead = 0;
    }
    ECString normal(AppearanceRow(appearance)->s0C);
    ECString combat(AppearanceRow(appearance)->s28);
    ECString &overlay = AppearanceRow(appearance)->s7C;
    if (!normal.empty() && !combat.empty())
    {
        if (normal.EndsWithNoCase(L".anb", 4))
            normal.resize(normal.size() - 4);
        if (combat.EndsWithNoCase(L".anb", 4))
            combat.resize(combat.size() - 4);
        int clip = anim->currentAnimId;
        ECString *name = anim->GetClipRootTreeName(clip);
        ECString before(name ? *name : ECString(L""));
        if (!on)
        {
            anim->SwapTreesIfOutOfOrder(&normal, &combat);
            anim->SetBlendTreePriority(&normal, 0);
            if (overlay.size() > 0)
                anim->SetBlendTreePriority(&overlay, 0);
        }
        else
        {
            anim->SwapTreesIfOutOfOrder(&combat, &normal);
            if (overlay.size() > 0)
                anim->SetBlendTreePriority(&overlay, 0x7fffffff);
            ECString tree;
            CCCreatureStats *creatureStats = stats.Get();
            ECBase::ECDynArray<int> *abilities = &creatureStats->activeModalAbilities;
            for (unsigned i = 0; i < abilities->size(); ++i)
            {
                g_rules->GetString(1, (*abilities)[i], 0x70f463fa, &tree);
                if (!tree.empty())
                    anim->SetBlendTreePriority(&tree, 0);
            }
        }
        name = anim->GetClipRootTreeName(clip);
        ECString after(name ? *name : ECString(L""));
        if (!before.EqualsNoCase(after))
            Replay(this, anim->currentAnimId);
    }
}

// FUNCTION: 0x006A8380
bool CCCreature::IsWithinCombatApproachRange(unsigned int *outId, const Math::Vector4f *tpos, bool checkFacing)
{
    static float s_combatApproachSlack = 1.5f;
    static volatile float s_combatApproachRangeExtra = 0.25f;
    bool result = false;
    if (IsInCombat())
    {
        unsigned int id = combatData->attackTargetId;
        CCObject *target = g_clientExoApp->GetObjectById(id);
        if (target != 0)
        {
            if (target->IsActive())
            {
                Math::Vector4f tp;
                Math::Vector4f diff;
                tp.x = target->position.x;
                tp.y = target->position.y;
                tp.z = target->position.z;
                float extra;
                float radius = target->PersonalSpace();
                CCCreature *ct = target->GetCreature();
                if (ct != 0)
                {
                    MeleeRing *ring = ct->meleeRings.NearestUsableRing(&this->position);
                    if (ring != 0)
                    {
                        diff.x = ring->centre.x;
                        diff.y = ring->centre.y;
                        diff.z = ring->centre.z;
                        radius = ring->radius;
                        tp.v = diff.v;
                    }
                }
                if (!HasRangedWeapon())
                {
                    extra = s_combatApproachSlack;
                    if (movementController.hasMoveTarget != 0)
                        extra = s_combatApproachRangeExtra + extra;
                    radius = extra + radius + PersonalSpace();
                    radius = radius * radius;
                    float d = Math::Vector4f::DistanceSquared(&tp, &this->position);
                    if (d < radius)
                    {
                        d = Math::Vector4f::DistanceSquared(&tp, tpos);
                        if (d < radius)
                        {
                            result = true;
                            if (checkFacing)
                            {
                                Math::Vector4f a;
                                diff.v =
                                    _mm_sub_ps(tpos->v,
                                               this->position.v);
                                Vector3::Normalized(&a, &diff);
                                __m128 origin = _mm_load_ps(&this->position.x);
                                __m128 current = tp.v;
                                _ReadBarrier();
                                _mm_store_ps(&diff.x, _mm_sub_ps(current, origin));
                                Vector3::Normalized(&tp, &diff);
                                float dot = Vector3::Dot3(&a.x, &tp.x);
                                if (dot < 0.0f)
                                    result = false;
                            }
                            if (result)
                                *outId = *(&id);
                        }
                    }
                }
            }
        }
    }
    return result;
}

// FUNCTION: 0x006A8580
bool CCCreature::RecheckWeaponsDrawn(bool a, bool b)
{
    CCCombatData *cd = combatData;
    unsigned char t = cd->templateWeaponsDrawn;
    unsigned char w = cd->WeaponsDrawn();
    if (w == t && !b)
    {
        return false;
    }
    CCCombatData *cd2 = combatData;
    if (a)
    {
        if (cd2->templateWeaponsDrawn == 1)
        {
            SetCombatTrees(1);
            HandleEquipAnimationEvent(3);
            HandleEquipAnimationEvent(4);
        }
    }
    else
    {
        unsigned char tw = cd2->templateWeaponsDrawn;
        int value = 2;
        if (tw)
        {
            value = 1;
        }
        CDataArrays *data = new CDataArrays();
        data->SetInteger(0, value);
        QueueNewCommand(0x27, data, 0, 0, 0, 0, 0);
    }
    return true;
}

// FUNCTION: 0x006A8680
float CCCreature::GetWeaponCombatRating(int hand)
{
    float rating = 0.0f;
    unsigned int mainHand;
    unsigned int offHand;
    GetHandItems(&mainHand, &offHand);
    CCItem *pItem;
    if (hand == 1)
        pItem = g_clientExoApp->GetItemById(mainHand);
    else
        pItem = g_clientExoApp->GetItemById(offHand);
    if (pItem != 0)
    {
        g_rules->GetFloat(6, (unsigned int)pItem->baseItemRow, 0xa2ce7725, &rating);
    }
    return rating;
}

// FUNCTION: 0x006A86F0
int CCCreature::GetWeaponBaseDamage(int hand)
{
    int result = 0;
    unsigned int mainHand;
    unsigned int offHand;
    GetHandItems(&mainHand, &offHand);
    CCItem *pvVar2;
    if (hand == 1)
    {
        pvVar2 = g_clientExoApp->GetItemById(mainHand);
    }
    else
    {
        pvVar2 = g_clientExoApp->GetItemById(offHand);
    }
    if (pvVar2 != 0)
    {
        unsigned short row = pvVar2->baseItemRow;
        bool bVar1 = g_rules->GetInt(6, row, 0x3f1a84f6, &result);
        if (!bVar1)
        {
            return 0;
        }
    }
    return result;
}

// FUNCTION: 0x006A8770
float CCCreature::GetHandWeaponStrengthModifier(int hand)
{
    float value = 0.0f;
    unsigned int mainHand;
    unsigned int offHand;
    GetHandItems(&mainHand, &offHand);
    CCItem *item;
    if (hand == 1)
    {
        item = g_clientExoApp->GetItemById(mainHand);
    }
    else
    {
        item = g_clientExoApp->GetItemById(offHand);
    }
    if (item != 0)
    {
        unsigned short row = item->baseItemRow;
        if (!g_rules->GetFloat(6, row, 0x1772174c, &value))
        {
            return 0.0f;
        }
    }
    return value;
}

// FUNCTION: 0x006A87E0
float CCCreature::GetHandWeaponArmourPenetration(CCCreature *target, int hand)
{
    float result = 0.0f;
    unsigned int offHand;
    unsigned int mainHand;
    GetHandItems(&mainHand, &offHand);
    CCItem *item;
    if (hand == 1)
    {
        item = g_clientExoApp->GetItemById(mainHand);
    }
    else
    {
        item = g_clientExoApp->GetItemById(offHand);
    }
    if (item != 0)
    {
        float v = 0.0f;
        g_rules->GetFloat(6, item->baseItemRow, 0x16731bcd, &v);
        double d = (double)v + 0.0;
        result = (float)d;
    }
    return result;
}

// FUNCTION: 0x006A8860
bool CCCreature::CanPerformPlaceableAction(CCPlaceable *placeable)
{
    bool enabled;
    if (placeable->GetAction(0) != 3)
    {
        enabled = true;
    }
    else
    {
        enabled = false;
        if (placeable->keyRequired == 0 && placeable->pickLock < 10000)
        {
            CCCreatureStats *s = stats.Get();
            enabled = s->HasAbility(0xfb4, 0);
        }
        if (!enabled)
        {
            enabled = inventory.Get()->FindByTag(placeable->keyName) != 0;
        }
    }
    placeable->RefreshActionLabels(enabled);
    return enabled;
}

// FUNCTION: 0x006A88F0
void CCCreature::ForScript_ScaleEquippedItems(int param_1)
{
    static const unsigned int s_materialColumnHashes[8] = {0xEE7D8E65u, 0xC550DDA6u, 0xDC4BECE7u, 0x930A7A20u,
                                                           0x8A114B61u, 0xA13C18A2u, 0xB82729E3u, 0x3FBF352Cu};
    static const int s_equipmentSlots[12] = {0, 1, 2, 4, 5, 6, 7, 9, 10, 11, 12, 13};
    if ((equippedItemsScaled == 0 || param_1 != 0) && combatantType == ScriptConst::CREATURE_TYPE_COMBATANT)
    {
        if (!g_clientExoApp->GetParty()->IsInParty(CGameObject_data.Get()))
        {
            equippedItemsScaled = 1;
            unsigned int row = 0;
            CCArea *p = GetArea();
            if (p)
                row = (unsigned int)p->areaId;
            if ((p != 0 && row != 0) || param_1 > 0)
            {
                int tmp = -1;
                if (param_1 <= 0)
                    g_rules->GetInt(0xe1, row, 0x39e0446f, &tmp);
                else
                    tmp = param_1;
                unsigned int idx = (unsigned int)(tmp / 3);
                if (idx <= 7)
                {
                    Equipment *eq = equipment.Get();
                    for (int i = 0; i < 12; ++i)
                    {
                        int slot = s_equipmentSlots[i];
                        CCItem *item = eq->slots.ItemIn(slot);
                        if (item && item->GetShowMaterial())
                        {
                            unsigned int mrow = (unsigned int)item->materialProgression.Get();
                            if (mrow)
                            {
                                int out = 0;
                                unsigned int col = s_materialColumnHashes[idx];
                                g_rules->GetInt(0xc7, mrow, col, &out);
                                if (out)
                                    item->SetMaterialType(out);
                            }
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x006A8A40
void CCCreature::RemoveAbility(int abilityId, ECBase::ECString *tag, unsigned char flag)
{
    int mode = flag ? 2 : 3;
    stats.Get()->RemoveAbility(abilityId, 4, tag, mode);
}

// FUNCTION: 0x006A8A70
void CCCreature::AddAbility(int abilityId, CCItem *sourceObject)
{
    int v = sourceObject->CGameObject_data.Get();
    stats.Get()->AddAbility(abilityId, 4, v);
}

// FUNCTION: 0x006A8AA0
unsigned char CCCreature::GetAppearanceHasTurnAttacks()
{
    unsigned int key = appearance->appearanceType;
    void *p = g_appearanceCache.GetEntry(key);
    return static_cast<AppearanceCache::AppearanceEntry *>(p)->flag98.v;
}

// FUNCTION: 0x006A8AC0
void CCCreature::RestoreState()
{
    if (charType == 1)
    {
        (*equipment.GetValueAddress())->MakeAllItemsDroppable(1);
        (*(*inventory.GetValueAddress())->backpack.GetValueAddress())->MakeAllItemsDroppable(1);
        ForScript_SetGroupId(0);
        CCParty *party = g_clientExoApp->GetParty();
        if (party != 0)
        {
            if (party->IsInPartyPool(CGameObject_data.Get()) == 0)
            {
                party->SetFollowerState(CGameObject_data.Get(), ScriptConst::FOLLOWER_STATE_ACTIVE);
            }
            party->OnSelectionChanged();
        }
    }
    UpdateAILevel();
    Play(GetNextAnimation(), 1.0f, -2.0f, 1);
    if (g_clientExoApp != 0 && g_clientExoApp->groupHostility != 0)
    {
        if (g_clientExoApp->GetParty() != 0)
        {
            int gid = groupId;
            int join = g_clientExoApp->GetParty()->joinGroupId;
            int h = g_clientExoApp->groupHostility->ForScript_GetGroupHostility(join, gid);
            bool hostile = (h == 1);
            isHostile.Set(hostile);
            return;
        }
    }
    isHostile.Set(false);
}

// FUNCTION: 0x006A8C10
void CCCreature::JoinPartyInventory(Inventory *partyInventory)
{
    Inventory *cur = inventory.Get();
    if (cur != partyInventory)
    {
        InventoryFlagsGuard guard(2);
        ItemMove move = ItemLocation::MoveAllItems(cur, partyInventory);
        Money *m = cur->money.Get();
        int amount = m->total.Get();
        (*partyInventory->money.GetValueAddress())->Add(amount);
        inventory.Set(partyInventory);
        delete cur;
    }
}

// FUNCTION: 0x006A8D10
bool CCCreature::CanBePushedAside()
{
    if (IsControlled() && IsInCombat())
        return false;
    if (InPartyByte())
    {
        Command *cmd = GetCurrentCommand();
        if (commandQueue.empty())
        {
            if (cmd != 0 && cmd->type != 0x0e && cmd->type != 0x0d)
                return false;
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x006A8D60
int CCCreature::IsStillPerceived(unsigned int id, int flag, bool, CCArea *area, CRoom *room, const Math::Vector4f *,
                                 unsigned char *stealthed)
{
    Math::Vector4f mine;
    Math::Vector4f theirs;
    *stealthed = 0;
    if (area == 0 || room == 0)
        goto failed;
    CCCreature *other = g_clientExoApp->GetCreatureById(id);
    if (other == 0)
        goto failed;
    if (other->areaId != areaId)
        goto failed;
    CRoom *otherRoom = other->room;
    if (!room->SeesRoom(otherRoom))
        goto failed;
    if (IsDead())
        goto failed;
    if ((unsigned char)other->IsActive() != 1)
        goto failed;
    if (other->IsDead())
        goto failed;

    mine.v = position.v;
    theirs.v = other->position.v;
    float dist = Math::Vector4f::Distance2D(&theirs, &mine);
    float range = stats.Get()->perceptionRange;
    if (flag != 0)
        range = 60.0f;
    if (!(dist < range))
        goto failed;
    if ((unsigned char)other->IsStealthedHostileTo(CGameObject_data.Get()))
    {
        *stealthed = 1;
        goto failed;
    }
    if (flag)
        return 1;
    mine.z += 1.7999999523162842;
    theirs.z += 1.7999999523162842;
    if (area->LineOfSight(&mine, &theirs, 0, -1, 0x24))
        return 1;
    goto failed;
failed:
    return 0;
}

// Parameters `space` and `flag` are unused in the exe (creature->PersonalSpace() is queried directly).
// FUNCTION: 0x006A8EE0
unsigned char CCCreature::MeleeRingSpot(unsigned int attackerId, Math::Vector4f *out, float space, bool claim, int flag)
{
    unsigned char lifted = 0;
    unsigned char result = 0;
    CCCreature *creature = g_clientExoApp->GetCreatureById(attackerId);
    if (creature != 0)
    {
        float offset = creature->meleeRings.At(0)->offset;
        lifted = creature->Movement()->parameters->stamped;
        if (lifted)
        {
            MovementPath *path = creature->Movement();
            path->LiftObstacle();
        }
        unsigned int area = creature->areaId;
        result = meleeRings.ClaimNearest(out, attackerId, area, &creature->position, creature->PersonalSpace(),
                                         offset, claim);
        if (lifted)
        {
            creature->PlaceObstacle();
        }
    }
    return result;
}

// FUNCTION: 0x006A8FA0
void CCCreature::ForScript_SwitchWeaponSet(unsigned int index)
{
    Equipment *eq = *equipment.GetValueAddress();
    if (index == 0xffffffff)
    {
        index = (eq->GetActiveWeaponSet() + 1) % (unsigned int)eq->GetSetCount();
    }
    unsigned int total = eq->GetSetCount();
    if (index < total)
    {
        eq->SwitchToSet(index);
        SetModelRoom();
    }
}

// FUNCTION: 0x006A9000
unsigned int CCCreature::GetDefaultEffectFlags()
{
    CAppearance *a = appearance;
    unsigned int result = 0;
    if (a != 0)
    {
        void *entry = g_appearanceCache.GetEntry(a->appearanceType);
        result = static_cast<unsigned int>(static_cast<AppearanceCache::AppearanceEntry *>(entry)->iA0.v);
    }
    return result;
}

// FUNCTION: 0x006A9030
void CCCreature::EnsurePartyTactics()
{
    if (tactics.Get() == 0)
    {
        PartyTactics *created = new PartyTactics(CGameObject_data.Get());
        tactics.Set(created);
        (*tactics.GetValueAddress())->RegisterClass();
    }
}

// FUNCTION: 0x006A90D0
bool CCCreature::HasLootableItems()
{
    int n = inventory.Get()->money.Get()->total.Get();
    if (n > 0)
        return true;
    if (equipment.Get()->CountItemsIf(&CCItem::IsDroppableByte) > 0)
        return true;
    int c = inventory.Get()->CountItemsIf(&CCItem::IsDroppableByte);
    if (c > 0)
        return true;
    return false;
}

// FUNCTION: 0x006A9140
int CCCreature::GetDeathblowAttackAnimationId()
{
    int iVar1 = 0;
    CombatTreeSetRecord record = combatData->GetCombatTreeSetRecord();
    int v = record.weaponSet;
    if (v == CCCombatData::s_weaponSetWS.weaponSet || v == CCCombatData::s_weaponSetOW.weaponSet)
    {
        iVar1 = 0x150;
    }
    else if (v == CCCombatData::s_weaponSetTW.weaponSet)
    {
        iVar1 = 0x151;
    }
    else if (v == CCCombatData::s_weaponSetDW.weaponSet)
    {
        iVar1 = 0x152;
    }
    return iVar1;
}

// FUNCTION: 0x006A91C0
int Pathfinding::Path::GetPointCount()
{
    Vector3 *f = waypoints.RawFirst();
    if (f == 0)
        return 0;
    return (waypoints.RawLast() - f);
}

// FUNCTION: 0x006A91E0
void CCCreature::ForScript_SpawnBodyBag(bool flag)
{
    static const char *s_bodyBagTemplateResRef = "gen_ip_bodybag";
    unsigned int none = 0xffffffff;
    if (GetDecayBehaviour() == 3)
    {
        SetDecayDelay(1000);
    }
    if (!flag)
    {
        if (IsDead() == 0)
        {
            return;
        }
        if (!HasLootableItems() && bodyBagId == none)
        {
            return;
        }
        if (creaturePoolRef != 0)
        {
            return;
        }
    }
    CCArea *area = GetArea();
    if (area != 0)
    {
        ResRef resref(static_cast<const ECBase::ECString &>(s_bodyBagTemplateResRef));
        CCPlaceable *obj;
        if (bodyBagId == none)
        {
            obj = static_cast<CCPlaceable *>(area->CreateObject(10, &resref, &position));
        }
        else
        {
            obj = g_clientExoApp->GetPlaceableById(bodyBagId);
        }
        if (obj != 0)
        {
            AddInteractiveEffect();
            bodyBagId = obj->CGameObject_data.Get();
            obj->lootableObjectId = CGameObject_data.Get();
            obj->SetPosition(&position, false);
            obj->SetOrientation(&orientation);
            obj->UpdateRoom();
            obj->SetIsBodyBag(1);
            obj->ForScript_SetPlot(1);
            obj->SetObjectInteractive(1);
            obj->ForScript_SetLocName(*nameAttribute.GetValueAddress());
        }
    }
}

// FUNCTION: 0x006A9390
void CCCreature::ForScript_InteractWithObject(int a1, bool a2, int a3, int a4, int a5, bool a6, bool a7)
{
    interaction.action = a3;
    interaction.variant = a4;
    interaction.loopCount = a5;
    interaction.repeat = a6;
    if (GetCurrentCommandType() != ScriptConst::COMMAND_TYPE_INTERACT)
    {
        QueueInteractCommand(a1, a2, a7);
    }
}

// FUNCTION: 0x006A93F0
void CCCreature::HandleEmptiedBodyBag(bool param)
{
    RemoveInteractiveEffect();
    SetObjectInteractive(false);
    if (param)
    {
        bodyBagId = 0xffffffff;
    }
    if (CanCorpseDecay())
    {
        SetDecayDelay(0);
    }
}

// FUNCTION: 0x006A9430
void CCCreature::StopMovement(bool setStopping)
{
    MovementController *ctl = &movementController;
    ctl->path->Clear();
    if (setStopping)
    {
        ctl->RequestStop();
    }
    PlaceObstacle();
}

// FUNCTION: 0x006A9460
void CCCreature::RemoveVisualEffects()
{
    SetSelectionVfx(0, 0);
    CCObject::RemoveVisualEffects();
}

// FUNCTION: 0x006A9480
float *CCCreature::UpdateMapIconPosition(float dt)
{
    if (dt >= 0.0f)
    {
        Math::Vector4f pos;
        pos.x = position.x;
        pos.y = position.y;
        pos.z = 0.0f;
        Math::Vector4f diff;
        diff.v = _mm_sub_ps(mapIconPosition.v, pos.v);
        float zero = 0.0f;
        float dist = sqrtf(diff.x * diff.x + diff.y * diff.y + zero * zero);
        if (dist > 10.0f)
        {
            mapIconPosition.v = pos.v;
            return &mapIconPosition.x;
        }
        float speed = 10.0f;
        if (!g_clientExoApp->pausedFlag.Get())
        {
            speed = (dist / 10.0f) * 5.0f + 5.0f;
        }
        float t2 = ((((((speed * dt) / dist) > 0.0f) ? ((speed * dt) / dist) : 0.0f) < 1.0f)
                        ? ((((speed * dt) / dist) > 0.0f) ? ((speed * dt) / dist) : 0.0f)
                        : 1.0f);
        float *r = Vector3::Lerp(&diff.x, &mapIconPosition.x, &pos.x, t2);
        mapIconPosition.v = _mm_load_ps(r);
        return &mapIconPosition.x;
    }
    _ReadWriteBarrier();
    return &position.x;
}

// FUNCTION: 0x006A95D0
int MovementController::GetPathPointCount()
{
    return path->path->waypoints.size();
}

// FUNCTION: 0x006A9600
int CCItem::GetReservationCount()
{
    unsigned int *p = reservations.RawFirst();
    if (p == 0)
        return 0;
    return (reservations.RawLast() - p);
}

// FUNCTION: 0x006A9640
SubActionProgress::SubActionProgress() : progress(0.0f)
{
    interrupted = 0;
    subActionType = 0;
    SetValue(0.0f);
    interrupted = 0;
}

// FUNCTION: 0x006A96C0
CCreatureAttribute::CCreatureAttribute() : base(0.0f), current(0.0f), total(0.0f), modifier(0.0f)
{
    AddNamedMember(L"Base", &base);
    AddNamedMember(L"Current", &current);
    AddNamedMember(L"Total", &total);
    AddNamedMember(L"Modifier", &modifier);
}

// FUNCTION: 0x006A9930
CCreatureAttribute::~CCreatureAttribute()
{
}

// FUNCTION: 0x006A99F0
EffectGUIInfo::EffectGUIInfo() : a58(0u), a68(0.0f), a78(0), a88(false)
{
    RegisterNamedMember(this, L"AbilityID", &a58);
    RegisterNamedMember(this, L"RemainingPercent", &a68);
    RegisterNamedMember(this, L"RemainingTime", &a78);
    RegisterNamedMember(this, L"IsConsideredHostile", &a88);
}

// FUNCTION: 0x006A9C60
EffectGUIInfo::~EffectGUIInfo()
{
}

// FUNCTION: 0x006A9D20
ClassRank::ClassRank() : classId(0u), rank(0u)
{
    AddNamedMember(L"ClassID", &classId);
    AddNamedMember(L"Rank", &rank);
}

// FUNCTION: 0x006A9EA0 ClassRank::~ClassRank
// FUNCTION: 0x006A9F10
PortraitProperties::PortraitProperties() : portraitTint(0.0f)
{
    AddNamedMember(L"PortraitTint", &portraitTint);
    f58 = 0.0f;
    f5c = 0.0f;
    f60 = DAT_00B0F27C;
    f64 = 0.0f;
    f68 = 0.0f;
    portraitTint.Set(0.0f);
    expressionTime = 0.0f;
}

// FUNCTION: 0x006AA360 std::_Uninit_fill_n<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *,unsigned int,SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>,std::allocator<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >

// FUNCTION: 0x006AA440
bool CCCreature::PlaceInPartyFormation(CCCreature *controlled, Math::Vector4f *position)
{
    if (InPartyByte())
    {
        if (!IsControlled())
        {
            unsigned int a = controlled->CGameObject_data.Get();
            unsigned int b = CGameObject_data.Get();
            int slot = GetParty()->GetFollowerSlot(b, a);
            unsigned int c = controlled->CGameObject_data.Get();
            PartyFollow::SlotLocation(c, controlled->position, controlled->orientation, slot, this, GetArea(), position,
                                      1);
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x006AA4D0
void CCCreature::UpdateSoundEmitters(float elapsed)
{
    float heightOffset;
    Math::Vector4f local;
    Math::Vector4f buf;

    CClientExoApp *app = g_clientExoApp;
    local.x = position.x;
    local.y = position.y;
    local.z = position.z;

    GameModeController *gm = app->gameModeController;
    if (gm != 0)
    {
        int mode = gm->GetGameMode();
        if (mode == 4 || mode == 5)
        {
            if (GetAnimation() != 0)
            {
                local.v = GetAnimation()->GetPosition(&buf)->v;
                CCArea *area = GetArea();
                if (area != 0)
                {
                    UpdateSurfaceRow(g_clientExoApp, area, local, surfaceSoundRow);
                    UpdateVegetationSound(&local.x);
                }
            }
        }
    }

    heightOffset = 0.9f;
    if (appearance != 0)
    {
        heightOffset = (float)(GetHeight(false) * 0.5);
    }
    local.z = (volatile float &)local.z + heightOffset;
    soundEmitter.SetPosition(local);

    Math::Vector4f local2;
    local2.x = local.x;
    local2.y = local.y;
    local2.z = local.z;
    AnimBaseWield *wield = static_cast<AnimBaseWield *>(GetAnimation());
    if (wield != 0 && (wield->flags & 2) != 0)
    {
        Graphics::IBaseObject *w = wield->GetWeapon(3);
        if (w != 0)
        {
            Math::Vector4f *pw = &buf.Math::Vector4f::Vector4f(w->GetPlace());
            local2.NormalizedW(&pw->x);
        }
    }
    soundEmitter2.SetPosition(local2);

    float remaining = updateTimer - elapsed;
    updateTimer = remaining;
    if (remaining < 0.0f)
    {
        int r = rand() % 100;
        updateTimer = (float)r * 0.0020000000949949026 + 0.30000001192092896;
        CCArea *area = GetArea();
        if (area != 0)
        {
            if (CGameObject_data.Get() != g_clientExoApp->GetControlledCreatureId())
            {
                ECBase::ECString name;
                area->GetReverbPresetAtPoint(&local.x, &name);
                soundEmitter.SetReverbPresetName(name);
                soundEmitter2.SetReverbPresetName(name);
            }
        }
    }
}

// FUNCTION: 0x006AA7E0
void CCCreature::Play(int animId, float speed, float blend, unsigned char flag)
{
    int oldState = GdaTables::GetAnimState(CCObject::GetPlayingAnimation());
    int newState = GdaTables::GetAnimState(animId);
    CCObject::Play(animId, speed, blend, 1);
    if (flag != 0 || animId == 1)
    {
        syncAlign.SetRate(0.0f);
        syncAlign.StopPartnerRate();
    }
    if (!CCObject::HasAnimation(animId))
    {
        return;
    }
    if (animId == 100 || animId == 110)
    {
        SetCombatTrees(1);
    }
    else if (animId == 101 || animId == 111)
    {
        SetCombatTrees(0);
    }
    if (newState == 1 || newState != oldState)
    {
        MarkPlacementDirty(false);
    }
}

// FUNCTION: 0x006AA890
void CCCreature::SetVisible(bool visible)
{
    if (visible != this->visible)
    {
        CCObject::SetVisible(visible);
        if (!visible)
        {
            this->timeSinceFullUpdate = 0.0f;
            this->modelOnScreen = visible;
        }
        else
        {
            this->timeSinceFullUpdate = -1.0f;
        }
        this->UpdateAILevel();
        UpdateCoarseSelectionActor();
        SetEquippedItemsEffectsActive(visible);
        RefreshControllerInteraction();
        this->movementController.visible = visible;
    }
}

// FUNCTION: 0x006AA8F0
bool CCCreature::FadeOutFinishedAnimation(AnimationEvent *event)
{
    if (event->GetAnimationId() == 0x6d)
    {
        if (!IsInCombat())
        {
            if (!combatData->WeaponsDrawn())
            {
                SetCombatTrees(0);
            }
        }
    }
    return CCObject::FadeOutFinishedAnimation(event);
}

// FUNCTION: 0x006AA940
inline __declspec(noinline) bool CCCreature::PlayMovementSoundInstance(SoundEventInstance *inst,
                                                                       const ECBase::ECString *eventName,
                                                                       FMOD::Event **out)
{
    if (inst == 0)
        return false;
    inst->occludable = 1;
    if (IsControlled())
        inst->occludable = 0;
    bool stopped = inst->Stop(0);
    ECBase::ECString path;
    if (!stopped || !inst->GetEventPath(&path) || path != eventName)
        stopped = inst->Resolve(*eventName, false, false, 0);
    if (stopped)
    {
        inst->SetParameter(L"walk/run", walkRunBlend, false);
        if (inst->Start(0, true))
        {
            *out = inst->GetEvent();
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x006AAAA0
bool CCCreature::BuildFootDownSoundKey(AnimEvent *event, unsigned int *key)
{
    if (!Audio::ShouldPlayMovementSound(this) ||
        (IsControlled() && appearance->GetAppearanceType() == 0xc && walkRunBlend > 0.0f))
    {
        return false;
    }
    int st = movementController.state;
    soundMovementState = (unsigned char)st;
    int found = 0;
    const wchar_t *text = event->value;
    ECBase::ECString s(text);
    if (s.Find(L"|Scuff", 0) != -1)
        found = 1;
    unsigned int *k = key;
    k[0] = 5;
    unsigned int row = GetSurfaceSoundRow();
    k[1] = row;
    char *materialEnd = (char *)this + field950;
    k[2] = materialEnd - (char *)this;
    k[3] = found;
    return true;
}

// FUNCTION: 0x006AABB0
bool CCCreature::OnDeathblowAttackEvent(AnimEvent *event)
{
    int animId = GetDeathblowAttackAnimationId();
    if (animId != 0)
    {
        ResetRootMotion();
        Play(animId, 1.0f, (-1.0f), 0);
        return true;
    }
    return false;
}

// FUNCTION: 0x006AAC00
bool CCCreature::OnEquipAnimationEvent(AnimEvent *event)
{
    HandleEquipAnimationEvent(event->type);
    return true;
}

// FUNCTION: 0x006AAC20
bool CCCreature::OnDecapitateEvent(AnimEvent *event)
{
    appearance->decapitated = 1;
    CAppearance *ap = appearance;
    AnimBase *model = GetAnimation();
    CAppearance::UpdateHeadPartVisibility(ap, model);
    return true;
}

// FUNCTION: 0x006AAC50
void CCCreature::UpdateSelectionRing(bool param_1)
{
    GameMode *mode = g_clientExoApp->gameModeController->currentModeObject;
    if (!(unsigned char)mode->ShouldShowSelectionRings())
    {
        SetSelectionVfx(0, false);
        return;
    }
    int zero = 0;
    int value = zero;
    CCParty *party = g_clientExoApp->GetParty();
    unsigned char inParty = isInParty.Get();
    unsigned char sel;
    if (inParty != 0 && party->IsSelected(CGameObject_data.Get()) != false)
        sel = 1;
    else
        sel = 0;
    bool hostile = isHostile.Get();
    if (IsDead() != 1)
    {
        unsigned char active = (unsigned char)IsActive();
        if (active != 0 && deactivationPending == 0)
        {
            if (inParty)
            {
                value = (sel != 0) + 0x7535;
            }
            else
            {
                unsigned char bVar1 = 0;
                CClientExoApp *app = g_clientExoApp;
                CCCreature *cid = app->GetCreatureById(ControlledCreatureId(party));
                if (cid != 0)
                {
                    if (cid->stats.Get() != 0)
                    {
                        CCCreatureStats *st = cid->stats.Get();
                        if (st->HasAbility(0x15, 0))
                            bVar1 = 1;
                    }
                }
                if (seenByParty == 0 || interactive == 0)
                {
                    value = 0;
                }
                else if (hostile)
                {
                    if (cursorTargeted)
                        value = (bVar1 ? 14 : 0) + 0x753c;
                    else
                        value = (bVar1 ? 14 : 0) + 0x753b;
                }
                else if (inCombatAttribute.Get())
                    value = 0x7532;
            }
        }
        else
            value = zero;
    }
    else
        value = zero;
    SetSelectionVfx(value, param_1);
}

// FUNCTION: 0x006AAE00
void CCCreature::SetCursorTargeted(bool targeted)
{
    cursorTargeted = targeted;
    UpdateSelectionRing(0);
}

// FUNCTION: 0x006AAE20
bool CCCreature::PlayMissEvadeReaction(AnimEvent *event, AttackRecord *handRecord)
{
    CCCreature *self = this;
    if (event == 0 || handRecord == 0 || handRecord->result == 0)
        return false;
    if (handRecord->result == 3)
    {
        CCCreature *c = g_clientExoApp->GetCreatureById(handRecord->targetId);
        if (c != 0 && c->HasAnimation(0xb5))
        {
            int cmd = c->GetCurrentCommandType();
            unsigned int conj = c->ForScript_IsConjuring();
            bool doReach = false;
            if (cmd == ScriptConst::COMMAND_TYPE_INVALID)
            {
                if (commandQueue.GetSize() == 0)
                    doReach = true;
            }
            else if (cmd == 1 && conj == 1)
            {
                CCCombatData *data = c->combatData;
                unsigned int target = data->attackTargetId;
                if (target == CGameObject_data.Get() && !c->HasRangedWeapon())
                {
                    int mainType = c->GetMainHandAttackRecord()->result;
                    int offType = c->GetOffHandAttackRecord()->result;
                    bool a = (mainType == 3 || mainType == 0);
                    bool b = (offType == 3 || offType == 0);
                    if (a && b)
                        doReach = true;
                }
            }
            if (doReach)
            {
                bool reach = true;
                if (!self->InStrikingReach(c))
                    reach = false;
                Math::Vector4f d;
                d.v = _mm_sub_ps(position.v, c->position.v);
                Math::Vector4f n;
                Vector3::Normalized(&n, &d);
                float angle = Vector3::AngleBetween(&c->orientation, &n);
                if (!(angle > 30.0) && reach)
                {
                    int cid = 0xb5;
                    if (rand() % 2 == 0)
                        cid = 0xb0;
                    CommandParameterBlock block;
                    block.animationId = cid;
                    block.playFlag = 1;
                    c->QueuePlayAnimation(&block, 1, 0, 2);
                }
            }
        }
    }
    return true;
}

// FUNCTION: 0x006AB040
void CCCreature::OnAttackImpactReactionEvent(AnimEvent *event)
{
    bool useMain = true;
    if (event != 0)
    {
        ECBase::ECString name(event->value);
        if (name.Find(L"Left", 0) != -1)
            useMain = false;
    }
    AttackRecord *handRecord;
    if (useMain)
        handRecord = GetMainHandAttackRecord();
    else
        handRecord = GetOffHandAttackRecord();
    PlayMissEvadeReaction(event, handRecord);
}

// FUNCTION: 0x006AB100
bool CCCreature::HasLootableBodyBag()
{
    if (!IsDead())
        return false;

    unsigned int id = bodyBagId;
    CClientExoApp *app = g_clientExoApp;
    CCPlaceable *bag = app->GetPlaceableById(id);
    if (bag == 0)
    {
        return false;
    }
    if (!bag->GetAction(0))
    {
        _ReadWriteBarrier();
        return false;
    }
    if (!HasLootableItems())
    {
        if (bag->IsInventoryEmpty())
            return false;
    }
    return true;
}

// FUNCTION: 0x006AB170
void __cdecl ApplyTattooTintParameters(AnimBase *model, const ECBase::ECString *part, TintBlock *tintBlock)
{
    static ECBase::ECString s_tattooParametersParamName(L"mml_vTattooParameters");

    Graphics::IBaseObject *obj = model->modelLods->currentModel;
    Graphics::IRenderableNode *node = obj->FindRenderableNodeByName(part);
    if (node != 0)
    {
        ECBase::ECDynArray<Math::VectorUA4f> *arr = node->GetMaterialInstance()
                ->GetVector4ArrayParameter(&s_tattooParametersParamName);
        if (arr != 0 && arr->RawFirst() != 0)
        {
            unsigned int n = arr->RawLast() - arr->RawFirst();
            if (n > 1)
            {
                arr->At(1)->Math::VectorUA4f::VectorUA4f(&tintBlock->Colour(3));
            }
            if (n > 2)
            {
                arr->At(2)->Math::VectorUA4f::VectorUA4f(&tintBlock->Colour(4));
            }
            if (n > 3)
            {
                arr->At(3)->Math::VectorUA4f::VectorUA4f(&tintBlock->Colour(5));
            }
            if (n > 4)
            {
                arr->At(4)->Math::VectorUA4f::VectorUA4f(&tintBlock->Colour(2));
            }
        }
    }
}

// Same-unit static helper (0x006AB2A0): VC8 passes dst in esi and tintBlock on
// the stack.
// FUNCTION: 0x006AB2A0 CopyTintBlockToTintMaskColors
static __declspec(noinline) void CopyTintBlockToTintMaskColors(ECBase::ECDynArray<Math::VectorUA4f> *dst,
                                                               TintBlock *tintBlock)
{
    if (dst->RawFirst() != 0)
    {
        unsigned int n = dst->InlineSize();
        if (n > 0)
        {
            float w = tintBlock->Colour(0).w;
            (*dst)[0].w = w;
        }
        if (n > 1)
        {
            float w = tintBlock->Colour(1).w;
            (*dst)[1].w = w;
        }
        if (n > 8)
        {
            Math::VectorUA4f &target = (*dst)[8];
            target.Math::VectorUA4f::VectorUA4f(&tintBlock->Colour(2));
        }
        if (n > 9)
        {
            Math::VectorUA4f &target = (*dst)[9];
            target.Math::VectorUA4f::VectorUA4f(&tintBlock->Colour(6));
        }
    }
}

// FUNCTION: 0x006AB380
bool CCCreature::HandleMessage(const SwitchWeaponSetMessage &message)
{
    int type = GetCurrentCommandType();
    if (type == ScriptConst::COMMAND_TYPE_ATTACK || type == ScriptConst::COMMAND_TYPE_USE_ABILITY)
    {
        ForScript_ClearAllCommands(1, 0);
    }
    ForScript_SwitchWeaponSet(-1);
    CCCreatureStats *s = stats.Get();
    s->UpdateQuickbarUsable();
    return true;
}

// FUNCTION: 0x006AB3C0
bool CCCreature::HandleMessage(const SwitchWeaponSetNowMessage &)
{
    SwitchWeaponSetMessage msg;
    return HandleMessage(msg);
}

// FUNCTION: 0x006AB440
SubActionProgress *CCCreature::GetOrCreateSubActionProgress()
{
    if (subActionProgress == 0)
    {
        subActionProgress = new SubActionProgress();
    }
    return subActionProgress;
}

// FUNCTION: 0x006AB4B0
int CCCreature::GetHealth()
{
    if (stats.Get() != 0)
    {
        CreatureProperties *props = &stats.Get()->properties;
        float value;
        if (7 < props->size() && (*props)[7] != 0)
            value = (*props->GetProperty(ScriptConst::PROPERTY_DEPLETABLE_HEALTH))->GetCurrent();
        else
            value = 0.0f;
        return (int)value;
    }
    return 0;
}

// FUNCTION: 0x006AB530
int CCCreature::GetMaxHealth()
{
    if (stats.Get() != 0)
    {
        CreatureProperties *props = &stats.Get()->properties;
        float value;
        if (7 < props->size() && (*props)[7] != 0)
            value = (*props->GetProperty(ScriptConst::PROPERTY_DEPLETABLE_HEALTH))->GetTotal();
        else
            value = 0.0f;
        return (int)value;
    }
    return 0;
}

// FUNCTION: 0x006AB5B0
void CCCreature::SetMaxHealth(int value)
{
    if (stats.Get() != 0)
    {
        float fv = (float)value;
        CreatureProperties *props = &(*stats.GetValueAddress())->properties;
        if (props->size() > 7 && (*props)[7] != 0)
        {
            CreatureProperty **pp = props->GetProperty(ScriptConst::PROPERTY_DEPLETABLE_HEALTH);
            CreatureProperty *o = *pp;
            o->SetCurrent(fv);
        }
        props->dirty = 1;
    }
}

// FUNCTION: 0x006AB620
void CCCreature::UpdateThreatTable()
{
    if (combatData->combatState != 0)
    {
        float factor = CreatureProperties_GetFloat(&stats.Get()->properties, 0x28);
        float t = (float)((float)(unsigned int)objectTimer->deltaMilliseconds * 0.0010000000474974513);
        float amount = t * factor;
        combatData->threatTable.UpdateAndSort(amount, &position);
    }
}

// FUNCTION: 0x006AB6E0
void CCCreature::UpdateIdleTwitch()
{
    if (IsInCombat() || GetPlayingAnimation() != 1)
        return;

    int command = GetCurrentCommandType();
    CDataArrays *commandData = 0;
    unsigned memberId = -1;
    if (command != ScriptConst::COMMAND_TYPE_INVALID)
        return;

    int level = aiLevel;
    if (level < 2)
    {
        if (!GetParty())
            return;
        if (!GetParty()->FindMemberWithinRange2D(&position, 2500.0f, &memberId))
            return;
    }

    int *countdown = &idleTwitchCountdown;
    int delta = objectTimer->deltaMilliseconds;
    *countdown -= delta;
    if (*countdown > 0)
        return;

    bool canTwitch = !stats.Get()->HasActiveBlendTreeAbility();
    if (canTwitch && !RecheckWeaponsDrawn(false, false) && !combatData->WeaponsDrawn())
    {
        bool cs = movementController.combatSpeed;
        if (cs)
        {
            commandData = new CDataArrays();
            commandData->SetInteger(0, 0x6f);
            commandData->SetFlag(3, true);
            QueueNewCommand(ScriptConst::COMMAND_TYPE_PLAY_ANIMATION, commandData, 0, 0, 0, 0, 0);
        }

        int animation = PickPauseTwitchAnimation();
        if (animation)
        {
            CDataArrays *twitch = new CDataArrays();
            twitch->SetInteger(0, animation);
            twitch->SetInteger(5, 400);
            twitch->SetInteger(2, -1);
            twitch->SetFlag(4, true);
            twitch->SetFlag(7, true);
            QueueNewCommand(ScriptConst::COMMAND_TYPE_PLAY_ANIMATION, twitch, 0, 0, 0, 0, 0);

            LookAt *look = GetLookAt();
            if (look)
                look->Disable();
        }
    }
    ResetTwitchCountdown(0);
}

// FUNCTION: 0x006AB900
void CCCreature::ResetPooledCreature()
{
    if (creaturePoolRef.ptr != 0 && !creaturePoolRef.GetAvailable())
    {
        CCCreatureStats *s = stats.Get();
        if (s != 0)
        {
            CreatureProperties *props = &s->properties;
            float v = CreatureProperties_GetFloat(props, 7);
            s->SetCurrent(7, v, 1);
            v = CreatureProperties_GetFloat(props, 8);
            s->SetCurrent(8, v, 1);
        }

        CCArea *area = GetArea();
        if (area != 0)
        {
            area->RemoveObjectFromTeam(this, teamId);
            teamId = originalTeamId;
            area->AddObjectToTeam(this, originalTeamId);
        }
        Play(1, 1.0f, (-1.0f), 1);
    }
}

// FUNCTION: 0x006ABA40
void CCCreature::EnterCombat()
{
    static int s_weaponDrawDelayMinMs = 0;
    static int s_weaponDrawDelayMaxMs = 100;
    if (ForScript_IsHumanoid())
    {
        if (!combatData->WeaponsDrawn())
        {
            if (GetCurrentCommandType() == ScriptConst::COMMAND_TYPE_INVALID)
            {
                int minMs = s_weaponDrawDelayMinMs;
                int delay = (minMs <= 0 ? 0 : -1) & minMs;
                int span = s_weaponDrawDelayMaxMs - minMs;
                if (span > 0)
                    delay += rand() % span;
                CDataArrays *arr = new CDataArrays();
                arr->SetInteger(0, 1);
                arr->SetInteger(1, delay);
                QueueNewCommand(0x27, arr, 0, 0, 0, 0, 0);
            }
            else if (movementController.state != 0)
            {
                if (!(unsigned char)IsAnimationActive(100))
                {
                    if (!(unsigned char)IsAnimationActive(0x6d))
                        PlayOverlayAnimation(0x6c, 0, 3.0f);
                }
            }
        }
    }
    else
    {
        if (GetCurrentCommandType() == ScriptConst::COMMAND_TYPE_INVALID)
        {
            CDataArrays *arr = new CDataArrays();
            arr->SetInteger(0, 100);
            arr->SetInteger(3, 1);
            QueueNewCommand(ScriptConst::COMMAND_TYPE_PLAY_ANIMATION, arr, 1, 1, 0, -1, 1);
            return;
        }
    }
    SetCombatTrees(1);
}

// FUNCTION: 0x006ABBF0
void CCCreature::LeaveCombat()
{
    static int s_weaponSheatheDelayMinMs = 1000;
    static int s_weaponSheatheDelayMaxMs = 3000;

    combatData->attackTargetId = -1;
    bool humanoid = ForScript_IsHumanoid();
    if (humanoid)
    {
        CCCombatData *cd = combatData;
        unsigned char flag = cd->templateWeaponsDrawn;
        _ReadWriteBarrier();
        if (flag)
            return;
        if (cd->WeaponsDrawn() == 1)
        {
            if (movementController.state != 0)
            {
                if (!(unsigned char)IsAnimationActive(0x65))
                {
                    if (!(unsigned char)IsAnimationActive(0x6c))
                    {
                        PlayOverlayAnimation(0x6d, 0, 3.0f);
                        return;
                    }
                }
                return;
            }
            else
            {
                int minMs = s_weaponSheatheDelayMinMs;
                int delay = ((minMs <= 0) - 1) & minMs;
                int range = s_weaponSheatheDelayMaxMs - minMs;
                if (range > 0)
                    delay += rand() % range;
                CDataArrays *arr = new CDataArrays();
                arr->SetInteger(0, 0);
                arr->SetInteger(1, delay);
                QueueNewCommand(0x27, arr, 0, 0, 0, 0, 0);
                return;
            }
        }
    }
    else
    {
        if (GetCurrentCommandType() == ScriptConst::COMMAND_TYPE_INVALID)
        {
            CDataArrays *arr = new CDataArrays();
            arr->SetInteger(0, 0x65);
            arr->SetInteger(3, 1);
            QueueNewCommand(ScriptConst::COMMAND_TYPE_PLAY_ANIMATION, arr, 1, 1, 0, -1, 1);
            return;
        }
    }
    SetCombatTrees(0);
}

// FUNCTION: 0x006ABDC0
int CCCreature::Load(CResGFF *templateReader, unsigned int *arg2, Gff4::BlockRef *saveStruct, bool async)
{
    bool savedAllowed = modelBuildAllowed;
    modelBuildAllowed = false;
    ResRef templateRes;
    int result = 0;
    loading = saveStruct->block != 0;
    int success;
    if (saveStruct->block != 0)
    {
        InventoryFlagsGuard guard(2);
        void *defaultString = 0;
        templateRes
            .CopyLowered(
                CResRef(saveStruct->GetStringById(3, *reinterpret_cast<const ECBase::ECString *>(&defaultString))));
        result = 1;
        if (LoadTemplate(&templateRes, true, 0) == 0 || LoadFromStruct(saveStruct) == 0)
            result = 0;
    }
    else if (templateReader != 0)
    {
        templateRes
            .CopyLowered(
                templateReader->ReadFieldCResRef(arg2, "TemplateResRef", &success, ResRef("")));
        if (success == 1 && templateRes.IsNotEqualNoCase("") != 0)
        {
            result = LoadTemplate(&templateRes, false, 0);
            if (result != 0)
            {
                if (CResRef(templateReader->ref68).IsNotEqual(&templateRes) != 0)
                    result = ReadFields(templateReader, arg2, 2);
            }
        }
    }
    ResRef dialogRes = templateReader->ReadFieldCResRef(arg2, "DialogResRef", &success, ResRef(""));
    CResRef &dialog = dialogRes;
    if (success != 0)
    {
        resRef.CopyLowered(dialog);
        dialogNotEmpty = dialog.IsNotEmpty() != 0;
    }
    modelBuildAllowed = savedAllowed;
    loading = 0;
    if (result != 0)
        OnCreated(async);
    LoadEquipmentLayout();
    return result;
}

// FUNCTION: 0x006AC0A0
bool CCCreature::PushAside(CCCreature *other, const Math::Vector4f *dir)
{
    if (other == 0)
        return false;
    if (!other->CanBePushedAside())
        return false;

    Math::Vector4f diff, n2, target, n3;
    {
        Math::Vector4f n1;
        __m128 dirv = dir->v;
        diff.v = _mm_sub_ps(other->position.v, dirv);
        Vector3::Normalized(&n1, &diff);
        diff.v = _mm_sub_ps(other->position.v, position.v);
        Vector3::Normalized(&n2, &diff);
        n2.v = _mm_add_ps(n1.v, n2.v);
    }
    double ps1 = PersonalSpace();
    float radius = (float)(other->PersonalSpace() + ps1);
    Math::Vector4f *nn = Vector3::Normalized(&n3, &n2);
    Math::Vector4f prod;
    prod.x = nn->x * radius;
    prod.y = nn->y * radius;
    prod.z = nn->z * radius;
    diff.x = 0.0f;
    diff.y = 0.0f;
    diff.z = 0.0f;
    target.v = _mm_add_ps(prod.v, dir->v);

    CCArea *area = Area();
    if (area != 0)
    {
        int ok = area->GetSafeLocation(&target, (float)(other->PersonalSpace() * 5.0), other->Movement(), 0, &diff,
                                       true, 0, 0.0f);
        if (ok != 0)
        {
            other->QueueMoveToLocation(&diff, 1, 0.0f, 0, 0, 1, 0, 1, 2, 1, 0);
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x006AC230
bool CCCreature::IsPerceivingHostiles()
{
    bool found = false;
    DefaultSet<unsigned long>::Iterator it;
    int otherId = perceivedIds.Begin(it);
    while (it.second)
    {
        if (IsHostileTo(otherId) == 1)
        {
            found = true;
            break;
        }
        otherId = perceivedIds.Next(it);
    }
    return found;
}

// FUNCTION: 0x006AC2A0
void CCCreature::CreateMeleeRings()
{
    static const unsigned int s_ringTableIds[9] = {125, 126, 127, 128, 129, 130, 131, 132, 133};
    static float s_meleeRingOffsetLimit = 0.5f;
    CCCreature *self = this;
    unsigned int i;
    MeleeRings *rings = &meleeRings;
    rings->Destroy();
    unsigned int appearanceType = appearance->appearanceType;
    float lo;
    float fc = PersonalSpace();
    float f10 = 0.0f;
    float f14 = 0.0f;
    float ringOffset = 0.0f;
    unsigned char updateAlways = 0;
    g_rules->GetFloat(2, appearanceType, 0x6b668b36, &f10);
    g_rules->GetFloat(2, appearanceType, 0x126d9f8a, &f14);
    g_rules->GetFloat(2, appearanceType, 0xed58b0c9, &ringOffset);
    g_rules->GetBool(2, appearanceType, 0x7acd13ee, &updateAlways);

    lo = -s_meleeRingOffsetLimit;
    double old = ringOffset;
    if (lo < old)
        ringOffset = old;
    else
        ringOffset = lo;
    ringOffset = ringOffset < s_meleeRingOffsetLimit ? (lo < old ? old : lo) : s_meleeRingOffsetLimit;
    ringOffset = (volatile float &)ringOffset * 0.6000000238418579; // 0x00B0F500 CCCreature::s_bodyRadiusScale
    i = 0;

    MeleeRing *r = rings->At(0);
    r->radius = fc + 1.2000000476837158;
    r->countIndex = 0;
    r->BuildPlaces();
    r->SetDisabledArc(f10, f14);
    r->offset = ringOffset;
    r->updateAlways = updateAlways;

    do
    {
        GdaStore *store = g_rules->gdaStore;
        C2DASource *t = store->FindTable(s_ringTableIds[i]);
        if (t != 0)
        {
            int crust = 0;
            if (!t->GetIntByRowId(appearanceType, 0xcc54d0c, &crust))
            {
                break;
            }
            t->GetFloatByRowId(appearanceType, 0xae283c02, &fc);
            t->GetFloatByRowId(appearanceType, 0x6b668b36, &f10);
            t->GetFloatByRowId(appearanceType, 0x126d9f8a, &f14);
            t->GetBoolByRowId(appearanceType, 0x7acd13ee, &updateAlways);
            r = rings->At(i + 1);
            r->radius = fc + 1.2000000476837158;
            r->countIndex = 0;
            r->BuildPlaces();
            r->SetDisabledArc(f10, f14);
            r->updateAlways = updateAlways;
            r->crustId = crust;
        }
        i = i + 1;
    } while (i < 9);

    for (unsigned int j = 0; j < rings->rings.InlineSize(); ++j)
    {
        self->UpdateMeleeRingCentre((int)j);
    }
}

template <class T> static __forceinline typename std::list<T>::size_type CallListSize(const std::list<T> *v)
{
    __pragma(inline_depth(0)) typename std::list<T>::size_type n = v->size();
    __pragma(inline_depth(255)) return n;
}

// FUNCTION: 0x006AC510
void CCCreature::RefreshMeleeRing(unsigned int index)
{
    if (!visible)
    {
        for (unsigned i = 0; i < meleeRings.rings.size(); ++i)
            UpdateMeleeRingCentre(i);
    }
    unsigned firstIndex = index;
    MeleeRing *ring = meleeRings.At(firstIndex);
    bool refresh = CallListSize(&ring->claimants) > 0 || static_cast<MeleeRing *volatile &>(ring)->updateAlways;
    if (refresh)
    {
        float facing = Vector3::SignedAngleBetween(&orientation, Vector3::UnitY());
        meleeRings.At(firstIndex)->MarkDisabledArc(facing);
        FixedArray<MeleeRing::Place *> &places = meleeRings.At(firstIndex)->places;
        unsigned count = places.Size();
        struct PerceivedBody
        {
            DefaultSet<unsigned long>::Iterator it;
            Vector4f position;
        };
        struct RingEndpoints
        {
            Vector4f high;
            Vector4f low;
        } endpoints;
        Vector4f &low = endpoints.low;
        {
            MeleeRing *current = meleeRings.At(index);
            struct
            {
                Vector4f centre, secondCorner, firstCorner;
            } geometry;
            Vector4f &centre = geometry.centre;
            centre.x = current->centre.x;
            centre.y = current->centre.y;
            centre.z = current->centre.z;
            Pathfinding::World *world = g_clientExoApp->pathfindingWorld;
            float radius = meleeRings.At(index)->radius;
            Vector4f &high = endpoints.high;
            Vector4f &firstCorner = geometry.firstCorner;
            Vector4f &secondCorner = geometry.secondCorner;
            int area = areaId;
            if (!world->CircleClear(area, &centre, radius, false, false))
            {
                low.x = 0;
                low.y = 0;
                low.z = 0;
                high.x = 0;
                high.y = 0;
                high.z = 0;
                for (unsigned i = 0; i < count; ++i)
                {
                    if (!RingElement(places, i)->disabled)
                    {
                        unsigned corner = RingElement(places, i)->lowCorner;
                        current = meleeRings.At(index);
                        RingElement(current->corners, corner)->Add(&firstCorner, &current->centre);
                        corner = StoreCornerAndGetPlace<true>(places, i, low, firstCorner)->highCorner;
                        current = meleeRings.At(index);
                        RingElement(current->corners, corner)->Add(&secondCorner, &current->centre);
                        FixedArray<MeleeRing::Place *> *__restrict placesPtr = &places;
                        bool oob = i >= placesPtr->count;
                        int triangleArea = areaId;
                        high.v = secondCorner.v;
                        MeleeRing::Place *&place =
                            oob ? FixedArray<MeleeRing::Place *>::s_default : placesPtr->Data()[i];
                        place->nearOnly = !world->TriangleClear(triangleArea, &centre, &low, &high);
                    }
                }
            }
            else
            {
                meleeRings.At(index)->ClearNearOnly();
            }
            high.x = 0;
            high.y = 0;
            high.z = 0;
            low.x = 0;
            low.y = 0;
            low.z = 0;
            for (unsigned i = 0; i < count; ++i)
            {
                if (!RingElement(places, i)->disabled && !RingElement(places, i)->nearOnly)
                {
                    high.v = meleeRings.At(index)->PlaceMiddle(&firstCorner, &RingElement(places, i)->lowCorner)->v;
                    int heightArea = areaId;
                    high.z = world->GetCellHeight(heightArea, &high.x);
                    secondCorner.v = _mm_sub_ps(high.v, centre.v);
                    Vector4f normalized;
                    low.v = Vector3::Normalized(&normalized, &secondCorner)->v;
                    if (fabsf(Vector3::Elevation(&low)) > 60.0)
                        RingElement(places, i)->nearOnly = true;
                }
            }
        }
        // The triangle endpoints have gone out of use. Perception reuses both vector slots.
        PerceivedBody &body = *new (&endpoints) PerceivedBody;
        int id = perceivedIds.Begin(body.it);
        body.position.x = 0;
        body.position.y = 0;
        body.position.z = 0;
        while (body.it.second == true && id != CGameObject_data.Get())
        {
            CCCreature *other = g_clientExoApp->GetCreatureById(id);
            if (other)
            {
                body.position.v = other->position.v;
                float space = other->PersonalSpace();
                meleeRings.At(index)->MarkPerceivedBody(id, body.position, space);
            }
            id = perceivedIds.Next(body.it);
        }
        body.~PerceivedBody();
    }
    else
    {
        meleeRings.At(firstIndex)->Clear();
    }
}

// FUNCTION: 0x006AC9A0
void CCCreature::ForScript_AddItemProperty(CCItem *item, int propertyId, int power)
{
    if (item->AddProperty(propertyId, power, -1, -1) == true)
    {
        int count = item->properties.GetValueAddress()->InlineSize();
        item->ApplyProperty(this, item, count - 1);
    }
}

// FUNCTION: 0x006ACA10
void CCCreature::UpdateCanLevelUp()
{
    float v9 = CreatureProperties_GetFloat(&stats.Get()->properties, 0x22);
    float v10 = CreatureProperties_GetFloat(&stats.Get()->properties, 0x23);
    float partial = v10 + v9;
    float v11 = CreatureProperties_GetFloat(&stats.Get()->properties, 0x24);
    float sum = v11 + partial;
    bool flag;
    flag = sum > 0.0f;
    if (canLevelUp.Get() != flag)
    {
        unsigned int id = CGameObject_data.Get();
        if (g_clientExoApp->GetParty()->IsInParty(id) != 0)
        {
            unsigned int id2 = CGameObject_data.Get();
            CCParty *party = g_clientExoApp->GetParty();
            party->notifications.SetLevelUp(id2, flag);
        }
        else
        {
            unsigned int id2 = CGameObject_data.Get();
            CCParty *party = g_clientExoApp->GetParty();
            party->notifications.SetLevelUp(id2, false);
        }
        canLevelUp.Set(flag);
    }
}

// FUNCTION: 0x006ACBC0
bool CCCreature::CanLevelUp()
{
    // Local struct/unions pin VC8's stack-slot reuse between the unspent-points
    // floats (properties 0x22..0x24, 0x26) and the specialization-table ints so
    // the 0x34-byte frame and EH handler match the exe byte-for-byte.
    struct LevelUpScratch
    {
        char pad0[3];
        bool hasUnlockableSpec;
        union {
            float statValue;
            int specClassRow;
        } slotA;
        char pad1[3];
        bool hasUnspentPoints;
        union {
            float unspentPoints;
            int specAbilityId;
        } slotB;
        SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> *statsAttr;
    } scratch;
    scratch.hasUnlockableSpec = false;
    SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> *statsAttr = &stats;
    scratch.statsAttr = statsAttr;
    scratch.slotA.statValue = ReadStatValue(statsAttr, 0x22);
    scratch.slotB.unspentPoints = ReadStatValue(statsAttr, 0x23);
    scratch.slotB.unspentPoints = scratch.slotB.unspentPoints + scratch.slotA.statValue;
    scratch.slotA.statValue = ReadStatValue(statsAttr, 0x24);
    scratch.hasUnspentPoints = true;
    scratch.slotB.unspentPoints = (volatile float &)scratch.slotA.statValue + scratch.slotB.unspentPoints;
    if (!(scratch.slotB.unspentPoints > 0.0f))
        scratch.hasUnspentPoints = false;
    scratch.slotA.statValue = ReadStatValue(statsAttr, 0x26);
    if (scratch.slotA.statValue > 0.0f)
    {
        C2DASource *__restrict table = g_rules->gdaStore->FindTable(3);
        if (table != 0)
        {
            int cls = statsAttr->Get()->GetClass();
            int rows = table->vf14();
            for (int i = 0; i < rows; ++i)
            {
                scratch.slotA.specClassRow = 0;
                bool ok = table->GetIntByRowIndex(i, 0x37760e31, &scratch.slotA.specClassRow);
                if (ok && scratch.slotA.specClassRow != 0 && scratch.slotA.specClassRow == cls)
                {
                    ECBase::ECString name;
                    if (table->GetIntByRowIndex(i, 0x4d8c23ab, &scratch.slotB.specAbilityId))
                    {
                        CCCreatureStats *s = scratch.statsAttr->Get();
                        if (!s->HasAbility((unsigned int)scratch.slotB.specAbilityId, 0))
                        {
                            if (table->GetStringByRowIndex(i, 0x1e6721d3, &name))
                            {
                                if (EclipseGame::Get()->GetOnlineFeatures()->HasAchievementByName(name))
                                {
                                    scratch.hasUnlockableSpec = true;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (!scratch.hasUnspentPoints && !scratch.hasUnlockableSpec)
        return false;
    return true;
}

// FUNCTION: 0x006ACEB0
bool CCCreature::MeetsItemRequirement(CCItem *item, int index)
{
    bool result = false;
    if (item != 0)
    {
        float local = 0.0f;
        int prop = 0;
        item->GetRequirement(index, &prop, &local, this);
        CCCreatureStats *s = stats.Get();
        float total = s->properties.GetTotal(prop);
        result = !(GetParty() != 0 && GetParty()->IsInPartyPool(CGameObject_data.Get())) || (total < Math::EPSILON) ||
                 (local <= total);
    }
    return result;
}

// FUNCTION: 0x006ACF60
bool CCCreature::MeetsItemPropertyCondition(CCItem *item, unsigned int propertyIndex)
{
    CCItem *obj = item;
    C2DASource *table = g_rules->gdaStore->FindTable(0x6b);
    if (table != 0)
    {
        ECBase::ECDynArray<SmartData::Attribute<int> > *props = obj->properties.GetValueAddress();
        if (props->RawFirst() != 0)
        {
            unsigned int count = (unsigned int)(props->RawLast() - props->RawFirst());
            if (propertyIndex < count)
            {
                itemConditionResult = 0;
                ECBase::ECString script;
                table->GetStringByRowId(props->At(propertyIndex)->Get(),
                                        0x75784cde, &script);
                unsigned int id = CGameObject_data.Get();
                CScriptEvent *ev = new CScriptEvent();
                ev->type = ScriptConst::EVENT_TYPE_ITEM_ONTEST_USABLE;
                ev->creator = id;
                ev->SetObject(0, obj->CGameObject_data.Get());
                ev->SetObject(1, id);
                ev->SetInteger(0, props->At(propertyIndex)->Get());
                DeliverNamedEvent(this, ev, script.c_str());
                return itemConditionResult == 1;
            }
        }
    }
    return false;
}

// FUNCTION: 0x006AD130
void CCCreature::ForScript_Engine_SetImmortal(int value)
{
    immortal = value;
    float f = value ? 1.0f : 0.0f;
    CreatureProperties *props = &stats.Get()->properties;
    if (props->size() > 7)
    {
        if ((*props)[7] != 0)
        {
            CreatureProperty **h = props->GetProperty(ScriptConst::PROPERTY_DEPLETABLE_HEALTH);
            (*h)->SetMinimumCurrent(f);
        }
    }
    props->dirty = 1;
}

// FUNCTION: 0x006AD1A0
void CCCreature::ForScript_SetPlot(unsigned char p)
{
    plot = p;
    int value = p;
    CreatureProperties *props = &stats.Get()->properties;
    if (props->size() > 7)
    {
        if ((*props)[7] != 0)
        {
            CreatureProperty **h = props->GetProperty(ScriptConst::PROPERTY_DEPLETABLE_HEALTH);
            (*h)->SetRegenerationParameter(2, value);
        }
    }
}

// FUNCTION: 0x006AD200
bool CCCreature::CanGlow()
{
    if (!CCObject::CanGlow())
    {
        return false;
    }
    if (IsDead() == 1)
    {
        return HasLootableBodyBag();
    }
    if (IsControlled())
    {
        return true;
    }
    if (isHostile.Get())
    {
        return true;
    }
    if (isInParty.Get())
    {
        return true;
    }
    if (isHostile.Get() || isInParty.Get())
    {
        return false;
    }
    if (g_clientExoApp->GetGameMode() == 1 && combatData->combatState == 0)
    {
        return false;
    }
    return true;
}

// FUNCTION: 0x006AD2A0
EffectGUIInfo *__cdecl FindInListByAttribute0x58(int id, ECBase::ECDynArray<EffectGUIInfo *> *list)
{
    for (unsigned i = 0; i < list->size(); ++i)
    {
        if ((*list)[i]->a58.Get() == id)
            return (*list)[i];
    }
    return 0;
}

// FUNCTION: 0x006AD400 ECBase::ECList<Command *>::GetPrev

// FUNCTION: 0x006AD480 DefaultSet<unsigned long>::Begin

// FUNCTION: 0x006AD4D0 DefaultSet<unsigned long>::Next

// FUNCTION: 0x006AD530
unsigned short Gff4::BlockRef::GetUInt16(int fieldId, const unsigned short &defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = view.FindFieldById(fieldId);
    if (field != 0)
    {
        return block->ReadUInt16Checked(blockOffset + GetFieldOffset(field),
                                        Gff4::TypeWord(static_cast<int>(field->typeWord)));
    }
    return defaultValue;
}

// FUNCTION: 0x006AD7D0 std::_Remove_copy<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *,std::_Vector_iterator<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>,std::allocator<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >,SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >

// FUNCTION: 0x006AD870 std::_Copy_opt<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *,SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *,std::forward_iterator_tag>

// FUNCTION: 0x006AD8B0 std::_Copy_backward_opt<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *,SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *,std::forward_iterator_tag>

// FUNCTION: 0x006AD8F0
void CCCreature::UpdateMovementSoundState(float dt)
{
    UpdateSoundEmitters(dt);
    int state = movementController.state;
    soundMovementState = (unsigned char)state;
    switch ((unsigned char)state)
    {
    case 1:
    case 4: {
        dt = walkRunBlend - dt;
        walkRunBlend = dt;
        if (dt < 0.0f)
            walkRunBlend = 0.0f;
        return;
    }
    case 0:
    case 3:
        walkRunBlend = 0.0f;
        return;
    case 2: {
        // Keep the elapsed value in x87 before reading the current level.
        double delta = *(volatile float *)&dt;
        _ReadBarrier();
        dt = (float)(delta + walkRunBlend);
        walkRunBlend = dt;
        if (dt > 1.0f)
            walkRunBlend = 1.0f;
        return;
    }
    default:
        return;
    }
}

// FUNCTION: 0x006AD9A0
bool CCCreature::GetMoveToLocationTarget(Math::Vector4f *targetOut)
{
    Core::ListQueue<Command *> *st = &commandQueue;
    Command *cmd;
    if (!commandQueue.empty())
    {
        Core::ListQueue<Command *>::Cursor pr;
        Command *v = *st->Top(&pr);
        if (pr.second)
        {
            do
            {
                if (v != 0 && v->type == 0x14)
                {
                    cmd = v;
                    goto found;
                }
                v = *st->GetPrev(&pr);
            } while (pr.second);
        }
    }
    {
        Command *cur = GetCurrentCommand();
        if (cur == 0 || cur->type != 0x14)
        {
            return false;
        }
        cmd = cur;
    }
found:
    targetOut->v = cmd->data->GetVector(0)->v;
    if (cmd->data->GetFlag(6) == 1)
    {
        return true;
    }
    return false;
}

// FUNCTION: 0x006ADA50
void CCCreature::ApplySavedPortraitSettings()
{
    float v;
    if (g_clientExoApp != 0 && g_clientExoApp->saveGame != 0 && charType == 1)
    {
        Gff4::BlockRef local = g_clientExoApp->saveGame->GetPlayerCharCharStruct();
        if (local.block != 0)
        {
            if (local.HasField(0x3FCC))
            {
                if (!local.IsFieldUnset(0x3FCC))
                {
                    v = ReadPortraitFloat(local, 0x3FCC);
                    (*portraitProperties.GetValueAddress())->f58 = v;
                }
            }
            if (local.HasField(0x3FCD))
            {
                if (!local.IsFieldUnset(0x3FCD))
                {
                    v = ReadPortraitFloat(local, 0x3FCD);
                    (*portraitProperties.GetValueAddress())->f5c = v;
                }
            }
            if (local.HasField(0x3FD0))
            {
                if (!local.IsFieldUnset(0x3FD0))
                {
                    v = ReadPortraitFloat(local, 0x3FD0);
                    (*portraitProperties.GetValueAddress())->f60 = v;
                }
            }
            if (local.HasField(0x3FD1))
            {
                if (!local.IsFieldUnset(0x3FD1))
                {
                    v = ReadPortraitFloat(local, 0x3FD1);
                    (*portraitProperties.GetValueAddress())->f64 = v;
                }
            }
            if (local.HasField(0x3FD2))
            {
                if (!local.IsFieldUnset(0x3FD2))
                {
                    v = ReadPortraitFloat(local, 0x3FD2);
                    (*portraitProperties.GetValueAddress())->f68 = v;
                }
            }
            if (local.HasField(0x3FCE))
            {
                if (!local.IsFieldUnset(0x3FCE))
                {
                    v = ReadPortraitFloat(local, 0x3FCE);
                    (*portraitProperties.GetValueAddress())->portraitTint.Set(v);
                }
            }
            if (local.HasField(0x3FCF))
            {
                if (!local.IsFieldUnset(0x3FCF))
                {
                    v = ReadPortraitFloat(local, 0x3FCF);
                    (*portraitProperties.GetValueAddress())->expressionTime = v;
                }
            }
        }
    }
}

// FUNCTION: 0x006ADCF0
void CCCreature::SteerDrive(float heading, float a, float b, bool flag)
{
    float d = Angle::Wrap(Vector3::ToAngle(orientation), 0.0f, 360.0f) - heading;
    if (fabsf(d) > 90.0f)
    {
        g_clientExoApp->GetParty()->FlipFormationSide();
    }
    CurrentActionQueue *p = currentActionQueue;
    Command *node = p->command;
    if (node != 0 && node->type == '!')
    {
        Core::ListQueue<SubAction *> *list = &p->subActions;
        ECBase::ECList<SubAction *>::Cursor pr;
        SubAction *cur = *list->GetFirst(&pr);
        CDataArrays *arr;
        if (pr.second != true)
            return;
        for (;;)
        {
            if (cur != 0 && cur->type == 0x10)
            {
                arr = cur->data;
                if (arr != 0)
                    break;
            }
            cur = *list->GetNext_0xC(&pr);
            if (pr.second != true)
                return;
        }
        arr->SetFloat(0, heading);
        arr->SetFloat(1, a);
        arr->SetFloat(2, b);
        arr->SetFlag(1, flag);
        arr->SetFlag(2, 1);
        return;
    }
    QueueDriveCommand(heading, a, b, flag);
}

// FUNCTION: 0x006ADE40
void CCCreature::TurnToAngle(float angle)
{
    float rad = (float)(-angle * 0.017453279346227646);
    float s, c;
    DAO_SinCos(rad, &s, &c);
    Math::Vector4f v(s, c, 0.0f);

    Command *node = currentActionQueue->command;
    if (node != 0 && node->type == 0x29)
    {
        ECBase::ECList<SubAction *> *list = &currentActionQueue->subActions;
        ECBase::ECList<SubAction *>::Cursor pr;
        SubAction **it = list->GetFirst(&pr);
        SubAction *sub = *it;
        while (pr.second == 1)
        {
            if (sub != 0 && sub->type == 0x28)
            {
                CDataArrays *d = sub->data;
                if (d != 0)
                {
                    d->SetVector(0, &v);
                    return;
                }
            }
            it = list->GetNext_0xC(&pr);
            sub = *it;
        }
    }
    else
    {
        ECBase::ECList<Command *>::Cursor pr;
        Command **it = commandQueue.GetFirst(&pr);
        node = *it;
        while (pr.second)
        {
            if (node != 0 && node->type == 0x29)
            {
                CDataArrays *d = node->data;
                if (d != 0)
                {
                    d->SetVector(0, &v);
                    return;
                }
            }
            it = commandQueue.GetNext_0xC(&pr);
            node = *it;
        }
    }
    QueueTurnCommand(angle);
}

// FUNCTION: 0x006ADF70
void CCCreature::MoveToLocation(Math::Vector4f *point, int run, float distance, int playerIssued, int delay)
{
    Command *obj = currentActionQueue->command;
    if (obj == 0 || obj->type != 0x14)
    {
        QueueMoveToLocation(point, run, distance, playerIssued, delay, 0, 0, 1, -1, 0, 0);
        return;
    }
    obj->playerIssued = 1;
    ECBase::ECList<SubAction *> *list = &currentActionQueue->subActions;
    ECBase::ECList<SubAction *>::Cursor pr;
    SubAction **slot = list->GetFirst(&pr);
    SubAction *node = *slot;
    while (pr.second == 1)
    {
        if (node != 0 && node->type == 0xe)
        {
            CDataArrays *d = node->data;
            if (d != 0)
            {
                d->SetFlag(1, run);
                d->SetFloat(0, distance);
                d->SetVector(1, point);
                d->SetFlag(3, 1);
                d->SetFlag(6, playerIssued);
                d->SetInteger(0, delay);
                break;
            }
        }
        slot = list->GetNext_0xC(&pr);
        node = *slot;
    }
    if (obj->data != 0)
    {
        obj->data->SetVector(0, point);
        obj->data->SetFlag(6, playerIssued);
    }
}

// FUNCTION: 0x006AE0A0
void CCCreature::SetCombatState(int state)
{
    CCCombatData *cd = combatData;
    if (cd->combatState != state)
    {
        cd->combatState = state;
        if (state == 1)
            EnterCombat();
        else
            LeaveCombat();
        UpdateAILevel();
        inCombatAttribute.Set(state == 1);
    }
}

// FUNCTION: 0x006AE100
unsigned char CCCreature::UpdateTriggerSet(ECBase::ECDynArray<unsigned int> *ids)
{
    bool changed = false;
    for (unsigned int i = 0; i < triggerSet.size(); ++i)
    {
        if (!ids->VectorContains(triggerSet[i]))
        {
            CCObject *obj = g_clientExoApp->GetObjectById(triggerSet[i]);
            if (obj != 0)
            {
                obj->RaiseEnterOrExitEvent(0, CGameObject_data.Get(), CGameObject_data.Get(), 0, 0);
                changed = true;
            }
        }
    }
    for (unsigned int i = 0; i < ids->size(); ++i)
    {
        unsigned int id = (*ids)[i];
        if (!triggerSet.VectorContains(id))
        {
            CCObject *obj = g_clientExoApp->GetObjectById(id);
            if (obj != 0)
            {
                if (obj->AsAreaOfEffectObject() == 0 || !IsInConversation())
                {
                    obj->RaiseEnterOrExitEvent(1, CGameObject_data.Get(), CGameObject_data.Get(), 0, 0);
                    changed = true;
                }
            }
        }
    }
    return changed;
}

// FUNCTION: 0x006AE2B0
bool CCCreature::IsInsideTriggerOrAOE(unsigned int id)
{
    return triggerSet.VectorContains(id);
}

// FUNCTION: 0x006AE2D0
bool CCCreature::UpdatePortrait()
{
    if (portraitRenderer == 0)
    {
        portraitRenderer = new PortraitRenderer(this);
    }
    ApplySavedPortraitSettings();
    portraitRenderer->Render(1, 1, 1);
    return true;
}

// FUNCTION: 0x006AE360
bool CCItem::HasReservation(unsigned int creatureId)
{
    return reservations.VectorContains(creatureId);
}

// FUNCTION: 0x006AE410 std::vector<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>,std::allocator<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >::_Ufill

// FUNCTION: 0x006AE450 ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::IndexOf

// FUNCTION: 0x006AE4E0 std::vector<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>,std::allocator<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >::_Umove<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *>

// FUNCTION: 0x006AE510 std::_Fill<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *,SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >

// FUNCTION: 0x006AE550
void CCCreature::RefreshCommandDisplayStrings()
{
    Command *cmd = GetCurrentCommand();
    if (cmd)
    {
        currentAction.Set(cmd->GetDisplayName());
        currentActionIcon.Set(cmd->GetIconName());
    }
    else
    {
        currentAction.Set(LocString());
        currentActionIcon.Set(ECBase::ECString());
    }
    Core::ListQueue<Command *> *queue = &commandQueue;
    if (!queue->empty() && queue->front())
    {
        cmd = queue->front();
        if (cmd)
        {
            pendingAction.Set(cmd->GetDisplayName());
            pendingActionIcon.Set(cmd->GetIconName());
        }
        else
        {
            pendingAction.Set(LocString());
            pendingActionIcon.Set(ECBase::ECString());
        }
    }
    else
    {
        pendingAction.Set(LocString());
        pendingActionIcon.Set(ECBase::ECString());
    }
}

// FUNCTION: 0x006AE780
void CCCreature::UpdatePartyAreaSlot()
{
    CCParty *party = g_clientExoApp->GetParty();
    bool inParty = g_clientExoApp->GetParty()->IsInParty(CGameObject_data.Get()) == 1;
    bool selected = inParty && party->IsSelected(CGameObject_data.Get());
    Math::Vector4f pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    if (!inParty || !selected || IsDead() || !GetMoveToLocationTarget(&pos))
    {
        if (pooledVfxHandle != -1)
        {
            ReleaseAreaSlot();
        }
        return;
    }
    if (pooledVfxHandle != -1)
    {
        if (Vector3::NotEquals(&areaSlotPosition, &pos))
        {
            ReleaseAreaSlot();
            ReserveAreaSlot(&pos, Math::Vector4f(0.0f, 0.0f, 0.0f));
            goto store;
        }
        if (pooledVfxHandle != -1)
        {
            goto store;
        }
    }
    ReserveAreaSlot(&pos, Math::Vector4f(0.0f, 0.0f, 0.0f));
store:
    areaSlotPosition.v = pos.v;
}

// FUNCTION: 0x006AE8B0
bool CCCreature::ForScript_CanUseItem(CCItem *item)
{
    if (item != 0 && item->damaged.Get() == 0)
    {
        if (item->abilityId.Get() != 200000 && canChangeEquipment.Get() == 0)
        {
            if (stats.Get() != 0)
            {
                if (stats.Get()->IsQuickbarLocked())
                    return false;
            }
        }
        if (!item->IgnoresRequirements())
        {
            int n = item->GetRequirementCount();
            for (int i = 0; i < n; i++)
            {
                if (!MeetsItemRequirement(item, i))
                    return false;
            }
        }
        C2DASource *table = g_rules->gdaStore->FindTable(0x6b);
        if (table != 0)
        {
            ECBase::ECDynArray<SmartData::Attribute<int> > *props = item->properties.GetValueAddress();
            unsigned int count = props->InlineSize();
            for (unsigned int i = 0; i < count; i++)
            {
                int kind = 0;
                table->GetIntByRowId((*props)[i].Get(), 0x4fe5e973, &kind);
                if (kind == 3)
                {
                    itemConditionResult = 0;
                    ECBase::ECString text;
                    table->GetStringByRowId((*props)[i].Get(), 0x75784cde, &text);
                    int self = CGameObject_data.Get();
                    CScriptEvent *ev = new CScriptEvent();
                    ev->type = ScriptConst::EVENT_TYPE_ITEM_ONTEST_USABLE;
                    ev->creator = self;
                    ev->SetObject(0, item->CGameObject_data.Get());
                    ev->SetObject(1, self);
                    ev->SetInteger(0, (*props)[i].Get());
                    DeliverNamedEvent(this, ev, text.c_str());
                    if (itemConditionResult == 0)
                        return false;
                }
            }
        }
        if (item->GetEquippableSlots() == 0 || HasEquippableSlotMatch(item))
        {
            int have = item->reservations.InlineSize();
            if (have >= item->stackSize.Get())
            {
                unsigned int me = CGameObject_data.Get();
                if (!item->reservations.VectorContains(me))
                    return false;
            }
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x006AEC10
void CCItem::ReleaseReservation(unsigned int creatureId)
{
    reservations.RemoveValue(creatureId);
}

// FUNCTION: 0x006AEC30 ChunkPool<ChunkRecord8>::Release

// FUNCTION: 0x006AED50 SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x006AEDD0 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCreatureAttribute *> >::GetMemberName

// FUNCTION: 0x006AEE50 SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006AEE70 SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x006AEEA0 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCreatureAttribute *> >::GetValue

// FUNCTION: 0x006AEEE0 SmartData::Attribute<ECBase::ECDynArray<ClassRank *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x006AEF60 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ClassRank *> >::GetMemberName

// FUNCTION: 0x006AEFE0 SmartData::Attribute<ECBase::ECDynArray<ClassRank *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006AF000 SmartData::Attribute<ECBase::ECDynArray<ClassRank *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x006AF030 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ClassRank *> >::GetValue

// FUNCTION: 0x006AF070 SmartData::Attribute<ECBase::ECDynArray<ClassRank *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::HasMember

// FUNCTION: 0x006AF0A0 SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x006AF120 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<EffectGUIInfo *> >::GetMemberName

// FUNCTION: 0x006AF1A0 SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006AF1C0 SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x006AF1F0 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo *> >::GetValue

// FUNCTION: 0x006AF230 ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::~ECDynArray

// FUNCTION: 0x006AF310 std::remove<std::_Vector_iterator<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>,std::allocator<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >,SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >

// FUNCTION: 0x006AF390 ChunkPool<ChunkRecord8>::ReleaseAll

// FUNCTION: 0x006AF3E0 stdext::unchecked_copy<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *,SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *>

// FUNCTION: 0x006AF430
void CCCreature::RaiseAbilityImpact(AnimationEvent *event)
{
    CastRecord *rec = GetCastRecord();
    bool differentAnimation = false;
    if (event != 0)
    {
        int animationId = event->GetAnimationId();
        AnimBase *anim = GetAnimation();
        differentAnimation = animationId != anim->currentAnimId;
    }
    if (rec->ability != 0 && !differentAnimation)
    {
        FormPackage::WaitLoadedForAbility(rec->ability);
        CScriptEvent *ev = new CScriptEvent();
        unsigned int creatorId = CGameObject_data.Get();
        ev->type = ScriptConst::EVENT_TYPE_ABILITY_CAST_IMPACT;
        ev->creator = creatorId;
        ev->SetObject(0, creatorId);
        SetItemObjectForAbility(ev, rec->ability, rec->itemId, 1);
        ev->SetObject(2, rec->targetId);
        ev->target = rec->targetId;
        unsigned int val = rec->ability;
        ev->SetInteger(0, val);
        ev->SetInteger(1, rec->result);
        unsigned int c = rec->impactCounter;
        rec->impactCounter = c + 1;
        ev->SetInteger(2, c);
        if (rec->eventName.GetLength() != 0)
        {
            int r = 0;
            if (rec->eventName.Find(L"Left", r) != 0)
                r = 1;
            ev->SetInteger(3, r);
        }
        ev->SetVector(0, &rec->location);
        ev->ownScript = L"ability_core";
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, (int)CGameObject_data.Get(), (int)CGameObject_data.Get(), 10,
                                                    ev);
        if (GetAbilityType(rec->ability, 0) == 4)
        {
            CCItem *item = g_clientExoApp->GetItemById(rec->itemId);
            if (item != 0)
            {
                unsigned int removed = CGameObject_data.Get();
                item->reservations.RemoveValue(removed);
            }
        }
    }
}

// FUNCTION: 0x006AF630
bool CCCreature::CanEquipItemInSlot(CCItem *item, int slot, unsigned char *reason)
{
    unsigned char result;
    if (slot != ScriptConst::INVENTORY_SLOT_INVALID)
    {
        if (((1u << slot) & item->GetEquippableSlots()) != 0)
        {
            bool bl = false;
            Equipment *eq = equipment.Get();
            CCItem *s = eq->slots.ItemIn(slot);
            if (s != 0 && s->irremovable.Get())
                bl = true;
            bool fail = false;
            if (item->IsTwoHanded())
            {
                eq = equipment.Get();
                s = eq->slots.ItemIn(ScriptConst::INVENTORY_SLOT_OFFHAND);
                if (s != 0 && s->irremovable.Get())
                    fail = true;
            }
            if (!fail && !bl)
            {
                if (ForScript_CanUseItem(item))
                {
                    result = 1;
                    if (item->IsHeavyOneHanded() && slot == ScriptConst::INVENTORY_SLOT_OFFHAND)
                    {
                        bool inPool = GetParty() && GetParty()->IsInPartyPool(CGameObject_data.Get());
                        CCCreatureStats *st = stats.Get();
                        bool has = st->HasAbility(0xbdc, 1);
                        if (inPool && !has)
                            result = 2;
                    }
                }
                else
                {
                    result = 2;
                }
            }
            else
            {
                result = 0;
            }
        }
        else
        {
            result = 0;
        }
    }
    else
    {
        result = 0;
    }
    if (reason != 0)
        *reason = result;
    if (result == 1)
        return true;
    return false;
}

// FUNCTION: 0x006AF790 ChunkPool<ChunkRecord8>::~ChunkPool

// FUNCTION: 0x006AF840 std::vector<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>,std::allocator<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >::erase

// FUNCTION: 0x006AF9C0 stdext::_Unchecked_move_backward<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *,SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *>

// FUNCTION: 0x006AFA40
bool CCCreature::RaiseProjectileLaunched(AnimationEvent *eventRecord)
{
    CastRecord *rec;
    GetLookAt()->shotLoaded = 0;
    ECBase::ECList<unsigned int> *q = GetProjectileQueue();
    unsigned int *id = &q->front();
    CProjectile *proj = g_clientExoApp->GetProjectileById(*id);
    if (proj != 0)
    {
        rec = proj->GetCastRecord();
        if (rec != 0 && rec->ability != 0)
        {
            CScriptEvent *ev = new CScriptEvent();
            ev->type = ScriptConst::EVENT_TYPE_ABILITY_PROJECTILE_LAUNCHED;
            ev->creator = CGameObject_data.Get();
            ev->SetObject(0, CGameObject_data.Get());
            ev->SetInteger(0, rec->ability);
            ev->SetVector(0, &rec->location);
            DeliverNamedEvent(this, ev, L"ability_core");
        }
    }
    return CCObject::RaiseProjectileLaunched(eventRecord);
}

// FUNCTION: 0x006AFB90
void CCCreature::OnManaStaminaChanged(float oldValue)
{
    float local = 0.0f;
    CCCreatureStats *s = stats.Get();
    if (s != 0)
    {
        CCCreatureStats *obj = *stats.GetValueAddress();
        CreatureProperties *props = &obj->properties;
        float v = CreatureProperties_GetCurrent(props, ScriptConst::PROPERTY_DEPLETABLE_MANA_STAMINA);
        local = v;
    }
    if (oldValue > 0.0f && local <= 0.0f && IsEventEnabled(ScriptConst::EVENT_TYPE_MANA_STAM_DEPLETED) == 1)
    {
        CScriptEvent *a6 = new CScriptEvent();
        a6->type = ScriptConst::EVENT_TYPE_MANA_STAM_DEPLETED;
        a6->creator = CGameObject_data.Get();
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, CGameObject_data.Get(), CGameObject_data.Get(), 10, a6);
    }
}

// FUNCTION: 0x006AFCF0
void CCCreature::SendPerceptionAppear(CCCreature *other, unsigned char p2, unsigned char p3)
{
    IsLogSuppressed();
    bool bVar1;
    if (other->IsActivePartyMember() || (combatantType != ScriptConst::CREATURE_TYPE_NON_COMBATANT &&
                                         other->combatantType != ScriptConst::CREATURE_TYPE_NON_COMBATANT))
    {
        bVar1 = false;
    }
    else
    {
        bVar1 = true;
    }
    if (IsEventEnabled(ScriptConst::EVENT_TYPE_PERCEPTION_APPEAR) == 1 && !bVar1)
    {
        CScriptEvent *ev = new CScriptEvent();
        ev->type = ScriptConst::EVENT_TYPE_PERCEPTION_APPEAR;
        ev->target = other->CGameObject_data.Get();
        int hostile = IsHostileTo(other->CGameObject_data.Get());
        ev->SetInteger(0, hostile);
        ev->SetInteger(1, other->stealthMode);
        ev->SetInteger(2, p2);
        ev->SetInteger(3, p3);
        ev->SetObject(0, other->CGameObject_data.Get());
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, CGameObject_data.Get(), CGameObject_data.Get(), 10, ev);
    }
}

// FUNCTION: 0x006AFF00 ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::Remove

// FUNCTION: 0x006AFFE0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006B0060 SmartData::IndexedMemberLookup<ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >::GetMemberName
// FUNCTION: 0x006B00E0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006B0100 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x006B0130 std::_Mismatch<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> const *,SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> const *,std::forward_iterator_tag>

// FUNCTION: 0x006B0170 SmartData::ArrayMemberIteratorImpl<ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >::GetValue

// FUNCTION: 0x006B01A0 SmartData::ArrayMemberIteratorImpl<ECBase::ECDynArray<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >::IsValid
template bool SmartData::ArrayMemberIteratorImpl<ECBase::ECDynArray<SmartData::Attribute<int> > >::IsValid();

// FUNCTION: 0x006B01D0 std::_Equal<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> const *,std::_Vector_const_iterator<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>,std::allocator<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > > >

// FUNCTION: 0x006B0240 std::operator==<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>,std::allocator<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >

// FUNCTION: 0x006B02D0 ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::operator==

// FUNCTION: 0x006B02F0 ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::operator!=

// FUNCTION: 0x006B03A0 std::vector<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>,std::allocator<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >::_Insert_n

// FUNCTION: 0x006B0980
bool CCCreature::HandleMessage(const ShowAbilityHeaderMessage &m)
{
    if (m.abilityType == 3)
    {
        SmartData::Attribute<short> attr(m.abilityHeaderId);
        minimizedSkillHeaders.GetValueAddress()->Remove(attr);
    }
    else
    {
        SmartData::Attribute<short> attr(m.abilityHeaderId);
        minimizedTalentHeaders.GetValueAddress()->Remove(attr);
    }
    return true;
}

// FUNCTION: 0x006B0A80 ECBase::ECDynArray<TintBlock>::~ECDynArray

// The sound set's destructor, out of line (the library's CCCreatureMember9A4, the member at +0x9A4).
// FUNCTION: 0x006B0CD0 std::vector<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>,std::allocator<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >::insert

// FUNCTION: 0x006B0F10 ECBase::ECHashMap<ECBase::ECString,Resources>::~ECHashMap
template <> ECBase::ECHashMap<ECBase::ECString, Resources>::~ECHashMap()
{
}

// Keep these VC8 calls out of line, as in the sound set's hash table constructor.
typedef CCCreature::SoundSetMap SoundSetMap;

typedef std::list<SoundSetMap::value_type> SoundSetList;

typedef SoundSetMap::_Mybase::_Myvec SoundSetBucketVector;

template __declspec(noinline) void SoundSetBucketVector::_Construct_n(SoundSetBucketVector::size_type count,
                                                                      const SoundSetBucketVector::value_type &value);

// FUNCTION: 0x006B0FB0 stdext::_Hash<stdext::_Hmap_traits<ECBase::ECString,Resources>>::_Hash
template __declspec(noinline) stdext::_Hash<
    stdext::_Hmap_traits<ECBase::ECString, Resources, ECBase::ECHashParams<ECBase::ECString>,
                         SoundSetMap::allocator_type, false> >::_Hash(const SoundSetMap::key_compare &,
                                                                      const SoundSetMap::allocator_type &);

// FUNCTION: 0x006B1030 ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >

// FUNCTION: 0x006B1090 ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::operator=

// FUNCTION: 0x006B1120 DefaultSet<unsigned long>::Insert

// FUNCTION: 0x006B1140 std::vector<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>,std::allocator<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >::push_back

// FUNCTION: 0x006B11D0
void CCCreature::UpdateControllerExtents()
{
    Physics::PhysicsControllerCapsule *pc;
    float initialRadius;
    float initialHeight;
    float radius;
    float height;
    float acceptedRadius;
    float acceptedHeight;
    bool changed;
    bool overlaps;
    Physics::IPhysicsScene *scene;
    Math::Vector4f tmp;

    if (((controllerRadius != -1.0f) || (controllerHeight != -1.0f)) && (physicsController != 0) &&
        (physicsController->vf08() == 0))
    {
        pc = physicsController;
        initialRadius = pc->GetRadius();
        initialHeight = pc->GetHeight();
        Math::Vector4f a;
        a.x = 0.0f;
        a.y = 0.0f;
        a.z = 0.0f;
        changed = true;
        Math::Vector4f b;
        b.x = 0.0f;
        b.y = 0.0f;
        b.z = 0.0f;
        CCArea *area = GetArea();
        if (area != 0 && area->scene != 0)
        {
            scene = area->scene->GetPhysicsScene(0);
            if (scene != 0)
            {
                radius = initialRadius;
                acceptedRadius = radius;
                height = initialHeight;
                acceptedHeight = height;
                std::vector<unsigned int> filter;
                unsigned int attrPtr = CGameObject_data.Get();
                filter.push_back(attrPtr);
                do
                {
                    if (!changed)
                        break;
                    changed = false;
                    if (controllerRadius != -1.0f)
                    {
                        if (controllerRadius > radius)
                        {
                            double next = radius + 0.10000000149011612;
                            if (controllerRadius < next)
                                next = controllerRadius;
                            radius = (float)next;
                            changed = true;
                        }
                        else if (controllerRadius < radius)
                        {
                            double next = radius - 0.10000000149011612;
                            if (controllerRadius > next)
                                next = controllerRadius;
                            radius = (float)next;
                            changed = true;
                        }
                    }
                    if (controllerHeight != -1.0f)
                    {
                        if (controllerHeight > height)
                        {
                            double next = height + 0.10000000149011612;
                            if (controllerHeight < next)
                                next = controllerHeight;
                            height = (float)next;
                            changed = true;
                        }
                        else if (controllerHeight < height)
                        {
                            double next = height - 0.10000000149011612;
                            if (controllerHeight > next)
                                next = controllerHeight;
                            height = (float)next;
                            changed = true;
                        }
                    }
                    a.v = pc->GetDebugPosition(&tmp)->v;
                    b.v = a.v;
                    a.z += height * 0.5;
                    b.z -= height * 0.5;
                    overlaps = scene->OverlapCapsule(&b, &a, radius, 0x11024, 0, &filter);
                    if (!overlaps)
                    {
                        acceptedRadius = radius;
                        acceptedHeight = height;
                    }
                } while (!overlaps);
                if (initialRadius != acceptedRadius)
                {
                    pc->SetRadius(acceptedRadius);
                    float d = fabsf(controllerRadius - acceptedRadius);
                    if (d <= Math::EPSILON)
                        controllerRadius = -1.0f;
                }
                if (initialHeight != acceptedHeight)
                {
                    pc->SetHeight(acceptedHeight);
                    float d = fabsf(controllerHeight - acceptedHeight);
                    if (d <= Math::EPSILON)
                        controllerHeight = -1.0f;
                }
            }
        }
    }
}

// FUNCTION: 0x006B1560
int CCCreature::ForScript_GetClassRank(int classId)
{
    ECBase::ECDynArray<ClassRank *> list(*classRanks.GetValueAddress());
    unsigned int count = list.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        ClassRank *p = list[i];
        if (p != 0 && p->classId.Get() == (unsigned int)classId)
        {
            return (int)p->rank.Get();
        }
    }
    return 0;
}

// FUNCTION: 0x006B1600
bool CCCreature::ControllerOverlaps(void *position)
{
    Physics::PhysicsControllerCapsule *ctrl = physicsController;
    if (ctrl != 0)
    {
        CCArea *area = GetArea();
        Graphics::ISceneInstance *inst = 0;
        if (area != 0)
            inst = area->scene;
        if (inst != 0)
        {
            Physics::IPhysicsScene *scene = inst->GetPhysicsScene(0);
            if (scene != 0)
            {
                float radius = ctrl->GetRadius();
                float height = ctrl->GetHeight();
                Math::Vector4f a;
                Math::Vector4f b;
                a.x = 0.0f;
                a.y = 0.0f;
                a.z = 0.0f;
                b.x = 0.0f;
                b.y = 0.0f;
                std::vector<unsigned int> hits;
                b.z = 0.0f;
                unsigned int attr = CGameObject_data.Get();
                hits.push_back(attr);

                if (position != 0)
                {
                    a.v = *(__m128 *)position;
                    a.z = controllerCenterY + a.z;
                }
                else
                {
                    Math::Vector4f t;
                    a.v = ctrl->GetDebugPosition(&t)->v;
                }

                double half = height * 0.5;
                b.v = a.v;
                a.z = a.z + half;
                b.z = b.z - half;

                __pragma(inline_depth(0)) return scene->OverlapCapsule(&b, &a, radius, 0x2011134, 0, &hits);
                __pragma(inline_depth())
            }
        }
    }
    return false;
}

// FUNCTION: 0x006B1790
void CCCreature::SnapToGround(bool skipOverlapTest)
{
    if (physicsController == 0)
        return;
    Math::Vector4f p;
    p.x = position.x;
    p.y = position.y;
    p.z = position.z;
    RefreshGroundCache();
    p.z = groundHeight;
    if (skipOverlapTest || ControllerOverlaps(&p))
    {
        CCArea *area = GetArea();
        if (area != 0)
        {
            Math::Vector4f q;
            q.x = p.x;
            q.y = p.y;
            q.z = p.z;
            Movement()->parameters->moverId = CGameObject_data.Get();
            int ok;
            if (movementController.IsMoving() == 1)
            {
                Math::Vector4f tmp;
                Math::Vector4f *n = Vector3::Normalized(&tmp, &movementController.movementDirection);
                Math::Vector4f d;
                float y, z;
                y = n->y * -1.0;
                z = n->z * -1.0;
                d.x = n->x * -1.0;
                d.y = y;
                d.z = z;
                ok = area->NearestFree(&q, &d, 1.0f, Movement(), 0, &p) != 0;
            }
            else
            {
                ok = area->GetSafeLocation(&q, 10.0f, Movement(), 0, &p, true, 0, 0.0f);
            }
            if (ok != 0)
            {
                snappingToGround = true;
                SetPosition(&p, false);
                Physics::PhysicsControllerCapsule *ctrl = physicsController;
                snappingToGround = false;
                if (controllerRadius == -1.0f)
                {
                    controllerRadius = ctrl->GetRadius();
                    ctrl->SetRadius(0.01f);
                }
                if (controllerHeight == -1.0f)
                {
                    controllerHeight = ctrl->GetHeight();
                    ctrl->SetHeight(0.01f);
                }
            }
        }
    }
    p.z = controllerCenterY + p.z;
    physicsController->SetPosition(&p.x);
}

// FUNCTION: 0x006B19B0
bool CCCreature::ReapplyGoreThreshold(CAppearance *app)
{
    AnimBaseWield *anim = static_cast<AnimBaseWield *>(GetAnimation());
    if (anim != 0 && (anim->flags & 2) != 0)
    {
        ForEachHandSlotItem(&CCItem::RemoveAllEffectsCallback);
        unsigned char slot = 3;
        int weaponSlot = 3;
        do
        {
            ReloadHeldItemModel(slot);
            if (app->GetSlotBaseItem(slot) != 0xffff && app->GetSlotVariation(slot) != 0xff)
            {
                if (!EquipWeaponModel(slot, app, anim, CGameObject_data.Get()))
                    appearance->SetSlotGore(slot, 0.0f);
            }
            if (appearance->ForScript_GetCreatureGoreLevel() != app->ForScript_GetCreatureGoreLevel())
            {
                Graphics::IBaseObject *weapon = anim->GetWeapon(weaponSlot);
                if (weapon != 0)
                {
                    ECBase::ECDynArray<Graphics::IRenderableNode *> nodes(0);
                    weapon->GetNodesOfKind(1, &nodes);
                    int count = (int)nodes.InlineSize();
                    for (int i = 0; i < count; ++i)
                    {
                        Graphics::MaterialObjectInstance *mo =
                            nodes[i]->GetMaterialInstance();
                        if (mo != 0)
                        {
                            float gore = app->ForScript_GetCreatureGoreLevel();
                            SetGoreThreshold(mo, L"mml_fGoreThreshold", &gore);
                        }
                    }
                }
            }
            ++slot;
            ++weaponSlot;
        } while (slot < 5);
        if (active)
            ForEachHandSlotItem(&CCItem::ApplyAllEffectsCallback);
    }
    return true;
}

static __forceinline void ApplyModelGoreToNodes(Graphics::IBaseObject *object, float *goreLevel, int &count)
{
    ECBase::ECDynArray<Graphics::IRenderableNode *> nodes(0);
    object->GetNodesOfKind(1, &nodes);
    count = (int)nodes.InlineSize();
    for (int i = 0; i < count; ++i)
    {
        Graphics::IRenderableNode *node = nodes[i];
        Graphics::MaterialObjectInstance *mo =
            node->GetMaterialInstance();
        if (mo != 0)
            SetGoreThreshold(mo, L"mml_fGoreThreshold", goreLevel);
    }
}

// FUNCTION: 0x006B1BC0
bool __cdecl SetModelGoreThreshold(AnimBaseWield *model, float goreLevel)
{
    int count = 0;
    if (model != 0)
    {
        if (model->modelLods->currentModel != 0)
            ApplyModelGoreToNodes(model->modelLods->currentModel, &goreLevel, count);
        if ((model->flags & 4) != 0)
        {
            if (model->modelLods->currentModel != 0)
                ApplyModelGoreToNodes(model->modelLods->currentModel, &goreLevel, count);
        }
        if ((model->flags & 2) != 0)
        {
            int slot = 3;
            int remaining = 2;
            do
            {
                Graphics::IBaseObject *weapon = model->GetWeapon(slot);
                if (weapon != 0)
                    ApplyModelGoreToNodes(weapon, &goreLevel, count);
                slot = slot + 1;
                remaining = remaining - 1;
            } while (remaining != 0);
        }
    }
    return true;
}

// FUNCTION: 0x006B1ED0
void CCCreature::CreatePhysicsController(float a, float b)
{
    if (!IsActive())
        return;
    ScriptVariableTable *sv = &scriptVariables;
    bool dead = IsDead() && GetDecayBehaviour() != 2;
    bool simulated = HasSimulateDeath(false);
    if (GetLocalIntByMode(sv, 11) != 0 || dead || simulated)
        return;
    if (!GetArea() || !GetArea()->AsArea())
        return;
    DestroyPhysicsController();
    if (ghost != 0)
        return;
    float height = GetControllerHeight();
    float radius = appearance->radius;
    if (IsActivePartyMember())
    {
        static const float s_minHeight = 1.426f;
        static const float s_minRadius = 0.35f;
        if (1.4259999990463257 > height)
            height = s_minHeight;
        if (0.3499999940395355 > radius)
            radius = s_minRadius;
    }
    float body = (float)(radius * 0.6000000238418579);
    float slope = (float)cos(1.0471967458724976) + Math::EPSILON;
    radius = body < 0.1f ? 0.1f : body;
    controllerRadius = radius;
    double minHeight = radius + 0.1f;
    double h = height - body * 2.0 - 0.20000000298023224;
    if (h < minHeight)
        h = minHeight;
    float capsuleHeight = (float)h;
    controllerHeight = capsuleHeight;
    controllerCenterY = (float)(capsuleHeight * 0.5 + body + 0.1f);
    Physics::SCtrlCapsuleDesc desc;
    desc.position.v = position.v;
    desc.upAxis = 2;
    desc.slope = slope;
    desc.skin = 0.1f;
    desc.step = 0.5f;
    desc.radius = Math::EPSILON;
    desc.height = Math::EPSILON;
    desc.position.z += controllerCenterY;
    CCArea *area = GetArea()->AsArea();
    Graphics::ISceneInstance *instance = area->scene;
    Physics::IPhysicsScene *scene = instance->GetPhysicsScene(0);
    physicsController = static_cast<Physics::PhysicsControllerCapsule *>(scene->CreateController(&desc));
    physicsController->SetTrigger(1);
    physicsController->SetActorUserData(this);
    physicsController->SetActorGroup(4);
    physicsController->SetShapesGroup(4);
    physicsController->SetGroupsMask(0x10);
    RefreshControllerInteraction();
    if (g_clientExoApp == 0 || g_clientExoApp->GetGameModeController()->currentMode == 9)
    {
        Math::Float4 p;
        p.x = position.x;
        p.y = position.y;
        p.z = position.z + controllerCenterY;
        physicsController->SetPosition(&p.x);
    }
    else
        SnapToGround(true);
    UpdateControllerExtents();
}

// FUNCTION: 0x006B2220
void CCCreature::SyncPositionFromController()
{
    if (physicsController != 0 && manualPlacement == 0)
    {
        Math::Vector4f p;
        physicsController->GetDebugPosition(&p);
        p.z = p.z - controllerCenterY;
        if (controllerHeight != -1.0f)
        {
            double h = (double)controllerHeight;
            p.z = (float)((h - physicsController->GetHeight()) * 0.5 + p.z);
        }
        if (!physicsController->IsCollidingDown())
        {
            Math::Vector4f t(p.x, p.y, position.z);
            SetPosition(&t, false);
            SnapToGround(false);
            return;
        }
        if (Vector3::NotEquals(&p, &position))
        {
            SetPosition(&p, false);
        }
    }
}

// FUNCTION: 0x006B2320
ItemMove &ItemMove::operator=(const ItemMove &other)
{
    const ItemMove *s = &other;
    success = s->success;
    key.index = s->key.index;
    key.group = s->key.group;
    key.slot = s->key.slot;
    key.set = s->key.set;
    key.reserved10 = s->key.reserved10;
    key.reserved14 = s->key.reserved14;
    item = s->item;
    displaced = s->displaced;
    itemChanged = s->itemChanged;
    count = s->count;
    message.resolved = s->message.resolved;
    message.stringId = s->message.stringId;
    message.text.operator=(s->message.text);
    message.tlkFlag = s->message.tlkFlag;
    message.hasText = s->message.hasText;
    message.isLiteral = s->message.isLiteral;
    return *this;
}

// FUNCTION: 0x006B23B0
ItemMove::ItemMove(const ItemMove &other)
    : success(other.success), key(other.key), item(other.item), displaced(other.displaced),
      itemChanged(other.itemChanged), count(other.count), message(other.message)
{
}

static __forceinline void WriteByte(Gff4::BlockRef &block, unsigned field, unsigned char value)
{
    block.SetUInt8(field, value);
}

// FUNCTION: 0x006B2470
void CCCreature::SaveToStruct(Gff4::BlockRef *saveBlock)
{
    Gff4::BlockRef &block = *saveBlock;
    if (!block.block)
        return;
    CCObject::SaveToStruct(&block);
    if (block.HasField(Gff4::FieldId::SavegameObjectImportance))
        block.SetInt32(Gff4::FieldId::SavegameObjectImportance, importance);
    {
        Gff4::Handle reference = block.GetReferenceField(Gff4::FieldId::SavegameCreatureStats);
        if (combatantType == 0)
        {
            Gff4::BlockRef child(0, 0, 0);
            if (reference.block)
            {
                if (reference.IsReferenceNull())
                    reference.AllocateReferenced();
                child = reference.ResolveReference();
            }
            else
            {
                child = block.GetStructField(Gff4::FieldId::SavegameCreatureStats);
            }
            if (child.block && stats.Get())
                (*stats.GetValueAddress())->SaveToStruct(&child);
        }
        else if (reference.block)
        {
            reference.SetReferenceNull();
        }
    }
    {
        int state = 0;
        int follower = 0;
        CCParty *party = g_clientExoApp->GetParty();
        if (party)
        {
            int inPool = party->IsInPartyPool(CGameObject_data.Get());
            if (inPool)
                state = party->ForScript_GetFollowerState(CGameObject_data.Get());
            follower = party->IsNonPartyFollower(CGameObject_data.Get());
        }
        if (block.HasField(Gff4::FieldId::SavegamePartyMembers))
        {
            char value = static_cast<char>(state);
            block.SetInt8(Gff4::FieldId::SavegamePartyMembers, value);
        }
        if (block.HasField(Gff4::FieldId::SavegamePartyMemberSubstate))
        {
            ECBase::ECHashMap<unsigned int, FollowerInfo> &followers = GetParty()->followerStates;
            if (followers.Contains(CGameObject_data.Get()))
            {
                FollowerInfo *info = followers.Find(CGameObject_data.Get());
                block.SetInt32(Gff4::FieldId::SavegamePartyMemberSubstate, info->substate);
                WriteByte(block, Gff4::FieldId::SavegamePartyMemberLocked, info->locked);
                WriteByte(block, Gff4::FieldId::SavegamePartyMemberFollow, info->followPartyLeader);
            }
            else
            {
                {
                    int zero = 0;
                    block.SetInt32(Gff4::FieldId::SavegamePartyMemberSubstate, zero);
                }
                WriteByte(block, Gff4::FieldId::SavegamePartyMemberLocked, 0);
                WriteByte(block, Gff4::FieldId::SavegamePartyMemberFollow, 1);
            }
        }
        if (block.HasField(Gff4::FieldId::SavegameTacticsHasTable))
        {
            bool hasTactics = tactics.Get() != 0;
            unsigned char value = hasTactics;
            block.SetUInt8(Gff4::FieldId::SavegameTacticsHasTable, value);
            if (hasTactics)
                tactics.Get()->Save(&block);
        }
        if (block.HasField(Gff4::FieldId::SavegameNonPartyMembers))
        {
            char value = static_cast<char>(follower);
            block.SetInt8(Gff4::FieldId::SavegameNonPartyMembers, value);
        }
        {
            unsigned group = groupId;
            block.SetUInt32(Gff4::FieldId::SavegameGroupID, group);
        }
        block.SetInt32(Gff4::FieldId::SavegameTeamID, teamId);
        if (block.HasField(Gff4::FieldId::SavegameObjectInteractionRadius))
            block.SetFloat(Gff4::FieldId::SavegameObjectInteractionRadius, interactionRadius);
        WriteByte(block, Gff4::FieldId::SavegameCreatureStealth, stealthMode);
        WriteByte(block, Gff4::FieldId::SavegameIsPlotGiver, isPlotGiver);
        WriteByte(block, Gff4::FieldId::SavegameCreatureIsGhost, ghost);
        if (block.HasField(Gff4::FieldId::SavegameCreatureIsStatue))
            WriteByte(block, Gff4::FieldId::SavegameCreatureIsStatue, isStatue != 0);
        if (block.HasField(Gff4::FieldId::SavegameCreatureItemsScaled))
            WriteByte(block, Gff4::FieldId::SavegameCreatureItemsScaled, equippedItemsScaled != 0);
        WriteByte(block, Gff4::FieldId::SavegameCreatureTrackable, trackable);
        WriteByte(block, Gff4::FieldId::SavegameCreatureRace, GetRacialType());
        if (block.HasField(Gff4::FieldId::SavegameCreatureInteractive))
            WriteByte(block, Gff4::FieldId::SavegameCreatureInteractive, interactive);
        WriteByte(block, Gff4::FieldId::SavegameCreatureControllable, controllable);

        if (block.HasField(Gff4::FieldId::SavegameCreatureClassRankList))
        {
            Gff4::BlockRef list;
            block.GetStructListField(&list, Gff4::FieldId::SavegameCreatureClassRankList);
            ECBase::ECDynArray<ClassRank *> ranks(*classRanks.GetValueAddress());
            unsigned count = 0;
            if (ranks.RawFirst())
                count = ranks.RawLast() - ranks.RawFirst();
            list.ResizeList(count);
            for (unsigned i = 0; i < count; ++i)
            {
                Gff4::BlockRef temp;
                const Gff4::BlockRef *__restrict src =
                    (list.GetStructListElement(&temp, i));
                Gff4::BlockRef child = *src;
                unsigned value = ranks[i]->classId.Get();
                child.SetUInt32(Gff4::FieldId::SavegameCreatureClassID, value);
                value = ranks[i]->rank.Get();
                child.SetUInt32(Gff4::FieldId::SavegameCreatureClassRank, value);
            }
        }
        equipment.Get()->Save(&block);
        if (!state)
            inventory.Get()->Save(&block);
    }
    block.SetUInt32(Gff4::FieldId::SavegameBodybagID, bodyBagId);
    {
        unsigned rankValue = rank.Get();
        block.SetUInt32(Gff4::FieldId::SavegameCreatureRank, rankValue);
    }
    if (block.HasField(Gff4::FieldId::SavegameObjectTreasureGroup))
        block.SetInt32(Gff4::FieldId::SavegameObjectTreasureGroup, treasureCategory);
    if (block.HasField(Gff4::FieldId::SavegameAppearance))
    {
        Gff4::BlockRef child = block.GetStructField(Gff4::FieldId::SavegameAppearance);
        appearance->SaveToStruct(&child);
    }
    if (block.HasField(Gff4::FieldId::SavegameDefaultSoundSet))
        block.SetStringById(Gff4::FieldId::SavegameDefaultSoundSet, &soundSetName_988);
    if (block.HasField(Gff4::FieldId::SavegamePlayerSoundSet))
        block.SetStringById(Gff4::FieldId::SavegamePlayerSoundSet, &soundSetName);
    if (block.HasField(Gff4::FieldId::SavegamePlayerPortraitPitch))
        block.SetFloat(Gff4::FieldId::SavegamePlayerPortraitPitch, portraitProperties.Get()->f58);
    if (block.HasField(Gff4::FieldId::SavegamePlayerPortraitYaw))
        block.SetFloat(Gff4::FieldId::SavegamePlayerPortraitYaw, portraitProperties.Get()->f5c);
    if (block.HasField(Gff4::FieldId::SavegamePlayerPortraitDistance))
        block.SetFloat(Gff4::FieldId::SavegamePlayerPortraitDistance, portraitProperties.Get()->f60);
    if (block.HasField(Gff4::FieldId::SavegamePlayerPortraitPositionH))
        block.SetFloat(Gff4::FieldId::SavegamePlayerPortraitPositionH, portraitProperties.Get()->f64);
    if (block.HasField(Gff4::FieldId::SavegamePlayerPortraitPositionV))
        block.SetFloat(Gff4::FieldId::SavegamePlayerPortraitPositionV, portraitProperties.Get()->f68);
    if (block.HasField(Gff4::FieldId::SavegamePlayerPortraitTint))
    {
        float tint = portraitProperties.Get()->portraitTint.Get();
        block.SetFloat(Gff4::FieldId::SavegamePlayerPortraitTint, tint);
    }
    if (block.HasField(Gff4::FieldId::SavegamePlayerPortraitExpression))
        block.SetFloat(Gff4::FieldId::SavegamePlayerPortraitExpression, portraitProperties.Get()->expressionTime);
    WriteByte(block, Gff4::FieldId::SavegameCreatureCanChangeEquipment, canChangeEquipment.Get() != 0);
    if (block.HasField(Gff4::FieldId::SavegameCreatureShowAsAllyOnMap))
    {
        char ally = showAsAllyOnMap.Get();
        block.SetInt8(Gff4::FieldId::SavegameCreatureShowAsAllyOnMap, ally);
    }
    if (block.HasField(Gff4::FieldId::SavegameCreatureMinimizedSkillHeaderList))
    {
        Gff4::BlockRef list;
        block.GetStructListField(&list, Gff4::FieldId::SavegameCreatureMinimizedSkillHeaderList);
        ECBase::ECDynArray<SmartData::Attribute<short> > &headers = *minimizedSkillHeaders.GetValueAddress();
        unsigned count = headers.InlineSize();
        list.ResizeList(count);
        for (unsigned i = 0; i < count; ++i)
        {
            Gff4::BlockRef temp;
            const Gff4::BlockRef *__restrict src =
                (list.GetStructListElement(&temp, i));
            Gff4::BlockRef element = *src;
            short value = headers[i].Get();
            element.SetSint16(Gff4::FieldId::SavegameCreatureAbilityHeaderID, value);
        }
    }
    if (block.HasField(Gff4::FieldId::SavegameCreatureMinimizedTalentHeaderList))
    {
        Gff4::BlockRef list;
        block.GetStructListField(&list, Gff4::FieldId::SavegameCreatureMinimizedTalentHeaderList);
        ECBase::ECDynArray<SmartData::Attribute<short> > &headers = *minimizedTalentHeaders.GetValueAddress();
        unsigned count = headers.InlineSize();
        list.ResizeList(count);
        for (unsigned i = 0; i < count; ++i)
        {
            Gff4::BlockRef temp;
            const Gff4::BlockRef *__restrict src =
                (list.GetStructListElement(&temp, i));
            Gff4::BlockRef element = *src;
            short value = headers[i].Get();
            element.SetSint16(Gff4::FieldId::SavegameCreatureAbilityHeaderID, value);
        }
    }
    if (block.HasField(Gff4::FieldId::SavegameCreatureHeartbeatInterval))
        block.SetFloat(Gff4::FieldId::SavegameCreatureHeartbeatInterval, heartbeatPeriod);
    if (block.HasField(Gff4::FieldId::SavegameCreatureRoamCenter))
        block.SetVector3(Gff4::FieldId::SavegameCreatureRoamCenter, &roamCenter);
    if (block.HasField(Gff4::FieldId::SavegameCreatureRoamRadius))
        block.SetFloat(Gff4::FieldId::SavegameCreatureRoamRadius, roamDistance);
    if (block.HasField(Gff4::FieldId::SavegameCreaturePoolName))
    {
        block.SetStringById(Gff4::FieldId::SavegameCreaturePoolName, &creaturePoolRef.GetName());
    }
    if (block.HasField(Gff4::FieldId::SavegameCreaturePoolAvailable))
        WriteByte(block, Gff4::FieldId::SavegameCreaturePoolAvailable, creaturePoolRef.GetAvailable());
    if (block.HasField(Gff4::FieldId::SavegameCreatureNoPermDeath))
    {
        unsigned char value = noPermanentDeath;
        block.SetUInt8(Gff4::FieldId::SavegameCreatureNoPermDeath, value);
    }
    {
        const unsigned &decayField = Gff4::FieldId::SavegameCreatureTimeSinceDeath;
        if (block.HasField(decayField))
            block.SetInt32(decayField, decayTime);
    }
}

// FUNCTION: 0x006B2F70
int CCCreature::RefreshTriggerMembership(const Math::Vector4f *oldPos, const Math::Vector4f *newPos)
{
    CCArea *area = Area();
    if (area == 0)
    {
        return 0;
    }
    ECBase::ECDynArray<unsigned int> ids(0);
    int result = 0;
    int oldCount = 0u < triggerSet.InlineSize();
    int gotAreas = 0;
    if (IsActive() && !IsDead())
    {
        gotAreas = area->GetAreasOfEffectAffecting(*newPos, ids);
    }
    if (oldCount != 0 || gotAreas)
    {
        if (UpdateTriggerSet(&ids) == 1)
        {
            triggerSet = ids;
            result = 1;
        }
    }
    return result;
}

// FUNCTION: 0x006B3070
int CCCreature::ReattachAreasOfEffect(const Math::Vector4f *position, unsigned int areaId)
{
    CCArea *area = g_clientExoApp->GetAreaById(areaId);
    ECBase::ECDynArray<unsigned int> local(0);
    int result = 0;
    int hasTriggers = 0 < triggerSet.size();
    if (area == 0 || !IsActive() || IsDead())
    {
        areaId = 0;
    }
    else
    {
        areaId = area->GetAreasOfEffectAffecting(*position, local);
        if (!IsInConversation())
        {
            for (unsigned int index = 0; index < ownedAreasOfEffect.size(); ++index)
            {
                CCAreaOfEffectObject *obj =
                    g_clientExoApp->GetAreaOfEffectObjectById(ownedAreasOfEffect[index]);
                if (obj != 0)
                {
                    obj->ReattachToOwner(area, position);
                    local.FindOrAppend(*ownedAreasOfEffect.At(index));
                }
            }
        }
    }
    if ((hasTriggers || areaId != 0) && UpdateTriggerSet(&local) == 1)
    {
        triggerSet = local;
        result = 1;
    }
    if (movementController.state == 0)
    {
        MovementPath *path = movementController.path;
        if (path != 0)
        {
            if (IsActive())
                PlaceObstacle();
            else
                path->LiftObstacle();
        }
    }
    return result;
}

// FUNCTION: 0x006B3240
void CCCreature::AddPerceived(CCCreature *other, bool flag)
{
    if (!flag)
    {
        unsigned long id = other->CGameObject_data.Get();
        perceivedIds.Insert(id);
    }
    SendPerceptionAppear(other, 0, 0);
    g_clientExoApp->GetParty();
    if (IsActivePartyMember() && other != 0)
    {
        other->seenByParty = 1;
    }
}

// FUNCTION: 0x006B32A0
int CCCreature::TriggerPerception(unsigned long targetId, bool partyMember, CCArea *area, CRoom *room,
                                  const Math::Vector4f &position)
{
    if (targetId != CGameObject_data.Get())
    {
        unsigned int id = targetId;
        if (!perceivedIds.Contains(&targetId))
        {
            if (CanPerceive(id, area, room, &position.x))
            {
                CCCreature *other = g_clientExoApp->GetCreatureById(id);
                if (other != 0)
                {
                    *reinterpret_cast<unsigned char *>(&targetId) =
                        static_cast<unsigned char>(other->IsStealthedHostileTo(CGameObject_data.Get()));
                    AddPerceived(other, *reinterpret_cast<bool *>(&targetId));
                }
                return other ? 1 : (other - static_cast<CCCreature *>(0));
            }
        }
    }
    return 0;
}

// FUNCTION: 0x006B3330
ECBase::ECDynArray<unsigned int> CCCreature::ForScript_GetPerceivedCreatureList(int mode)
{
    ECBase::ECDynArray<unsigned int> result;
    DefaultSet<unsigned long>::Iterator it;
    unsigned int id = perceivedIds.Begin(it);
    while (it.second)
    {
        if (mode == 1)
        {
            if (IsHostileTo(id) == 1)
                result.push_back(id);
        }
        else if (mode == 0)
        {
            result.push_back(id);
        }
        id = perceivedIds.Next(it);
    }
    return result;
}

// FUNCTION: 0x006B3410
ItemMove CCCreature::TakeItemsByTag(ECBase::ECString *tag, int n)
{
    ItemMove taken = (*inventory.GetValueAddress())->RemoveByTag(*tag, n);
    if (taken.count < n)
    {
        ItemMove rest =
            (*equipment.GetValueAddress())->RemoveByTag(*tag, n - taken.count);
        return rest;
    }
    return taken;
}

typedef SmartData::Attribute<int> ItemProperty;

// FUNCTION: 0x006B3540
void CCCreature::ForScript_RemoveItemProperty(CCItem *self, unsigned int propertyId)
{
    CCItem *item = self;
    ECBase::ECDynArray<ItemProperty> properties(*item->properties.GetValueAddress());
    int index;
    {
        ItemProperty property(*(int *)&(self = (CCItem *)propertyId));
        index = properties.IndexOf(property);
    }
    if (index != -1)
    {
        const bool wasCurrent = item->IsCurrentVfxProperty(propertyId);
        item->RemovePropertyEffects(this, index);
        item->RemoveProperty(propertyId);
        if (wasCurrent)
        {
            item->ApplyLastOnHitPropertyVfx(item);
        }
    }
}

// FUNCTION: 0x006B3620
void CCCreature::SEffectsHolder_OnDeath()
{
    LookAt *look = GetLookAt();
    look->ResetToNeutralNoRestart();
    movementController.HardStop();
    if (GetDecayBehaviour() != 2)
    {
        if (Movement() != 0)
        {
            Movement()->LiftObstacle();
        }
    }
    if (GetArea() != 0)
    {
        RefreshTriggerMembership(&position, &position);
    }
    UpdateAILevel();
}

// FUNCTION: 0x006B3690
void CCCreature::SEffectsHolder_OnRevive()
{
    LookAt *lookAt = GetLookAt();
    lookAt->Enable();
    PlaceObstacle();
    CreatePhysicsController(-1.0f, -1.0f);
    UpdateAILevel();
}

// FUNCTION: 0x006B36D0 stdext::_Hash<ECString,Resources>::insert
template __declspec(noinline) std::pair<CCCreature::SoundSetMap::iterator, bool> CCCreature::SoundSetMap::_Mybase::
    insert(const CCCreature::SoundSetMap::value_type &);

// FUNCTION: 0x006B3C80 SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006B3D00 SmartData::Attribute<ECBase::ECDynArray<ClassRank *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006B3D80 SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006B3E00 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x006B3E80 ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >

// FUNCTION: 0x006B3F00 ECBase::ECDynArray<TintBlock>::ECDynArray<TintBlock>

// FUNCTION: 0x006B3F80 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Set

// FUNCTION: 0x006B3FC0 ChunkPool<ChunkRecord8>::Grow
// LockedQueue's constructor (0x006B9CB0) inlines the pool constructor.
template <>
__forceinline ChunkPool<ChunkRecord8>::ChunkPool(unsigned int count)
    : chunks(0), records(0), usedCount(0), mutex(false, 0)
{
    if (count > 0)
        Grow(count);
}

// FUNCTION: 0x006B4070
void CCCreature::InitMembers()
{
    RegisterClass();
    playerSteering = new PlayerSteering(this);
    appearance = new CAppearance;
    appearanceSnapshot = 0;
    pendingAppearance = 0;
    placed = 1;
    subActionProgress = 0;
    surfaceSoundRow = 0;
    weaponTrailsEnabled = 0;
    userSelected.Set(false);
    seenByParty = 0;
    isPlotGiver = 0;
    canLevelUp.Set(false);
    unk7D8 = 200000;
    unk7DC = 0;
    unk7E4 = 0;
    package = 0;
    packageAI = 0;
    charType = 255;
    stealthMode = 0;
    offHandSwingSound = new SoundEventInstance;
    mainHandSwingSound = new SoundEventInstance;
    alternatingSoundA = new SoundEventInstance;
    alternatingSoundB = new SoundEventInstance;
    soundEmitter.AttachInstance(offHandSwingSound);
    soundEmitter.AttachInstance(mainHandSwingSound);
    soundEmitter.AttachInstance(alternatingSoundB);
    soundEmitter.AttachInstance(alternatingSoundA);
    mainHandSoundMaterial = -1;
    offHandSoundMaterial = -1;
    soundMovementState = 0;
    vel9F0 = Math::Vector4f(0.0f, 0.0f, 0.0f);
    vegetationSoundDistance = 1.0f;
    updateTimer = 0.0f;
    stats.Set(new CCCreatureStats(this));
    unsigned int i = 0;
    if (CreatureProperties::s_defaultPropertyCount > 0)
    {
        ECBase::ECDynArray<CCreatureAttribute *> *a = attributes.GetValueAddress();
        do
        {
            a->push_back(new CCreatureAttribute);
            ++i;
        } while (i < CreatureProperties::s_defaultPropertyCount);
    }
    equipment.Set(new Equipment(this));
    inventory.Set(new Inventory(InventoryOwnerId(this), 9, 12));
    combatData = new CCCombatData;
    treasureCategory = 0;
    combatantType = 0;
    unkC10 = 0;
    unkC14 = 0;
    noPermanentDeath = 0;
    if (g_clientExoApp)
    {
        Pathfinding::World *world = g_clientExoApp->pathfindingWorld;
        _ReadWriteBarrier();
        InitMovementWorld(movementController, world);
    }
    stealthRadius = 3.0f;
    playerId = -1;
    charType = 0;
    stealthMode = 0;
    unkC50 = 0;
    spawnEventSent = 0;
    unkC5C = 255;
    loading = 0;
    {
        DefaultSet<unsigned long> empty(0xFFFFFFFFUL);
        perceivedIds = empty;
    }
    SetCombatState(0);
    if (g_clientExoApp)
    {
        OnPositionChanged(&position, 0);
        OnOrientationChanged();
    }
    approachTimerActive = false;
    approachTimer = 0;
    portraitProperties.Set(new PortraitProperties);
    effectsDirty = true;
    abilityUpkeepCost.Set(0.0f);
    AddNamedMember(L"IsCreature", &isCreature);
    AddNamedMember(L"Description", &description);
    AddNamedMember(L"Rank", &rank);
    AddNamedMember(L"Portrait", &portrait);
    AddNamedMember(L"PortraitProperties", &portraitProperties);
    AddNamedMember(L"IsHostile", &isHostile);
    AddNamedMember(L"IsInParty", &isInParty);
    AddNamedMember(L"IsDead", &isDeadAttribute);
    AddNamedMember(L"Attributes", &attributes);
    AddNamedMember(L"ClassRanks", &classRanks);
    AddNamedMember(L"HeroicStats", &heroicStats);
    AddNamedMember(L"HeroicPartyStats", &heroicPartyStats);
    AddNamedMember(L"FloatyType", &floatyType);
    AddNamedMember(L"CombatTarget", &combatTarget);
    AddNamedMember(L"EffectList", &effectList);
    AddNamedMember(L"Paralyzed", &paralyzed);
    AddNamedMember(L"Poisoned", &poisoned);
    AddNamedMember(L"CanChangeEquipment", &canChangeEquipment);
    AddNamedMember(L"IsSummonedCreature", &isSummonedCreature);
    AddNamedMember(L"SummonedCreatureID", &summonedCreatureId);
    AddNamedMember(L"Stats", &stats);
    AddNamedMember(L"Equipment", &equipment);
    AddNamedMember(L"ActiveWeaponSet", &equipment.Get()->activeWeaponSet);
    AddActionProgressMember(this, L"ActionProgress", GetOrCreateSubActionProgress());
    AddNamedMember(L"Tactics", &tactics);
    AddNamedMember(L"UserSelected", &userSelected);
    AddNamedMember(L"CanLevelUp", &canLevelUp);
    AddNamedMember(L"PortraitLevelUp", &canLevelUp);
    AddNamedMember(L"InCombat", &inCombatAttribute);
    AddNamedMember(L"EquipmentLayout", &equipmentLayout);
    AddNamedMember(L"CanSwitchWeaponSets", &canSwitchWeaponSets);
    AddNamedMember(L"CurrentAction", &currentAction);
    AddNamedMember(L"CurrentActionIcon", &currentActionIcon);
    AddNamedMember(L"PendingAction", &pendingAction);
    AddNamedMember(L"PendingActionIcon", &pendingActionIcon);
    AddNamedMember(L"ShowAsAllyOnMap", &showAsAllyOnMap);
    AddNamedMember(L"MinimizedSkillHeaders", &minimizedSkillHeaders);
    AddNamedMember(L"MinimizedTalentHeaders", &minimizedTalentHeaders);
    AddNamedMember(L"AbilityUpkeepCost", &abilityUpkeepCost);
    vf68();
}

// FUNCTION: 0x006B5740
void CCCreature::PlaySoundSet(int entry, float chance, bool force)
{
    int selected = 0;
    ECBase::ECString *name = &soundSetName;
    if (entry == 0x12)
        force = true;

    AnimBase *anim = GetAnimation();
    if ((!force && anim && anim->IsVoicePlaying()) || name->empty())
        return;

    ECBase::ECString tableName;
    ECBase::ECString entriesName;
    ECBase::ECString::Format(&tableName, L"sst_%ls", name->c_str());
    ECBase::ECString::Format(&entriesName, L"sse_%ls", name->c_str());

    CRules *rules = g_rules;
    GdaStore *store = rules->gdaStore;
    C2DASource *table = store->FindTableByName(&tableName);
    if (table)
    {
        int count = 0;
        table->GetIntByRowId(entry, 0x1bd4c5a2, &count);
        if (count > 0)
        {
            rules = g_rules;
            store = rules->gdaStore;
            C2DASource *entriesTable = store->FindTableByName(&entriesName);
            if (entriesTable && entriesTable->GetIntByRowId(entry * 100, 0xd7bb7367, &selected))
            {
                if (count > 1)
                {
                    selected = SoundManager::Get()->PickRandomSoundSetEntry(*name, entry);
                    if (selected <= 0)
                    {
                        ECBase::ECDynArray<int> entries(0u);
                        for (int i = 0; i < count; ++i)
                        {
                            int line = -1;
                            if (entriesTable->GetIntByRowId(entry * 100 + i, 0xd7bb7367, &line))
                                entries.push_back(line);
                        }
                        if (entries.size() == static_cast<unsigned>(count))
                        {
                            SoundManager::Get()->AddSoundSetEntries(*name, entry, &entries);
                            selected = SoundManager::Get()->PickRandomSoundSetEntry(*name, entry);
                        }
                    }
                }
                if (selected > 0)
                {
                    float value = 0.0f;
                    if (chance == 0.0f)
                    {
                        if (!disable2daProbabilities)
                        {
                            C2DASource *settings = g_rules->gdaStore->FindTable(0x8a);
                            if (settings && settings->GetFloatByRowId(entry, 0xa3000ead, &value))
                                chance = value;
                            int scale = 1;
                            settings->GetIntByRowId(entry, 0x6ddd6b8b, &scale);
                            if (scale > 0)
                            {
                                C2DASource *scaleTable = g_rules->gdaStore->FindTable(0x119);
                                if (scaleTable)
                                {
                                    float factor = 1.0f;
                                    if (scaleTable->GetFloatByRowId(count, 0x29f4e2fb, &factor))
                                        chance *= factor;
                                }
                            }
                        }
                        else
                        {
                            chance = 1.0f;
                        }
                    }
                    if (chance > 0.0f)
                    {
                        float random = static_cast<float>(RandomBelow(100) + 1) / 100.0;
                        if (random <= chance)
                            PlaySoundSetVoice(selected, force);
                        else
                            IsLogSuppressed();
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x006B5B30
void CCCreature::ApplyAnimationTree(int kind, const ECBase::ECString *name, bool flag)
{
    int clipId;
    if (!name->empty())
    {
        if (kind == 0 || kind == 1)
        {
            animBase->AddTree(*name, 0xf);
            if (kind == 1)
            {
                animBase->SetBlendTreePriority(name, 0);
            }
            if (flag)
            {
                temporaryAnimationTrees.FindOrAppend(*name);
            }
        }
        else if (kind == 2)
        {
            clipId = GetPlayingAnimation();
            ECBase::ECString rootName;
            const ECBase::ECString *root = animBase->GetClipRootTreeName(clipId);
            if (root != 0)
            {
                rootName = *root;
            }
            animBase->RemoveTree(name, 0xf);
            ECBase::ECString treeName(*name);
            if (treeName.EndsWithNoCase(L".anb", 4))
            {
                treeName.resize(treeName.size() - 4);
            }
            if (rootName == treeName)
            {
                if (IsAnimationLooping(clipId))
                    Play(clipId, 1.0f, -2.0f, 1);
                else
                    Play(1, 1.0f, -2.0f, 1);
            }
        }
        GetLookAt()->StartPartClips();
    }
}

// FUNCTION: 0x006B5D00
void CCCreature::RemoveTemporaryAnimationTrees()
{
    for (unsigned int index = 0; index < temporaryAnimationTrees.InlineSize(); ++index)
    {
        ApplyAnimationTree(2, &temporaryAnimationTrees[index], false);
    }
    temporaryAnimationTrees.Clear(false);
}

// FUNCTION: 0x006B5D90
void CCCreature::SetActive(unsigned char on)
{
    if (!on)
    {
        if (GetParty() != 0)
        {
            if (GetParty()->IsInParty(CGameObject_data.Get()))
            {
                deactivationPending = 0;
                return;
            }
        }
    }
    else
    {
        if (active != 0 && deactivationPending != 0)
        {
            deactivationPending = 0;
            return;
        }
    }

    bool changed = (active != on);
    CCObject::SetActive(on);

    syncAlign.SetRate(0.0f);
    syncAlign.StopPartnerRate();

    MovementPath *mp = Movement();
    if (mp != 0)
    {
        if (on)
        {
            PlaceObstacle();
        }
        else
        {
            mp->LiftObstacle();
        }
    }

    if ((g_clientExoApp == 0 ||
         static_cast<unsigned char>(
             g_clientExoApp->gameModeController->currentModeObject->ShouldShowSelectionRings())) &&
        on)
    {
        SetSelectionVfx(selectionVfxRow, true);
    }
    else
    {
        SetSelectionVfx(0, false);
    }

    if (GetArea() != 0)
    {
        RefreshTriggerMembership(&position, &position);
    }

    if (creaturePoolRef.ptr != 0 && !on && appearance->decapitated == 0)
    {
        creaturePoolRef.SetAvailable(1);
    }

    if (changed)
    {
        if (on)
        {
            CreatePhysicsController(-1.0f, -1.0f);
        }
        else
        {
            DestroyPhysicsController();
        }
    }
}

// FUNCTION: 0x006B5EF0
void CCCreature::OnPositionChanged(const Math::Vector4f *oldPos, int flag)
{
    struct
    {
        int placed;
        int creatureId;
    } state;
    Math::Vector4f controllerPosition;
    Math::Vector4f targetPosition;
    if (physicsController != 0 && !manualPlacement && !snappingToGround)
    {
        physicsController->GetDebugPosition(&controllerPosition);
        controllerPosition.z = controllerPosition.z - controllerCenterY;
        float distanceSquared = Math::Vector4f::DistanceSquared(&position, &controllerPosition);
        if (static_cast<double>(distanceSquared) > static_cast<double>(0.05f) || static_cast<unsigned char>(flag) != 0)
        {
            if (g_clientExoApp == 0 || g_clientExoApp->gameModeController->currentMode == 9)
            {
                targetPosition.x = position.x;
                targetPosition.y = position.y;
                targetPosition.z = position.z + controllerCenterY;
                physicsController->SetPosition(&targetPosition.x);
            }
            else
            {
                SnapToGround(false);
            }
        }
    }
    CCObject::OnPositionChanged(oldPos, flag);
    UpdateRoom();
    Math::Vector4f *pos = &position;
    state.placed = 0;
    CCArea *area = GetArea();
    if (area != 0)
    {
        if (room != 0)
        {
            state.placed = (room->seenState == 1);
        }
        state.creatureId = CGameObject_data.Get();
        if (g_clientExoApp->GetControlledCreatureId() == state.creatureId && area->exploredMap != 0)
        {
            area->exploredMap->MarkPosition(&pos->x);
        }
    }
    unsigned char soundRow = 0;
    int lightSubset = -1;
    if (area != 0)
    {
        __declspec(align(16)) Location loc;
        loc.orientation.x = 0.0f;
        loc.orientation.y = 0.0f;
        loc.orientation.z = 0.0f;
        loc.areaId = area->CGameObject_data.Get();
        loc.position.v = pos->v;
        g_clientExoApp->pathfindingWorld->GetCellData(&loc, &soundRow, &lightSubset);
        surfaceSoundRow = soundRow;
        Movement()->LiftObstacle();
        PlaceObstacle();
    }
    SetLightSubsetIndex(lightSubset);
    if (CGameObject_data.Get() == g_clientExoApp->GetControlledCreatureId())
    {
        g_graphics->SetPlayerPosition(pos);
    }
    if (placed != state.placed)
    {
        placed = state.placed;
    }
    MarkPlacementDirty(false);
    UpdateVegetationSound(0);

    if (static_cast<unsigned char>(flag) == 0)
    {
        RefreshTriggerMembership(oldPos, pos);
    }
    UpdateCoarseSelectionActor();
}

// FUNCTION: 0x006B6120
void CCCreature::ForScript_SetClassRank(int classId, unsigned int rank)
{
    ECBase::ECDynArray<ClassRank *> *arr = classRanks.GetValueAddress();
    unsigned int count = arr->InlineSize();
    unsigned int index = 0;
    while (index < count)
    {
        ClassRank *cur = (*arr)[index];
        if (cur != 0)
        {
            if ((int)cur->classId.Get() == classId)
            {
                if (rank != 0)
                    cur->rank.Set(rank);
                else
                {
                    delete (*arr)[index];
                    arr->RemoveAt(index);
                }
                goto done;
            }
        }
        index = index + 1;
    }

    {
        unsigned int value = rank;
        ClassRank *__restrict created;
        if (value != 0)
        {
            created = new ClassRank();
            AddClassRank(arr, created, created, classId, value);
        }
    }
done:
    classRanks.NotifyObservers();
}

// FUNCTION: 0x006B6290
bool CCCreature::PlayAnimationEventSound(AnimEvent *event)
{
    if (event == 0)
        return false;
    unsigned int key[4] = {0};
    const unsigned id = event->type;
    SoundPlayParams params;

    switch (id)
    {
    case 0x11:
        if (!BuildMovementSoundKey(event, key))
            return false;
        break;
    case 0xe:
        if (!BuildFootDownSoundKey(event, key))
            return false;
        break;
    default:
        return false;
    case 0x12:
        MakeBodyfallSoundKey(key);
        break;
    case 10:
        BuildProjectileFireSoundKey(event, key);
        break;
    case 9:
        BuildProjectileLoadSoundKey(event, key);
        break;
    case 0x13:
        BuildSwishSoundKey(event, key);
        break;
    case 3:
        BuildEquipSoundKey(event, key, true);
        break;
    case 4:
        BuildEquipSoundKey(event, key, false);
        break;
    case 5:
        BuildUnequipSoundKey(event, key, true);
        break;
    case 6:
        BuildUnequipSoundKey(event, key, false);
        break;
    case 7:
        MakeAbilityCastSoundKey(event, key);
        break;
    case 1:
        BuildAttackImpactSoundKey(event, key);
        break;
    case 0x14:
    case 0x1c: {
        const wchar_t *value = event->value;
        ECBase::ECString path(value);
        if (!path.empty())
        {
            params.flags = 4;
            params.cutscene = 1;
            SoundManager::Get()->PlayOnEmitter(&path, &soundEmitter, &params);
        }
        return true;
    }
    }

    ECBase::ECDynArray<ECBase::ECString> paths(0u);
    SoundManager::Get()->LookupSoundEventPaths(id, &paths, key);
    bool useSurfaceInstance = false;
    if (field950 == 0x9378fa6au)
        useSurfaceInstance = true;

    for (unsigned int index = 0; index < paths.size(); ++index)
    {
        FMOD::Event *handle = 0;
        switch (id)
        {
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 9:
        case 10:
        case 0x13:
        case 0x15:
            if (IsControlled())
                SoundManager::Get()->PlayOnEmitter(paths.At(index), &soundEmitter2, ControlledPlaybackParams(params));
            else
                SoundManager::Get()->PlayOnEmitter(paths.At(index), &soundEmitter2, 0);
            break;
        default:
            if (IsControlled())
                SoundManager::Get()->PlayOnEmitter(paths.At(index), &soundEmitter, ControlledPlaybackParams(params));
            else
                SoundManager::Get()->PlayOnEmitter(paths.At(index), &soundEmitter, 0);
            break;
        case 0xe:
            if (useSurfaceInstance)
            {
                SoundEventInstance *inst = new SoundEventInstance;
                if (inst->Resolve(*paths.At(index), false, false, 0))
                {
                    {
                        ECBase::ECString parameterName(L"walk/run");
                        inst->SetParameter(parameterName, walkRunBlend, false);
                    }
                    inst->PinProject(false);
                    soundEmitter.AttachInstance(inst);
                    if (inst->Start(0, true))
                        break;
                    {
                        SoundEventInstance *attached = inst;
                        soundEmitter.instances.RemoveValue(attached);
                    }
                }
                delete inst;
            }
            else
            {
                DWORD now = GetTickCount();
                if (SwingIsMainHand(event))
                {
                    if (now - 560u > mainHandSwingSoundTime)
                    {
                        if (PlayMovementSoundInstance(mainHandSwingSound, paths.At(index), &handle))
                            mainHandSwingSoundTime = now;
                    }
                }
                else if (now - 560u > offHandSwingSoundTime)
                {
                    if (PlayMovementSoundInstance(offHandSwingSound, paths.At(index), &handle))
                        offHandSwingSoundTime = now;
                }
            }
            break;
        case 0x11: {
            DWORD now = GetTickCount();
            if (now - 260u > alternatingSoundTime)
            {
                if (alternatingSoundUsesA)
                {
                    if (PlayMovementSoundInstance(alternatingSoundA, paths.At(index), &handle))
                    {
                        alternatingSoundTime = now;
                        alternatingSoundUsesA = !alternatingSoundUsesA;
                    }
                }
                else
                {
                    if (PlayMovementSoundInstance(alternatingSoundB, paths.At(index), &handle))
                    {
                        alternatingSoundTime = now;
                        alternatingSoundUsesA = !alternatingSoundUsesA;
                    }
                }
            }
            break;
        }
        }
        AnimBase *anim = GetAnimation();
        if (anim != 0)
        {
            const wchar_t *name = event->name;
            ECBase::ECString clipName(name);
            anim->KeepClipEventHandle(clipName, handle);
        }
    }
    return true;
}

// FUNCTION: 0x006B6880
void CCCreature::UpdateController(float dt, const Math::Vector4f *pos)
{
    Math::Vector4f diff;
    static unsigned char s_noControllerMove;
    if (physicsController != 0 && s_noControllerMove == 0)
    {
        if (!physicsController->GetCollision(1))
        {
            SetPosition(pos, false);
            return;
        }
        diff.v = _mm_sub_ps(pos->v, position.v);
        diff.z = 0.0f;
        RefreshGroundCache();
        Math::Vector4f ground;
        ground.x = groundVector.x;
        ground.y = groundVector.y;
        ground.z = groundVector.z;
        double groundZ = ground.z;
        float threshold = (float)cos(1.0471967458724976);
        threshold = (float)(threshold + 0.0000009999999974752427);
        if (groundZ < threshold)
        {
            float nextSpeed = (float)(dt * 5.0 + slopeSlideSpeed);
            slopeSlideSpeed = nextSpeed;
            if (nextSpeed > 20.0)
                slopeSlideSpeed = 20.0f;
            if (slopeSlideSpeed > 0.01f)
            {
                ground.z = 0.0f;
                Math::Vector4f normal;
                ground.v = Vector3::Normalized(&normal, &ground)->v;
                void *slide =
                    Vector3::Scale3(&ground, (const float *)Vector3::Scale3(&normal, &ground.x, dt), slopeSlideSpeed);
                diff.v = _mm_add_ps(_mm_load_ps((float *)slide), diff.v);
            }
        }
        else
        {
            float &speed = slopeSlideSpeed;
            float damping = (float)(1.0 - dt * 3.0);
            if (damping > 0.9f)
                damping = 0.9f;
            else if (damping < 0.1f)
                damping = 0.1f;
            speed = damping * speed;
        }
        diff.z = DAT_00B0F274;
        unsigned int flags = 0x2011134;
        Math::Vector4f controllerPosition;
        unsigned int collisionFlags;
        physicsController->GetDebugPosition(&controllerPosition);
        physicsController->Move(diff, 0x2011134, DAT_00B0F278, collisionFlags, 1.0f, &flags);
        if (physicsController->IsCollidingUp())
        {
            physicsController->SetPosition(&controllerPosition.x);
            physicsController->SetStepOffset(0.0f);
            physicsController->Move(diff, 0x2011134, DAT_00B0F278, collisionFlags, 1.0f, &flags);
            physicsController->SetStepOffset(0.5f);
        }
        SyncPositionFromController();
        return;
    }
    if (appearance != 0 && GetArea() != 0)
    {
        diff.x = pos->x;
        diff.y = pos->y;
        diff.z = pos->z;
        float radius = appearance->radius;
        if (GetArea()->WalkLine(position, diff, radius, GetHeight(0), 0) == 1)
        {
            SnapToGround(&diff);
            SetPosition(&diff, false);
        }
    }
}

// FUNCTION: 0x006B6BC0
void CCCreature::SetLocation(CCArea *area, const Math::Vector4f *position, int flag)
{
    if (area != 0)
    {
        if (GetArea() != area)
        {
            if (spawnEventSent == 0)
            {
                if (IsEventEnabled(ScriptConst::EVENT_TYPE_SPAWN) == 1)
                {
                    CScriptEvent *ev = new CScriptEvent();
                    ev->type = ScriptConst::EVENT_TYPE_SPAWN;
                    int a = CGameObject_data.Get();
                    int b = CGameObject_data.Get();
                    AIMaster *ai = g_clientExoApp->aiMaster;
                    ai->AddEventDeltaTime(0, 0, b, a, 10, ev);
                }
            }
            spawnEventSent = 1;
        }
    }
    CCObject::SetLocation(area, position, flag);
    for (unsigned int i = 0; i < ownedAreasOfEffect.size(); ++i)
    {
        unsigned int *p = &ownedAreasOfEffect[i];
        CGameObject *o = g_clientExoApp->GetGameObjectById(*p);
        if (o != 0)
        {
            if (o->AsAreaOfEffectObject() != 0)
            {
                CCObject *effect = o->AsAreaOfEffectObject();
                effect->SetLocation(area, position, 0);
            }
        }
    }
    SetupMovementPath();
    ReattachAreasOfEffect(position, area->CGameObject_data.Get());
    int id = CGameObject_data.Get();
    if (id == g_clientExoApp->GetControlledCreatureId())
    {
        CCArea *a = Area();
        if (a != 0)
        {
            IRoomLayout *room = a->RoomAt(&this->position);
            a->SetFocusObject(room);
        }
    }
    CCArea *cur = GetArea();
    if (cur != 0 && cur->scene != 0)
    {
        if (cur->scene->GetPhysicsScene(0) != 0 && appearance->GetAppearanceType() != 0)
        {
            float neg1 = -1.0f;
            CreatePhysicsController(neg1, neg1);
            OnPositionChanged(position, true);
        }
    }
    SetSelectionVfx(selectionVfxRow, true);
    SetEquippedItemsEffectsActive(true);
    if (area != 0 && creaturePoolRef.ptr != 0)
    {
        area->AddPooledObject(creaturePoolRef.GetName(), CGameObject_data.Get());
    }
    mapIconPosition.v = this->position.v;
}

// FUNCTION: 0x006B6E60
void CCCreature::RemoveFromArea()
{
    unsigned int id = CGameObject_data.Get();
    CAmbientDialogManager::Get()->Clear(id, false, 1);
    MovementPath *mp = Movement();
    if (mp != 0)
    {
        mp->Clear();
    }
    CCArea *area = GetArea();
    if (area != 0)
    {
        area->RemoveFromCreatureTree(this);
        ForScript_ClearAllCommands(true, false);
    }
    Math::Vector4f p;
    p.x = 0.0f;
    p.y = 0.0f;
    p.z = 0.0f;
    ReattachAreasOfEffect(&p, -1);
    for (unsigned int i = 0; i < ownedAreasOfEffect.InlineSize(); ++i)
    {
        CCObject *o = g_clientExoApp->GetAreaOfEffectObjectById(ownedAreasOfEffect[i]);
        if (o != 0)
        {
            o->RemoveFromArea();
        }
    }
    DestroyPhysicsController();
    SetEquippedItemsEffectsActive(false);
    CCObject::RemoveFromArea();
    ResetRootMotion();
}

// FUNCTION: 0x006B6F60
void CCCreature::OnAnimEventProjectileLoad()
{
    struct
    {
        unsigned short unused;
        volatile bool usesAmmunition;
        unsigned char type;
    } flags;
    struct RuleValues
    {
        int projectileRow;
        int gate;
        int casterHook;
        float range;
        int attachedVfxRow;
        union {
            struct
            {
                unsigned int obj;
                int id;
            } key;
            unsigned int baseItem;
            CCObject *target;
        } value;
        union {
            Command *cmd;
            CCItem *item;
            unsigned int id;
        } commandData;
    } state;
    __m128 pos;
    Equipment *eq;
    CCItem *mainHand;
    CCItem *__restrict ammunition;
    CProjectile *__restrict proj;
    AttackRecord *ar;
    AttackRecord *mh;
    AttackRecord *mh2;
    CastRecord *cr;
    Math::Vector4f *v;
    int found;
    unsigned int row;
    unsigned int objId;
    CCArea *area;
    CProjectileManager *pm;
    LookAt *la;

    state.commandData.cmd = GetCurrentCommand();
    if (state.commandData.cmd == 0)
        return;
    flags.type = state.commandData.cmd->type;
    if (flags.type != ScriptConst::COMMAND_TYPE_ATTACK && flags.type != ScriptConst::COMMAND_TYPE_USE_ABILITY)
        return;
    state.range = 0.0f;
    state.projectileRow = 0;
    state.attachedVfxRow = 0;
    state.value.baseItem = 0;
    state.casterHook = 0;
    flags.usesAmmunition = 0;
    if (flags.type == ScriptConst::COMMAND_TYPE_ATTACK)
    {
        eq = equipment.Get();
        mainHand = eq->slots.ItemIn(ScriptConst::INVENTORY_SLOT_MAIN);
        if (mainHand != 0)
            g_rules->GetFloat(6, mainHand->baseItemRow, 0xfa66b18d, &state.range);
    }
    else
    {
        if (flags.type != ScriptConst::COMMAND_TYPE_USE_ABILITY)
            return;
        row = state.commandData.cmd->data->GetInteger(0);
        state.gate = 0;
        g_rules->GetInt(1, row, 0xd97c90c5, &state.gate);
        if ((state.gate & 1) == 0)
        {
            g_rules->GetInt(1, row, 0x15032bb, &state.projectileRow);
            g_rules->GetInt(1, row, 0xc4d9fed5, &state.casterHook);
            goto loadProjectile;
        }
    }
    flags.usesAmmunition = 1;
    eq = equipment.Get();
    ammunition = eq->slots.ItemIn(ScriptConst::INVENTORY_SLOT_RANGEDAMMO);
    if (ammunition != 0)
    {
        g_rules->GetInt(6, ammunition->baseItemRow, 0x15032bb, &state.projectileRow);
        eq = equipment.Get();
        mainHand = eq->slots.ItemIn(ScriptConst::INVENTORY_SLOT_MAIN);
        if (mainHand != 0)
        {
            state.value.key.obj = 0;
            state.value.key.id = 0xe;
            found = mainHand->scriptVariables.ForScript_GetLocalInt(
                reinterpret_cast<ScriptVariableKey *>(&state.value.key));
            if (found != 0)
                state.projectileRow = found;
        }

        state.value.key.obj = 0;
        state.value.key.id = 0xa;
        state.attachedVfxRow =
            ammunition->scriptVariables.ForScript_GetLocalInt(reinterpret_cast<ScriptVariableKey *>(&state.value.key));
        state.value.baseItem = ammunition->baseItemRow;
    }
loadProjectile:
    if (state.projectileRow != 0)
    {
        proj = g_clientExoApp->projectileManager->NewProjectile();
        proj->casterId = CGameObject_data.Get();
        proj->casterHook = state.casterHook;
        _ReadWriteBarrier();
        int projectileLocal = state.attachedVfxRow;
        proj->holdOffset = state.range;
        proj->fromAbility = (flags.type == ScriptConst::COMMAND_TYPE_USE_ABILITY);
        _ReadWriteBarrier();
        int projectileRow = state.projectileRow;
        unsigned int projectileBase = state.value.baseItem;
        proj->projectileRow = projectileRow;
        bool projectileFlag = flags.usesAmmunition;
        proj->attachedVfxRow = projectileLocal;
        Command *command = state.commandData.cmd;
        _ReadWriteBarrier();
        proj->ammoBaseItem = projectileBase;
        proj->usesAmmunition = projectileFlag;
        _ReadWriteBarrier();

        objId = command->data->GetObject(0);
        CCObject *target = g_clientExoApp->GetObjectById(objId);
        CDataArrays *commandData = state.commandData.cmd->data;
        state.value.target = target;
        v = commandData->GetVector(0);
        pos.m128_f32[0] = v->x;
        pos.m128_f32[1] = v->y;
        pos.m128_f32[2] = v->z;
        if (state.value.target != 0 && !state.value.target->IsActive())
        {
            pos = _mm_load_ps(&state.value.target->position.x);
            objId = 0xffffffff;
        }
        proj->targetId = objId;
        proj->destination.v = pos;

        if (flags.type == ScriptConst::COMMAND_TYPE_ATTACK)
        {
            ar = proj->records.Get(0);
            mh = GetMainHandAttackRecord();
            ar->result = mh->result;
            ar->targetId = mh->targetId;
            ar->effectId = mh->effectId;
            mh2 = GetMainHandAttackRecord();
            mh2->targetId = -1;
            mh2->effectId = -1;
            mh2->result = 0;
            eq = equipment.Get();
            state.commandData.item = eq->slots.ItemIn(ScriptConst::INVENTORY_SLOT_RANGEDAMMO);
            if (state.commandData.item != 0)
                state.commandData.item->BuildOnHitEvents(&proj->onHitEvents, ar, CGameObject_data.Get());
        }
        else if (flags.type == ScriptConst::COMMAND_TYPE_USE_ABILITY)
        {
            cr = proj->records.GetCastRecord();
            cr->operator=(*GetCastRecord());
            GetCastRecord()->Reset();
        }

        state.commandData.id = proj->CGameObject_data.Get();
        std::list<unsigned int> *queue = GetProjectileQueue();
        queue->push_back(state.commandData.id);
        la = GetLookAt();
        la->shotFollowEyes = 0;
        la->shotFollowHead = 0;
        la->shotFollowBody = 1;
        GetLookAt()->shotLoaded = 1;
        pm = g_clientExoApp->projectileManager;
        area = GetArea();
        pm->AddProjectile(proj, area);
    }
    else if (flags.type == ScriptConst::COMMAND_TYPE_USE_ABILITY)
        RaiseAbilityImpact(0);
}

// FUNCTION: 0x006B7330
void CCCreature::AppendModelObjects(std::vector<Graphics::IBaseObject *> *outVector)
{
    AnimBaseWield *anim = (AnimBaseWield *)GetAnimation();
    if (anim != 0)
    {
        Graphics::IBaseObject *model;
        if (anim->flags & 4)
        {
            model = anim->modelLods->currentModel;
            if (model != 0)
            {
                outVector->push_back(model);
            }
            int slot = 3;
            int count = 2;
            do
            {
                Graphics::IBaseObject *weapon = anim->GetWeapon(slot);
                if (weapon != 0)
                {
                    outVector->push_back(weapon);
                }
                slot = slot + 1;
                count = count - 1;
            } while (count != 0);
            return;
        }
        model = anim->modelLods->currentModel;
        if (model != 0)
        {
            outVector->push_back(model);
        }
    }
}

// FUNCTION: 0x006B73C0
bool CCCreature::ApplyGoreLevel(CAppearance *appearance)
{
    AnimBase *model = GetAnimation();
    if (model != 0)
    {
        float level = appearance->ForScript_GetCreatureGoreLevel();
        return SetModelGoreThreshold(static_cast<AnimBaseWield *>(model), level);
    }
    return true;
}

// FUNCTION: 0x006B7400
void __cdecl CCCreature::CopyNeckTintToBody(CAppearance *appearance, AnimBase *anim, TintBlock *tintBlock)
{
    Graphics::IBaseObject *model = anim->modelLods->currentModel;
    if (model != 0)
    {
        unsigned char part = 0;
        do
        {
            Graphics::IRenderableNode *node = FindEquipmentPartNode(appearance, anim, part);
            if (node != 0)
            {
                ECBase::ECDynArray<Math::VectorUA4f> *value =
                    (node->GetMaterialInstance())
                        ->GetVector4ArrayParameter(&CCCreature::s_tintMaskColoursParamName);
                if (value != 0)
                {
                    CopyTintBlockToTintMaskColors(value, tintBlock);
                }
                else
                {
                    ECBase::ECDynArray<Math::VectorUA4f> *defVal =
                        (node->GetMaterialInstance())
                            ->GetMaterialObject()
                            ->Get()
                            ->FindVector4ArrayParameter(&CCCreature::s_tintMaskColoursParamName);
                    if (defVal != 0)
                    {
                        ECBase::ECDynArray<Math::VectorUA4f> tmp(0);
                        tmp = *defVal;
                        CopyTintBlockToTintMaskColors(&tmp, tintBlock);
                        node->GetMaterialInstance()
                            ->SetVector4ArrayParameter(&CCCreature::s_tintMaskColoursParamName, &tmp, false);
                    }
                }
            }
            ++part;
        } while (part < 3);
    }
}

// FUNCTION: 0x006B7530
void CCCreature::RebuildPhysicsAtPosition()
{
    CreatePhysicsController((-1.0f), (-1.0f));
    Math::Vector4f p;
    p.x = position.x;
    p.y = position.y;
    p.z = position.z;
    SnapToGround(&p);
    CCObject::SetPosition(&p, false);
}

// FUNCTION: 0x006B7590
bool CCCreature::HandleMessage(const PlaySoundSetEntryMessage &msg)
{
    PlaySoundSet(msg.soundSetId, 1.0f, 0);
    return true;
}

// FUNCTION: 0x006B75B0
bool CCCreature::HandleMessage(const HideAbilityHeaderMessage &m)
{
    if (m.abilityType == 3)
    {
        SmartData::Attribute<short> attr(m.abilityHeaderId);
        ECBase::ECDynArray<SmartData::Attribute<short> > *list = minimizedSkillHeaders.GetValueAddress();
        if (list->IndexOf(attr) == -1)
            list->push_back(attr);
    }
    else
    {
        SmartData::Attribute<short> attr(m.abilityHeaderId);
        ECBase::ECDynArray<SmartData::Attribute<short> > *list = minimizedTalentHeaders.GetValueAddress();
        if (list->IndexOf(attr) == -1)
            list->push_back(attr);
    }
    return true;
}

// FUNCTION: 0x006B7690
ItemMove CCCreature::Unequip(CCItem *item)
{
    InventoryFlagsGuard guard(0x42);

    unsigned int slot = ScriptConst::INVENTORY_SLOT_INVALID;
    int weaponSet = -1;
    if (item->location)
    {
        ItemLocationKey location = item->location->FindItemLocationOrInvalid(item);
        slot = location.slot;
        weaponSet = location.set;
    }

    ItemMove result;
    if (item->defaultAmmo.Get())
    {
        DestroyMadeAmmo(weaponSet);
        result.success = 1;
    }
    else
    {
        SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup> &holder = inventory.Get()->backpack;
        result = ItemLocation::MoveItemFindingPlace(item, holder.Get());
        if (result.success)
        {
            if (item->GetBaseItemType() == 7)
            {
                ItemLocationKey primary(0, 0, ItemLocationKeySlotSet(ScriptConst::INVENTORY_SLOT_MAIN, weaponSet));
                CCItem *launcher = equipment.Get()->GetItemAt(primary);
                if (launcher)
                {
                    int ammo = 0;
                    g_rules->GetInt(6, launcher->GetBaseItem(), 0xE6203B7E, &ammo);
                    if (ammo)
                        MakeAmmunition(ammo, launcher, weaponSet);
                }
            }

            CCParty *party = g_clientExoApp->GetParty();
            if (party != 0)
            {
                unsigned int myId = CGameObject_data.Get();
                if (g_clientExoApp->GetParty()->IsInParty(myId))
                {
                    CCModule *module = g_clientExoApp->GetModule();
                    if (module != 0)
                    {
                        if (g_clientExoApp->GetModule()->tutorialControl != 0)
                        {
                            TutorialControl *tutorial = g_clientExoApp->GetModule()->tutorialControl;
                            tutorial->SendEvent(0x42E, slot);
                        }
                    }
                }
            }
        }
    }

    stats.Get()->UpdateQuickbarUsable();
    return result;
}

// FUNCTION: 0x006B78D0
void CCCreature::ApplyWieldModelTrees(void *item, int kind)
{
    if (ForScript_IsHumanoid())
    {
        CCItem *weapon = static_cast<CCItem *>(item);
        ECBase::ECString a;
        unsigned short id = weapon->baseItemRow;
        g_rules->GetString(6, id, 0x8bf8fc78, &a);
        if (a.size() != 0)
        {
            ApplyAnimationTree(kind, &a, false);
        }
        ECBase::ECString b;
        unsigned short id2 = weapon->baseItemRow;
        g_rules->GetString(6, id2, 0x543cc507, &b);
        int flags = 0;
        unsigned short id3 = weapon->baseItemRow;
        g_rules->GetInt(6, id3, 0xd5b0ae22, &flags);
        if ((flags & 0x10) > 0)
        {
            SetBodyOverlayWeightSlot0(s_wieldBodyOverlayWeight);
        }
        else
        {
            if (b.size() != 0)
            {
                ApplyAnimationTree(kind, &b, false);
            }
        }
    }
}

// FUNCTION: 0x006B7A30
void __cdecl SaveSchema::AddCreatureCommonFields(Gff4::Template *builder, Gff4::RootedFile *file)
{
    CCObject::SaveSchema_IdTagPosition(builder, file);
    CCObject::SaveSchema_TemplateResRef(builder, file);
    CCObject::SaveSchema_Orientation(builder, file);
    CCObject::SaveSchema_Active(builder, file);
    CCObject::SaveSchema_Immortal(builder, file);
    CCObject::SaveSchema_Plot(builder, file);
    CCObject::SaveSchema_IsPlotGiver(builder, file);
    SaveSchema::AddObjectEventScriptField(builder, file);
    AddCommandListAndActionQueueFields(builder, file);
    CCObject::SaveSchema_ScriptVarTable(builder, file);
    CCObject::SaveSchema_EffectList(builder, file);
    SaveSchema::AddObjectLoopingAnimationField(builder, file);
    CCObject::SaveSchema_InteractionRadius(builder, file);
    AddField(*builder, 0x3f87, 5);
    AddField(*builder, 0x4043, 4);
    AddField(*builder, 0x40d8, 4);
    AddField(*builder, 0x40e4, 4);
    AddField(*builder, 0x3f7e, 5);
    AddField(*builder, 0x4045, 5);
    AddField(*builder, 0x4046, 0);
    AddField(*builder, 0x4053, 0);
    AddField(*builder, 0x4056, 0);
    AddField(*builder, 0x405a, 0);
    AddField(*builder, 0x4049, 0);
    AddField(*builder, 0x404c, 0);
    AddField(*builder, 0x404b, 0);
    AddField(*builder, 0x404a, 0);
    AddField(*builder, 0x404f, 0);
    AddField(*builder, 0x3f97, 1);
    AddField(*builder, 0x4055, 1);
    Equipment::SaveSchema(builder, file);
    Inventory::SaveSchema(builder, file);
    Gff4::Template t(0x31525343);
    AddField(t, 0x4051, 4);
    AddField(t, 0x4052, 4);
    int r = file->AddTemplate(&t);
    AddField(*builder, 0x4050, r | 0xc0000000);
    AddField(*builder, 0x405b, 8);
}

// FUNCTION: 0x006B7CF0
void __cdecl SaveSchema::AddPartyCreatureFields(Gff4::Template *builder, Gff4::RootedFile *file)
{
    AddCreatureCommonFields(builder, file);
    AddObjectNameField(builder, file);
    AddField(*builder, 0x3f4b, 1);
    AddField(*builder, 0x3f98, 5);
    AddField(*builder, 0x3f99, 0);
    AddField(*builder, 0x3f9a, 0);
    unsigned int v = CCCreatureStats::BuildCPS1Template(file);
    AddField(*builder, 0x3f51, v | 0x60000000);
    AddField(*builder, 0x4048, 1);
    AddField(*builder, 0x41b5, 0);
    PartyTactics::DefineSaveStructs(builder, file);
    Gff4::Template local(0x31414d43);
    AddField(local, 0x4059, 3);
    unsigned int r = file->AddTemplate(&local);
    AddField(*builder, 0x4057, r | 0xc0000000);
    AddField(*builder, 0x4058, r | 0xc0000000);
}

// FUNCTION: 0x006B7E70
void __cdecl SaveSchema::AddCRE1Fields(Gff4::Template *builder, Gff4::RootedFile *file)
{
    SaveSchema::AddCreatureCommonFields(builder, file);
    unsigned int v = CCCreatureStats::SaveSchema(file);
    AddField(*builder, 0x3f51, v | 0x60000000);
    v = SaveGame::MakeAppearanceCreatureTemplate(file);
    AddField(*builder, 0x3fc0, v | 0x40000000);
    AddField(*builder, 0x405d, 10);
    AddField(*builder, 0x405c, 8);
    AddField(*builder, 0x405e, 0xe);
    AddField(*builder, 0x405f, 0);
    AddField(*builder, 0x4060, 0);
    AddField(*builder, 0x4061, 5);
}

// FUNCTION: 0x006B7F50
unsigned int __cdecl SaveSchema::MakeCRE1Template(Gff4::RootedFile *file)
{
    Gff4::Template t(0x31455243);
    AddCRE1Fields(&t, file);
    return file->AddTemplate(&t);
}

// FUNCTION: 0x006B7FE0
void __cdecl SaveSchema::AddCRL1Fields(Gff4::Template *builder, Gff4::RootedFile *file)
{
    AddPartyCreatureFields(builder, file);
    unsigned int t = SaveGame::MakeAppearancePoolTemplate(file);
    AddField(*builder, 0x3fc0, t | 0x40000000);
}

// FUNCTION: 0x006B8020
unsigned int __cdecl SaveSchema::MakeCRL1Template(Gff4::RootedFile *writer)
{
    Gff4::Template t(0x314c5243);
    Gff4::RootedFile *file = static_cast<Gff4::RootedFile *>(writer);
    SaveSchema::AddCRL1Fields(&t, file);
    return file->AddTemplate(&t);
}

// FUNCTION: 0x006B80B0
void __cdecl SaveSchema::AddCRP1Fields(Gff4::Template *builder, Gff4::RootedFile *file)
{
    SaveSchema::AddPartyCreatureFields(builder, file);
    unsigned int v = SaveGame::MakeAppearanceHeroTemplate(file);
    AddField(*builder, 0x3fc0, v | 0x40000000);
    AddField(*builder, 0x4236, 0x80000000);
    AddField(*builder, 0x4237, 0xe);
    AddField(*builder, 0x4238, 0xe);
    AddField(*builder, 0x3fcc, 8);
    AddField(*builder, 0x3fcd, 8);
    AddField(*builder, 0x3fd0, 8);
    AddField(*builder, 0x3fd1, 8);
    AddField(*builder, 0x3fd2, 8);
    AddField(*builder, 0x3fce, 8);
    AddField(*builder, 0x3fcf, 8);
}

// FUNCTION: 0x006B81C0
unsigned int __cdecl SaveSchema::MakeCRP1Template(Gff4::RootedFile *file)
{
    Gff4::Template t(0x31505243);
    AddCRP1Fields(&t, file);
    return file->AddTemplate(&t);
}

template <>
inline __declspec(noinline) std::pair<std::multiset<unsigned long>::iterator, bool>::pair() : first(), second()
{
}

static __forceinline bool PerceivedSetContains(DefaultSet<unsigned long> &seen, const unsigned long &id)
{
    return seen.Contains(&id);
}

// FUNCTION: 0x006B8250
void CCCreature::OnGroupChanged(unsigned int oldGroup, unsigned int newGroup)
{
    ECBase::ECDynArray<unsigned int> &myPending = pendingHostilityChanged;
    unsigned int myGroup = groupId;
    CCParty *party = g_clientExoApp->GetParty();
    bool hostile = g_clientExoApp->groupHostility->ForScript_GetGroupHostility(party->joinGroupId, myGroup) == 1;
    isHostile.Set(hostile);

    DefaultSet<unsigned long>::MutableIterator iterator;
    unsigned int id = perceivedIds.Begin(iterator);
    GroupHostility *hostility = g_clientExoApp->groupHostility;
    while (iterator.second)
    {
        _ReadWriteBarrier();
        CCCreature *perceived = g_clientExoApp->GetCreatureById(id);
        if (perceived != 0)
        {
            unsigned int group = perceived->groupId;
            int oldHostility = hostility->ForScript_GetGroupHostility(oldGroup, group);
            group = perceived->groupId;
            int newHostility = hostility->ForScript_GetGroupHostility(newGroup, group);
            if (oldHostility != newHostility)
            {
                myPending.push_back(perceived->CGameObject_data.Get());
            }
        }
        id = perceivedIds.Next(iterator);
    }

    CCArea *area = GetArea();
    if (area != 0)
    {
        ECBase::ECDynArray<unsigned int> &creatures = area->creatures;
        for (unsigned int i = 0; i < creatures.size(); ++i)
        {
            CCCreature *observer = g_clientExoApp->GetCreatureById(creatures[i]);
            if (observer != 0 &&
                PerceivedSetContains(observer->perceivedIds, static_cast<unsigned long>(CGameObject_data.Get())))
            {
                unsigned int group = observer->groupId;
                int oldHostility = hostility->ForScript_GetGroupHostility(group, oldGroup);
                group = observer->groupId;
                int newHostility = hostility->ForScript_GetGroupHostility(group, newGroup);
                if (oldHostility != newHostility)
                {
                    unsigned int myId = CGameObject_data.Get();
                    observer->pendingHostilityChanged.push_back(myId);
                }
            }
        }
    }
}

// FUNCTION: 0x006B8450
void CCCreature::ForScript_SetGroupId(int group)
{
    unsigned int oldGroup = groupId;
    if (oldGroup != group)
    {
        groupId = group;
        OnGroupChanged(oldGroup, group);
    }
}

// FUNCTION: 0x006B8470
void CCCreature::QueuePerceivedOfGroup(unsigned int group)
{
    {
        DefaultSet<unsigned long>::MutableIterator it;
        int id = perceivedIds.Begin(it);
        while (it.second)
        {
            CCCreature *c = g_clientExoApp->GetCreatureById(id);
            if (c != 0 && c->groupId == group)
            {
                pendingHostilityChanged.push_back(c->CGameObject_data.Get());
            }
            id = perceivedIds.Next(it);
        }
    }
    if (GetParty()->joinGroupId == group)
    {
        bool hostile = g_clientExoApp->groupHostility->IsCreatureHostileToGroup(group, this) == 1;
        isHostile.Set(hostile);
    }
}

static __forceinline bool CanTrack(CCCreature *other, CCParty::Survival *party)
{
    if (!other->trackable)
        return false;
    ECBase::ECDynArray<CCreatureAttribute *> *attributes = other->attributes.GetValueAddress();
    int level = static_cast<int>((*attributes)[15]->total.Get());
    return level <= party->survivalTotal || (other->stats.Get()->GetRacialType() == 7 && party->survivalFlags.hasTrack);
}

// FUNCTION: 0x006B8540
void CCCreature::FindPerceptionNewcomers(CCArea *area, CRoom *room, bool, unsigned char *stealthed)
{
    struct
    {
        bool force;
        CreatureTreeEntry *entries;
    } query;
    struct
    {
        volatile float normalRangeSquared;
        CCParty::Survival *party;
    } tracking;
    tracking.party = &GetParty()->survival;
    CCParty *clientParty = g_clientExoApp->GetParty();
    unsigned leader = clientParty->leader.Get();
    bool survival = leader == CGameObject_data.Get() && tracking.party->survivalRangeScaled > 0.0f;
    float range;
    tracking.normalRangeSquared = 0.0f;
    if (survival)
    {
        range = tracking.party->survivalRangeScaled;
        float normalRange = stats.Get()->perceptionRange;
        tracking.normalRangeSquared = stats.Get()->perceptionRange;
        tracking.normalRangeSquared *= normalRange;
        tracking.party->survivalSet.set.clear();
    }
    else
    {
        range = stats.Get()->perceptionRange;
    }

    Math::Sphere sphere(position, range);

    std::vector<CreatureTreeEntry> *results = area->SpatialQuerySphere(&room->masks, &sphere);
    unsigned count = results->size();
    query.entries = results->size() ? &*results->begin() : 0;
    struct
    {
        Math::Vector4f to, from;
    } sight;
    Math::Vector4f &to = sight.to;
    Math::Vector4f &from = sight.from;
    from.x = position.x;
    from.y = position.y;
    from.z = position.z;
    unsigned own = CGameObject_data.Get();
    from.z += 1.7999999523162842;
    *stealthed = false;

    for (unsigned i = 0; i < count; ++i)
    {
        CCCreature *other = query.entries[i].creature;
        unsigned long otherId = other->CGameObject_data.Get();
        bool visible = true;
        bool tracked = false;
        if (survival)
        {
            Math::Vector4f delta;
            delta.v = _mm_sub_ps(other->position.v, position.v);
            float distance = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
            visible = true;
            if (!(distance <= tracking.normalRangeSquared))
                visible = false;
            if (CanTrack(other, tracking.party))
                tracked = true;
            else
                tracked = false;
        }

        if (otherId != own && !perceivedIds.Contains(&otherId) && (visible || tracked))
        {
            bool perceived = visible;
            if (IsHostileTo(query.entries[i].creature->CGameObject_data.Get()))
            {
                if (visible)
                {
                    unsigned otherRoom = other->roomId;
                    to.x = static_cast<const volatile float &>(other->position.x);
                    to.y = other->position.y;
                    to.z = other->position.z;
                    to.z = to.z + 1.7999999523162842;
                    if ((room->roomId != otherRoom && !area->RoomsConnectedForSight(room, otherRoom)) ||
                        !area->IsSegmentClear(&from, &to))
                    {
                        if (!tracked)
                            continue;
                        perceived = false;
                    }
                }

                if (other->stealthMode)
                {
                    *stealthed = true;
                    if (perceived)
                    {
                        query.force = survival && (tracking.party->survivalFlags.low5 & 0x10);
                        ResetStealthCheckCountdown(otherId, false);
                        if (stealthCheckDue || query.force)
                            SendPerceptionAppear(other, 0, query.force);
                    }
                    continue;
                }
            }

            if (perceived)
                AddPerceived(other, false);
            else
                tracking.party->survivalSet.Insert(otherId);
        }
    }
}

// FUNCTION: 0x006AFF70
template <>
inline __declspec(noinline) DefaultSet<unsigned long>::MutableIterator DefaultSet<unsigned long>::Erase(
    MutableIterator &it)
{
    MutableIterator next;
    if (it.second)
    {
        it.second = false;
        next.first = set.erase(it.first);
        if (next.first != set.end())
            next.second = true;
    }
    return next;
}

static __forceinline int CheckStillPerceived(CCCreature *self, unsigned int id, bool partyMember, CCArea *area,
                                             CRoom *room, unsigned char *stealthed)
{
    Math::Vector4f pos;
    return self->IsStillPerceived(id, 1, partyMember, area, room, &pos, stealthed);
}

static __forceinline void SetPerceivedIterator(DefaultSet<unsigned long>::MutableIterator &it,
                                               const DefaultSet<unsigned long>::MutableIterator &next)
{
    it.first = next.first;
    it.second = next.second;
}

// FUNCTION: 0x006B89B0
void CCCreature::UpdatePerception()
{
    unsigned int myId = CGameObject_data.Get();
    if (IsDead())
    {
        return;
    }
    CCArea *area = Area();
    if (!area)
    {
        return;
    }
    CRoom *curRoom = room;
    if (!curRoom)
    {
        return;
    }
    const bool partyMember = IsActivePartyMember();
    stealthCheckDue = false;
    if (stealthCheckCountdown > 0)
    {
        stealthCheckCountdown -= objectTimer->deltaMilliseconds;
    }
    if (stealthCheckCountdown <= 0)
    {
        stealthCheckDue = true;
    }
    unsigned char encounteredStealth = 0;
    for (unsigned int i = 0; i < pendingHostilityChanged.InlineSize(); ++i)
    {
        CCCreature *other = g_clientExoApp->GetCreatureById(pendingHostilityChanged[i]);
        if (other)
        {
            SendPerceptionAppear(other, 1, 0);
        }
    }
    pendingHostilityChanged.Clear(false);

    DefaultSet<unsigned long>::MutableIterator it;
    unsigned int id = perceivedIds.Begin(it);
    AIMaster *aiMaster = g_clientExoApp->aiMaster;
    int eventEnabled = IsEventEnabled(ScriptConst::EVENT_TYPE_PERCEPTION_DISAPPEAR);
    while (it.second)
    {
        unsigned char stealthed;
        if (!CheckStillPerceived(this, id, partyMember, area, curRoom, &stealthed))
        {
            bool skipEvent = false;
            CCCreature *other = g_clientExoApp->GetCreatureById(id);
            if (other)
            {
                if (!other->IsActivePartyMember() && (combatantType == ScriptConst::CREATURE_TYPE_NON_COMBATANT ||
                                                      other->combatantType == ScriptConst::CREATURE_TYPE_NON_COMBATANT))
                {
                    skipEvent = true;
                }
                else
                {
                    skipEvent = false;
                }
            }
            if (eventEnabled == 1 && !skipEvent)
            {
                CScriptEvent *ev = new CScriptEvent();
                ev->type = ScriptConst::EVENT_TYPE_PERCEPTION_DISAPPEAR;
                ev->target = id;
                ev->SetObject(0, id);
                ev->SetFlag(0, IsHostileTo(id));
                aiMaster->AddEventDeltaTime(0, 0, myId, myId, 10, ev);
            }
            meleeRings.ClearBody(id);
            if (stealthed)
            {
                ResetStealthCheckCountdown(id, true);
            }
            encounteredStealth |= stealthed;
            if (IsControlled())
            {
                CCCreature *formerTarget = g_clientExoApp->GetCreatureById(id);
                if (formerTarget)
                {
                    formerTarget->seenByParty = 0;
                }
            }
            SetPerceivedIterator(it, perceivedIds.Erase(it));
            const unsigned long &nextId = it.second ? *it.first : *perceivedIds.defaultValue;
            id = nextId;
            g_clientExoApp->GetParty();
        }
        else
        {
            id = perceivedIds.Next(it);
        }
    }

    if (!IsDead())
    {
        unsigned char stealthed;
        FindPerceptionNewcomers(area, curRoom, partyMember, &stealthed);
        encounteredStealth |= stealthed;
    }
    if (!encounteredStealth)
    {
        stealthCheckCountdown = 0;
    }
}

// FUNCTION: 0x006B8D20
void CCCreature::ForScript_ClearPerceptionList()
{
    perceivedIds.set.clear();
    pendingHostilityChanged.Clear(false);
}

// FUNCTION: 0x006B8D40
void CCCreature::RefreshWeaponStyleTrees()
{
    if (ForScript_IsHumanoid())
    {
        CombatTreeSetRecord selected;
        combatData->ChooseWeaponSetRecord(&selected, &equipment);
        CombatTreeSetRecord current = combatData->GetCombatTreeSetRecord();
        if (selected.weaponSet != current.weaponSet)
        {
            combatData->SetWeaponSetRecord(selected);
            ApplyAnimationTree(2, &current.name, false);
            ApplyAnimationTree(2, &current.desc, false);
            ApplyAnimationTree(0, &selected.name, false);
            ApplyAnimationTree(0, &selected.desc, false);
        }
    }
}

// FUNCTION: 0x006B8E70
void CCCreature::AddWeaponAnimationTrees(int kind)
{
    Equipment *equip = equipment.Get();
    CCItem *item = equip->slots.ItemIn(ScriptConst::INVENTORY_SLOT_MAIN);
    if (item != 0)
    {
        ECBase::ECString tree;
        unsigned short row = item->baseItemRow;
        g_rules->GetString(6, row, 0x8bf8fc78, &tree);
        if (tree.size() != 0)
            ApplyAnimationTree(kind, &tree, false);
        ECBase::ECString overlay;
        unsigned short row2 = item->baseItemRow;
        g_rules->GetString(6, row2, 0x543cc507, &overlay);
        if (overlay.size() != 0)
            ApplyAnimationTree(kind, &overlay, false);
    }
    CCCombatData *data = combatData;
    ApplyAnimationTree(kind, &data->GetCombatTreeSetRecord().name, false);
    data = combatData;
    ApplyAnimationTree(kind, &data->GetCombatTreeSetRecord().desc, false);
}

// FUNCTION: 0x006B9050
bool CCCreature::HasParalyzeEffect()
{
    ECBase::ECDynArray<void *> matches(0);
    CollectMatchingEffects(&matches, 8, -1, 0, -1, 0);
    return matches.InlineSize() >= 1;
}

// FUNCTION: 0x006B90E0
bool CCCreature::HasPoisonEffect()
{
    ECBase::ECDynArray<void *> matches(0);
    CollectMatchingEffects(&matches, 0x401, -1, 0, -1, 0);
    return matches.InlineSize() >= 1;
}

// FUNCTION: 0x006B9170
void CCCreature::SEffectsHolder_OnSyncEffectApplied(CGameEffect *effect)
{
    CDataArrays *arrays = &effect->engineParams;
    unsigned int id = effect->creatorId;
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    ECBase::ECString name("");
    if (creature)
    {
        int creatorId = creature->CGameObject_data.Get();
        int holderId = this->CGameObject_data.Get();
        if (creatorId != holderId && creature->GetSyncTreeName(&name))
        {
            this->ApplyAnimationTree(1, &name, false);
            arrays->SetFlag(1, 1);
        }
    }
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        anim->rootMotion.hasTargetPosition = 0;
        anim->rootMotion.hasTargetYaw = 0;
        anim->rootMotion.runWithoutClip = 0;
    }
    if (arrays->GetInteger(3) == 0)
    {
        CSSubActionHandler::PlayEffectOneShotPlaced(this, 0, effect);
    }
    else
    {
        int isHolder = SEffectsHolder::IsHolderCreator(effect);
        if (isHolder != 0)
        {
            SyncRecord *r = syncAlign.record;
            SyncAlign *sync = &syncAlign;
            if (r != 0)
            {
                r->dwarfOffset = 1.0f;
            }
            unsigned int partner = SEffectsHolder::SyncPartner(effect);
            int row = effect->abilityId;
            sync->SetDwarfOffsetFromTable(0x65, row, partner);
        }
        int animId = effect->GetAnimation();
        CCCreature *owner = this;
        owner->Play(animId, 1.0f, -2.0f, 1);
    }
    arrays->SetFlag(0, 1);
    int v = arrays->GetInteger(0);
    if (v == 1)
    {
        arrays->SetFlag(2, v);
        this->SetControllerInteractionCount(0);
        manualPlacement = true;
    }
}

// FUNCTION: 0x006B9330
void CCCreature::SEffectsHolder_OnSyncEffectRemoved(CGameEffect *effect)
{
    CDataArrays *arrays = &effect->engineParams;
    if (arrays->GetFlag(1) == 1)
    {
        unsigned int creatorId = effect->creatorId;
        CCCreature *c = g_clientExoApp->GetCreatureById(creatorId);
        ECBase::ECString name("");
        if (c != 0)
        {
            if (c->GetSyncTreeName(&name))
            {
                this->ApplyAnimationTree(2, &name, 0);
            }
        }
        arrays->SetFlag(1, 0);
    }
    if (arrays->GetFlag(2) == 1)
    {
        arrays->SetFlag(2, 0);
        CCCreature *self = this;
        self->SetControllerInteractionCount(1);
        self->EndManualPlacement();
    }
    if (arrays->GetFlag(0) == 1)
    {
        arrays->SetFlag(0, 0);
        CCCreature *self = this;
        self->Play(1, 1.0f, -2.0f, 1);
    }
}

// FUNCTION: 0x006B9470
void CCCreature::RefreshEffectList()
{
    ECBase::ECDynArray<CGameEffect *> abilityEffects(0);
    GetAbilityEffects(&abilityEffects);
    ECBase::ECDynArray<EffectGUIInfo *> *list = effectList.GetValueAddress();
    list->DestroyAll(0);
    ECBase::ECDynArray<unsigned int> seen(0);
    seen.ReserveIfAboveSize(abilityEffects.size());
    for (unsigned int i = 0; i < abilityEffects.size(); ++i)
    {
        unsigned int id = abilityEffects[i]->abilityId;
        if (!seen.VectorContains(id))
        {
            id = abilityEffects[i]->abilityId;
            seen.push_back(id);
            EffectGUIInfo *e = new EffectGUIInfo;
            e->SyncFromEffect(abilityEffects[i]);
            list->push_back(e);
        }
    }
    effectList.NotifyObservers();
}

// FUNCTION: 0x006B9620
void CCCreature::MoveLootToBag(CCPlaceable *bag)
{
    unsigned int weaponSet = 0;
    unsigned int count = equipment.Get()->GetSetCount();
    if (count > 0)
    {
        do
        {
            DestroyMadeAmmo(weaponSet);
            ++weaponSet;
            count = equipment.Get()->GetSetCount();
        } while (weaponSet < count);
    }

    {
        ItemIteratorHandle it1(inventory.Get());
        while (IteratorValid(it1))
        {
            if (IteratorCurrent(it1) && IteratorCurrent(it1)->droppable)
            {
                CCItem *item = IteratorCurrent(it1);
                ItemLocation *dest = bag->inventory.Get();
                ItemLocation::MoveItemFindingPlace(item, dest);
            }
            IteratorNext(it1);
        }
    }
    {
        ItemIteratorHandle it2(equipment.Get());
        while (IteratorValid(it2))
        {
            if (IteratorCurrent(it2) && IteratorCurrent(it2)->droppable)
            {
                CCItem *item = IteratorCurrent(it2);
                ItemLocation *dest = bag->inventory.Get();
                ItemLocation::MoveItemFindingPlace(item, dest);
            }
            IteratorNext(it2);
        }
    }

    ECBase::ECDynArray<CCItem *> vec(0);
    int total = inventory.Get()->money.Get()->total.Get();
    if (total > 0)
    {
        if (CCItem::CreateItemsFromTemplate(ResRef(L"gen_im_copper.uti"), g_emptyString, total, &vec))
        {
            bag->MoveItemListIn(&vec);
            inventory.Get()->money.Get()->Subtract(total);
        }
    }
}

// FUNCTION: 0x006B98E0
void CCCreature::DecayCorpse(bool atEnd)
{
    unsigned int id = bodyBagId;
    if (!corpseDecayStarted && (id != 0xffffffff || decayTime >= 15000))
    {
        if (CanCorpseDecay() && creaturePoolRef == 0)
        {
            corpseDecayStarted = true;
            int iVar2 = 0;
            if (!atEnd)
                iVar2 = s_corpseDecayStepMs;
            ForScript_DestroyObject(iVar2);
            CCPlaceable *p = g_clientExoApp->GetPlaceableById(id);
            if (p != 0)
            {
                MoveLootToBag(p);
                p->InitBodyBagFromCreature(this);
                p->AddInteractiveEffect();
            }
        }
    }
}

static __forceinline unsigned int GameObjectIdOf(CGameObject *object)
{
    return object->CGameObject_data.Get();
}

// FUNCTION: 0x006B9970
void CCCreature::SwitchModalAbilityOff(unsigned int abilityId)
{
    CScriptEvent *ev = new CScriptEvent();
    CScriptEvent *event = ev;
    event->creator = GameObjectIdOf(this);
    ev->type = ScriptConst::EVENT_TYPE_COMMAND_PENDING;
    ev->SetInteger(0, ScriptConst::COMMAND_TYPE_USE_ABILITY);
    ev->SetInteger(1, abilityId);
    ev->SetObject(0, GameObjectIdOf(this));
    ev->SetObject(1, GameObjectIdOf(this));
    RunEventScript(ev);
    ECBase::ECString animationName;
    g_rules->GetString(1, abilityId, 0x70f463fa, &animationName);
    if (animationName.size() != 0)
    {
        bool idle = GetCurrentCommandType() == ScriptConst::COMMAND_TYPE_INVALID;
        if (idle)
        {
            CommandParameterBlock block(1.0f);
            block.animationType = 2;
            block.animationId = 0x89;
            block.playFlag = 1;
            block.name = animationName;
            QueuePlayAnimation(&block, 1, 1, 0);
        }
        else
        {
            CCCreature *creature = GetCreature();
            if (creature != 0)
                creature->ApplyAnimationTree(2, &animationName, false);
        }
    }
}

// FUNCTION: 0x006B9B30
template <>
ECBase::ECHashMap<ECBase::ECString, Resources>::ECHashMap(Resources value) : defaultKey(), defaultValue(value)
{
}

// FUNCTION: 0x006B9BC0 ECBase::ECHashMap<ECBase::ECString,Resources>::Insert
template bool CCCreature::SoundSetMap::Insert(const ECBase::ECString &key, const Resources &value);

// FUNCTION: 0x006B9C40 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >

// FUNCTION: 0x006B9CB0
CCCreature::LockedQueue::LockedQueue(unsigned int capacity) : ChunkPool<ChunkRecord8>(capacity)
{
}

// FUNCTION: 0x006B9D40 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// FUNCTION: 0x006B9ED0
CCCreature::CCCreature(int id, int a, int b)
    : CCObject(DAT_00B593FC, id), isCreature(true), tag(ECBase::ECString()), description(TlkString(0)), rank(0),
      portrait(ECBase::ECString()), isHostile(false), isInParty(false), isDeadAttribute(false), combatTarget(0),
      attributes(ECBase::ECDynArray<CCreatureAttribute *>(0)), classRanks(ECBase::ECDynArray<ClassRank *>(0)),
      heroicStats(ECBase::ECDynArray<CCreatureAttribute *>(0)),
      heroicPartyStats(ECBase::ECDynArray<CCreatureAttribute *>(0)), portraitProperties(0), floatyType(0),
      effectList(ECBase::ECDynArray<EffectGUIInfo *>(0)), paralyzed(false), poisoned(false), canChangeEquipment(true),
      isSummonedCreature(false), summonedCreatureId(0xFFFFFFFF), inCombatAttribute(false), equipmentLayout(0),
      canSwitchWeaponSets(true), currentAction(LocString()), currentActionIcon(ECBase::ECString()),
      pendingAction(LocString()), pendingActionIcon(ECBase::ECString()),
      minimizedSkillHeaders(ECBase::ECDynArray<SmartData::Attribute<short> >(0)),
      minimizedTalentHeaders(ECBase::ECDynArray<SmartData::Attribute<short> >(0)), syncAlign(this),
      abilityUpkeepCost(0.0f), lookAt(0), lookAtEnabled(true), physicsController(0), snappingToGround(false),
      controllerInteractionCount(1), controllerRadius(-1.0f), controllerHeight(-1.0f), controllerCenterY(0.0f),
      slopeSlideSpeed(0.0f), portraitRenderer(0), bodyBagId(0xFFFFFFFF), corpseDecayStarted(false),
      unk7A0(0.0f, 0.0f, 0.0f), modelBuildAllowed(true), stats(0), handItemStealthDirty(0), controllable(true),
      field_0x7FC(0), lockedQueue(32), field_0x850(0), offHandSwingSoundTime(0), mainHandSwingSoundTime(0), walkRunBlend(0.0f), soundMovementState(3),
      alternatingSoundTime(0), alternatingSoundUsesA(true), disable2daProbabilities(false), soundSetData(Resources()), vel9F0(0.0f, 0.0f, 0.0f),
      selectionVfxHandle(-1), selectionVfxRow(0), cursorTargeted(0), pooledVfxHandle(-1),
      areaSlotPosition(0.0f, 0.0f, 0.0f), bodyTiltA(0.0f), bodyTiltB(0.0f), bodyTiltRateA(0.0f), bodyTiltRateB(0.0f),
      placementDirty(0), applyAtOnce(0), lightSubsetIndex(-1), userSelected(false), canLevelUp(false), trackable(1),
      ownedAreasOfEffect(0), triggerSet(0), unkBC0(0), equipment(0), inventory(0), tactics(0), perceivedIds(0),
      pendingHostilityChanged(0), stealthCheckCountdown(0), stealthCheckDue(false), unkC40(), statsFloaty(0),
      interactionFloaty(0), offscreenIndicatorFloaty(0), itemConditionResult(0), ambientAccumulatorMs(0.0f),
      decayTime(0), decayDelaySet(false), ghost(0), isStatue(false), inPartyByte(false), heartbeatPeriod(0.0f),
      heartbeatTimer(0.0f), temporaryAnimationTrees(0), equippableSlotMask(0xFFFFFFFF), showAsAllyOnMap(false),
      equippedItemsScaled(false), roamCenter(0.0f, 0.0f, 0.0f), roamDistance(0.0f), roamReturnPending(false),
      roamCheckTimer(0), field_0xCF4(0), importance(0), modelOnScreen(false), timeSinceFullUpdate(0.0f),
      mapIconPosition(0.0f, 0.0f, 0.0f)
{
    InitMembers();
}

// FUNCTION: 0x006BA780
inline Messages::ClassInfo *CCCreature::GetClassInfo()
{
    return StaticClassInfo();
}

// SEffectsHolder's slot 14 (this is the SEffectsHolder at +0x70).
// FUNCTION: 0x006BA790
inline void CCCreature::SEffectsHolder_SetControllerInteractionCount(unsigned char count)
{
    SetControllerInteractionCount(count);
}

// FUNCTION: 0x006BA800
inline ItemLocation *CCCreature::GetItemLocation()
{
    return *inventory.GetValueAddress();
}

// FUNCTION: 0x006BA810
inline bool CCCreature::IsPickable()
{
    return (interactive != 0 && stealthMode == 0) || isInParty.Get() != 0;
}

// FUNCTION: 0x006BA840
inline bool CCCreature::ShouldShowInteractiveEffect()
{
    return HasLootableItems() && IsDead() == 1 && interactive != 0;
}

// FUNCTION: 0x006BA870
void CCCreature::EndManualPlacement()
{
    if (manualPlacement != 0)
    {
        manualPlacement = 0;
        SnapToGround(false);
    }
}

// FUNCTION: 0x006BA890
CCCreature::CCCreature(const CCCreature &other)
    : CCObject(DAT_00B593FC, -1), isCreature(false), tag(ECBase::ECString()), description(LocString()), rank(0),
      portrait(ECBase::ECString()), isHostile(false), isInParty(false), isDeadAttribute(false), combatTarget(0),
      attributes(ECBase::ECDynArray<CCreatureAttribute *>(0)), classRanks(ECBase::ECDynArray<ClassRank *>(0)),
      heroicStats(ECBase::ECDynArray<CCreatureAttribute *>(0)),
      heroicPartyStats(ECBase::ECDynArray<CCreatureAttribute *>(0)), portraitProperties(0), floatyType(0),
      effectList(ECBase::ECDynArray<EffectGUIInfo *>(0)), paralyzed(false), poisoned(false), canChangeEquipment(false),
      isSummonedCreature(false), summonedCreatureId(0), inCombatAttribute(false), equipmentLayout(0),
      canSwitchWeaponSets(false), currentAction(LocString()), currentActionIcon(ECBase::ECString()),
      pendingAction(LocString()), pendingActionIcon(ECBase::ECString()),
      minimizedSkillHeaders(ECBase::ECDynArray<SmartData::Attribute<short> >(0)),
      minimizedTalentHeaders(ECBase::ECDynArray<SmartData::Attribute<short> >(0)), syncAlign(this),
      abilityUpkeepCost(0.0f), bodyBagId(~0u), unk7A0(0.0f, 0.0f, 0.0f), stats(0), field_0x7FC(0), lockedQueue(32),
      field_0x850(0), soundSetData(Resources()), vel9F0(0.0f, 0.0f, 0.0f), areaSlotPosition(0.0f, 0.0f, 0.0f),
      bodyTiltA(0.0f), bodyTiltB(0.0f), bodyTiltRateA(0.0f), bodyTiltRateB(0.0f), placementDirty(false),
      applyAtOnce(false), creaturePoolRef(), userSelected(false), canLevelUp(false), ownedAreasOfEffect(0),
      triggerSet(0), unkBC0(0), equipment(0), inventory(0), tactics(0), perceivedIds(0), pendingHostilityChanged(0),
      unkC40(0), interaction(), temporaryAnimationTrees(0), showAsAllyOnMap(false), roamCenter(0.0f, 0.0f, 0.0f),
      mapIconPosition(0.0f, 0.0f, 0.0f)
{
}

// FUNCTION: 0x006BAFE0
CCCreature::~CCCreature()
{
    attributes.GetValueAddress()->DestroyAll(false);
    classRanks.GetValueAddress()->DestroyAll(false);
    heroicStats.GetValueAddress()->DestroyAll(false);
    heroicPartyStats.GetValueAddress()->DestroyAll(false);
    effectList.GetValueAddress()->DestroyAll(false);
    DeleteAttribute(portraitProperties);
    SetSelectionVfx(0, false);
    unsigned int id = CGameObject_data.Get();
    CAmbientDialogManager::Get()->Clear(id, false, 1);
    CCPlayer *player = g_clientExoApp->player;
    if (player && player->party)
    {
        CCParty *party = player->party;
        party->Remove(CGameObject_data.Get(), true);
        party->RemoveFromPartyPool(CGameObject_data.Get(), true);
    }
    if (CCObject::GetArea())
    {
        RemoveFromArea();
    }
    unsigned int corpseId = CGameObject_data.Get();
    s_pendingCorpseIds.RemoveValue(corpseId);
    if (bodyBagId != ~0u)
    {
        CCPlaceable *bag = g_clientExoApp->GetPlaceableById(bodyBagId);
        if (bag && bag->isBodyBag)
        {
            bag->RemoveFromArea();
            delete bag;
        }
    }
    if (appearance)
    {
        delete appearance;
        appearance = 0;
    }
    if (appearanceSnapshot)
    {
        delete appearanceSnapshot;
        appearanceSnapshot = 0;
    }
    DeleteAttribute(stats);
    AIMaster *ai = g_clientExoApp->aiMaster;
    if (ai)
    {
        ai->ClearAILevel(this);
    }
    CCModule *module = g_clientExoApp->GetModule();
    if (module)
    {
        module->RemoveNamedSlot(&tagText, CGameObject_data.Get());
    }
    DeleteAttribute(equipment);
    DeleteAttribute(inventory);
    if (combatData)
    {
        delete combatData;
        combatData = 0;
    }
    DeleteAttribute(tactics);
    if (portraitRenderer)
    {
        delete portraitRenderer;
        portraitRenderer = 0;
    }
    CCCreature::SetPlotGiver(false);
    DestroyPhysicsController();
    if (playerSteering)
    {
        delete playerSteering;
        playerSteering = 0;
    }
    if (lookAt)
    {
        delete lookAt;
        lookAt = 0;
    }
    ReleaseAnimationState();
    unsigned int objectId = CGameObject_data.Get();
    VfxManager::Get()->RemoveEffectsOfObject(objectId, false);
    delete subActionProgress;
    if (g_clientExoApp)
    {
        ClientAIMaster *clientAi = g_clientExoApp->clientAIMaster;
        if (clientAi)
        {
            clientAi->UnregisterObject(this);
        }
    }
    soundEmitter.StopAllInstances();
    soundEmitter2.StopAllInstances();
    if (soundSetName.size())
    {
        SoundManager::Get()->UnloadProject(&soundSetName, 0);
    }
    if (offHandSwingSound)
    {
        delete offHandSwingSound;
        offHandSwingSound = 0;
    }
    if (mainHandSwingSound)
    {
        delete mainHandSwingSound;
        mainHandSwingSound = 0;
    }
    if (alternatingSoundB)
    {
        delete alternatingSoundB;
        alternatingSoundB = 0;
    }
    if (alternatingSoundA)
    {
        delete alternatingSoundA;
        alternatingSoundA = 0;
    }
    RemoveNamedMember(this, L"ActionProgress");
    if (interactionFloaty)
    {
        FloatyLayer::Get()->RemoveFloaty(interactionFloaty);
        interactionFloaty = 0;
    }
    FormPackage::ReleaseForCreatureTemplate(this);
}

// FUNCTION: 0x006BB890
void CCCreature::UpdateMovement(float dt)
{
    if (!IsDead())
    {
        int ms = (int)(dt * 1000.0);
        MovementController *mc = &movementController;
        MovementPath *path = mc->path;
        if (path->inTheWayState == 4)
        {
            if (path->inTheWayTimerMs > 0)
            {
                path->inTheWayTimerMs -= ms;
                if (mc->state)
                    DropWalk();
            }
            else
                path->inTheWayState = 2;
        }
        else if (path->inTheWayState == 3)
        {
            if (path->inTheWayTimerMs > 0)
                path->inTheWayTimerMs -= ms;
            else
                path->inTheWayState = 0;
        }

        if (mc->IsMoving())
        {
            MoveUpdateFrame u;
            u.milliseconds = ms;
            u.area = GetArea();
            u.position.v = position.v;
            u.direction.v = orientation.v;
            u.direction.z = 0.0;
            {
                Math::Vector4f normal;
                u.direction.v = Vector3::Normalized(&normal, &u.direction)->v;
            }
            RefreshGroundCache();
            unsigned int targetId = mc->moveTargetId;
            u.ground.v = groundVector.v;
            u.target = g_clientExoApp->GetObjectById(targetId);

            if (mc->Update(&u))
            {
                if (IsControlled() && mc->GetPathPointCount() > 0 && !mc->driven)
                {
                    CameraRig *camera = g_clientExoApp->GetCamera();
                    if (camera && !camera->trailing && !camera->IsTrailCountdownRunning())
                        camera->trailCountdown = 0.5f;
                }
                if (!IsRootMotionClipHeld())
                {
                    UpdateController(dt, &u.position);
                    SetOrientation(&u.direction);
                }
                else if (GetAnimation())
                {
                    AnimBase *anim = GetAnimation();
                    RootMotion *root = &anim->rootMotion;
                    if (root->clip && !root->clip->HasGobYaw())
                    {
                        __declspec(align(16)) Vector3 facing;
                        facing.x = orientation.x;
                        facing.y = orientation.y;
                        facing.z = orientation.z;
                        float yaw = Vector3::ToAngle(facing);
                        float pitch = Vector3::Elevation(&facing);
                        float targetYaw = Vector3::ToAngle(u.direction);
                        float targetPitch = Vector3::Elevation(&u.direction);
                        Quaternion rotation = Quaternion::FromYawPitchRoll(targetYaw - yaw, targetPitch - pitch, 0.0f);
                        root->AddRotation(&rotation);
                    }
                }
            }
            else if (IsControlled())
            {
                CameraRig *camera = g_clientExoApp->GetCamera();
                if (camera)
                {
                    camera->trailing = false;
                    camera->trailCountdown = -1.0f;
                }
            }
        }
    }
    CCObject::UpdateMovement(dt);
}

// FUNCTION: 0x006BBB70
void CCCreature::MoveTo(float dt, Math::Vector4f *requested, const Math::Vector4f *rootPosition)
{
    Math::Vector4f current(position.x, position.y, position.z);
    if (!Vector3::NotEquals(&current, requested))
        return;

    MovementController &controller = movementController;
    if (!controller.driven && controller.state != 0 && controller.GetPathPointCount() > 0)
    {
        Math::Vector4f direction;
        Math::Vector4f currentDelta;
        direction.v = _mm_sub_ps(rootPosition->v, requested->v);
        currentDelta.v = _mm_sub_ps(rootPosition->v, current.v);
        float advance = Vector3::Magnitude(direction) - Vector3::Magnitude(currentDelta);

        if (advance > 0.0f)
        {
            direction.x = orientation.x;
            direction.y = orientation.y;
            direction.z = orientation.z;
            requested->v = current.v;
            controller.AdvanceAlongPath(GetArea(), advance, requested, &direction);
        }
        else
        {
            requested->v = current.v;
        }
    }
    UpdateController(dt, requested);
}

// FUNCTION: 0x006BBCB0
void CCCreature::RefreshPoolMemberState()
{
    if (effectsDirty != 0)
    {
        effectsDirty = 0;
        struct
        {
            CCParty *party;
            bool canChange;
        } locals;
        locals.party = g_clientExoApp->GetParty();
        if (locals.party != 0 && locals.party->IsInPartyPool(CGameObject_data.Get()))
        {
            paralyzed.Set(HasParalyzeEffect());
            poisoned.Set(HasPoisonEffect());
            CCCreatureStats *st = stats.Get();
            unsigned int flags = GetEffectsFlags();
            st->SetQuickbarLocked((flags & 0x100) != 0);
            flags = GetEffectsFlags();
            locals.canChange = ((flags >> 9) & 1) == 0;
            canChangeEquipment.Set(locals.canChange);
            RefreshEffectList();
            int controlled;
            if (g_clientExoApp == 0)
                controlled = -1;
            else
                controlled = g_clientExoApp->GetControlledCreatureId();
            if (controlled == (int)CGameObject_data.Get())
                RefreshInputEffectGroups();

            EffectMatcherVector matchers(0);
            EffectMatcher m;
            m.fn = &EffectMatcherVector::TypeIs;
            m.arg = 0x3f1;
            m.flag = 0;
            matchers.push_back(m);
            ECBase::ECDynArray<CGameEffect *> outVec(0);
            if (GetEffectList() != 0)
            {
                GetEffectList()->CollectEffectsMatchingPattern(&outVec, &matchers);
            }
            if ((outVec.Count()) == 1)
            {
                unsigned int id = CGameObject_data.Get();
                CGameEffect **slot = outVec.At(0);
                if ((unsigned int)(*slot)->GetObject(0) == id)
                {
                    isSummonedCreature.Set(false);
                    summonedCreatureId.Set((*outVec.At(0))->GetObject(1));
                }
                else
                {
                    isSummonedCreature.Set(true);
                    summonedCreatureId.Set(-1);
                }
            }
            else
            {
                isSummonedCreature.Set(false);
                summonedCreatureId.Set(-1);
            }
            locals.party->RebuildBar();
        }
    }
}

// FUNCTION: 0x006BBF10
void CCCreature::RemoveItemGhostEffect(CCItem *item)
{
    CCItem *self = item;
    EffectMatcherVector matchers(0);
    EffectMatcher m;
    m.fn = &EffectMatcherVector::DurationTypeIs;
    m.arg = 4;
    m.flag = 0;
    matchers.push_back(m);
    m.fn = &EffectMatcherVector::AbilityIs;
    m.arg = 0x249f4;
    m.flag = 0;
    matchers.push_back(m);
    self->immediate = 1;
    self->RemoveMatchingEffects(&matchers, true);
    self->immediate = 0;
}

// FUNCTION: 0x006BBFC0
void CCCreature::SetGhost(int ghost)
{
    if (this->ghost != ghost)
    {
        if (ghost == 0)
            ForEachHandSlotItem(&CCCreature::RemoveItemGhostEffect);
        else
            ForEachHandSlotItem(&ApplyGhostVfxToItem);
        MovementPath *path = Movement();
        path->LiftObstacle();
    }
    this->ghost = ghost;
    if (physicsController && ghost)
    {
        DestroyPhysicsController();
    }
    else if (!physicsController && !ghost)
    {
        CreatePhysicsController(-1.f, -1.f);
    }
    PlaceObstacle();
}

// FUNCTION: 0x006BC050
bool CCCreature::HandleMessage(const UnequipItemMessage &msg)
{
    CCItem *item = g_clientExoApp->GetItemById(msg.itemId);
    if (item != 0)
    {
        int iVar1 = item->GetSoundVariation();
        int iVar2 = item->GetBaseItemType();
        switch (iVar2)
        {
        case 4: {
            unsigned t = (iVar1 != 0 ? 0x18 : 0x1a);
            iVar1 = t;
            break;
        }
        case 3:
            iVar1 = 0x18;
            break;
        case 2: {
            unsigned t = (iVar1 == 0 ? 0x14 : 0x16);
            iVar1 = t;
            break;
        }
        case 5:
            iVar1 = 0x16;
            break;
        case 6:
            iVar1 = 0x1c;
            break;
        case 8:
            iVar1 = 0x4f;
            break;
        case 1:
            iVar1 = 0x11;
            break;
        case 7:
        default:
            iVar1 = 0x11;
            break;
        }
        {
            GUI::GUIManager::Get()->PlayGUISound(iVar1, L"Click");
        }
        ItemMove move = Unequip(item);
        if (move.success == 0)
        {
            Messages::Send(
                &GUI::InvokeCallbackMessage(L"inventory", L"Inventory.FlashFullOverlay", *move.message.GetText()),
                g_clientExoApp->GetGUISystem());
        }
        equipment.NotifyObservers();
        return true;
    }
    return false;
}

// FUNCTION: 0x006BC290
void CCCreature::RemoveItemStealthEffect(void *item)
{
    EffectMatcherVector matchers(0);
    EffectMatcher matcher;
    matcher.fn = &EffectMatcherVector::DurationTypeIs;
    matcher.arg = 4;
    matcher.flag = 0;
    matchers.push_back(matcher);
    matcher.fn = &EffectMatcherVector::AbilityIs;
    matcher.arg = 0x186eb;
    matcher.flag = 0;
    matchers.push_back(matcher);
    CCItem *c = static_cast<CCItem *>(item);
    c->immediate = 1;
    c->RemoveMatchingEffects(&matchers, true);
    c->immediate = 0;
}

// FUNCTION: 0x006BC340
void CCCreature::ClearHandItemStealth(CCItem *item)
{
    RemoveItemStealthEffect(item);
    item->ApplyLastOnHitPropertyVfx(item);
}

// FUNCTION: 0x006BC360
void CCCreature::ApplyHandItemStealth(CCItem *item)
{
    RemoveItemStealthEffect(item);
    item->RemovePropertyVfx(item);
    CGameEffect *effect = new CGameEffect(4);
    if (effect != 0)
    {
        (effect->durationType) = 4;
        effect->SetInteger(0, s_stealthCrustVfxId);
        effect->abilityId = 0x186eb;
        CGameEffect::SetCreatorFromObjectId(effect, item->CGameObject_data.Get());
        item->AddEffect(effect);
    }
}

// FUNCTION: 0x006BC420
void CCCreature::RefreshHandItemStealth()
{
    if (handItemStealthDirty != 0)
    {
        if (isInParty.Get())
        {
            if (stealthMode != 0)
            {
                ForEachHandSlotItem(&CCCreature::ApplyHandItemStealth);
                handItemStealthDirty = 0;
                return;
            }
            ForEachHandSlotItem(&CCCreature::ClearHandItemStealth);
            handItemStealthDirty = 0;
            return;
        }
        AnimBase *anim = GetAnimation();
        if (anim != 0)
        {
            Graphics::IBaseObject *p = anim->modelLods->currentModel;
            if (p != 0)
            {
                GraphicsStructures::Object *obj = static_cast<GraphicsStructures::Object *>(p);
                if (obj != 0 && obj->physicsObject != 0)
                {
                    ApplyShownInRoomFlag();
                    handItemStealthDirty = 0;
                }
            }
        }
    }
}

// FUNCTION: 0x006BC4B0
void CCCreature::OnHealthChanged(float oldHealth, bool playEffects)
{
    float zero = 0.0f;
    float health = (float)GetHealth();
    if (oldHealth > zero && health <= zero)
    {
        if (playEffects && !IsImmortal())
            ApplyDeathEffect();
        ForScript_ClearPerceptionList();
        if (isInParty.Get())
            GetParty()->UpdateSurvival();
        SetGlow(0);
        if (!HasSimulateDeath(false))
            SEffectsHolder_OnDeath();
        return;
    }
    if (!(oldHealth <= zero))
        return;
    if (health > zero)
    {
        ForScript_ClearAllCommands(1, 0);
        if (playEffects)
            RemoveDeathEffects();
        decayTime = 0;
        if (isInParty.Get())
            GetParty()->UpdateSurvival();
        if (GetArea())
            RefreshTriggerMembership(&position, &position);
        ScriptVariableTable *sv = &scriptVariables;
        if (sv != 0)
        {
            ScriptVariableKey key;
            key.mode = 4;
            if (sv->ForScript_GetLocalInt(&key) == 1)
            {
                key.table = 0;
                key.mode = 4;
                sv->ForScript_SetLocalInt(&key, 0, 0, true);
            }
        }
        RemoveInteractiveEffect();
        if (!HasSimulateDeath(false))
            SEffectsHolder_OnRevive();
    }
}

// FUNCTION: 0x006BC670
void CCCreature::UpdateCorpseDecay(int dtMs)
{
    if (!IsDead())
        return;
    if (!HasTopDeathEffect(true))
        return;
    syncAlign.SetRate(0.0f);
    if (!CanCorpseDecay())
        return;

    int count = (int)s_pendingCorpseIds.size();
    unsigned int limit = CClientOptions::GetCorpseLimit();
    if ((unsigned int)count > limit)
        SetDecayDelay(0);

    decayTime = decayTime + dtMs;
    int t = decayTime;
    if (t < g_timeBeforeDecay)
    {
        int delta = g_timeBeforeDecay - t;
        int remain = delta & ((delta < 0) - 1);
        if (remain < s_corpseFadeMs)
        {
            SetFade((float)remain / (float)s_corpseFadeMs, true);
            if (remain <= s_corpseDecayStepMs && !corpseDecayStarted)
                DecayCorpse(false);
            s_pendingCorpseIds.RemoveValue(CGameObject_data.Get());
            return;
        }
        s_pendingCorpseIds.FindOrAppend(CGameObject_data.Get());
        return;
    }
    SetFade(0.0f, false);
    DecayCorpse(true);
    if (creaturePoolRef.ptr != 0)
        SetActive(false);
    s_pendingCorpseIds.RemoveValue(CGameObject_data.Get());
}

// FUNCTION: 0x006BC7F0
unsigned char CCCreature::Equip(CCItem *item, int slot, int weaponSet)
{
    CCItem *localItem = item;
    InventoryFlagsGuard guard(0x52);

    if (item->GetBaseItemType() == 7 && !item->defaultAmmo.Get())
    {
        DestroyMadeAmmo(weaponSet);
        ItemLocationKey primaryKey(0, 0, ItemLocationKeySlotSet(ScriptConst::INVENTORY_SLOT_MAIN, weaponSet));
        CCItem *primary = equipment.Get()->GetItemAt(primaryKey);
        ItemLocationKey secondaryKey(0, 0, ItemLocationKeySlotSet(ScriptConst::INVENTORY_SLOT_OFFHAND, weaponSet));
        CCItem *secondary = equipment.Get()->GetItemAt(secondaryKey);
        if (primary != 0)
        {
            unsigned short row = primary->baseItemRow;
            int ammoType = 0;
            g_rules->GetInt(6, row, 0xe6203b7e, &ammoType);
            if (ammoType == 0 || ammoType != localItem->GetBaseItem())
            {
                Unequip(primary);
                if (secondary != 0)
                {
                    Unequip(secondary);
                }
            }
        }
    }

    ItemMove move;
    if (slot == ScriptConst::INVENTORY_SLOT_INVALID)
    {
        move = ItemLocation::MoveItemFindingPlace(localItem, equipment.Get());
        equipment.NotifyObservers();
    }
    else
    {
        ItemLocationKey destination(0, 0, ItemLocationKeySlotSet(slot, weaponSet));
        move = ItemLocation::MoveItemTo(localItem, equipment.Get(), &destination);
    }

    if (move.success)
    {
        __pragma(inline_depth(0)) if (!move.displaced.empty())
        {
            __pragma(inline_depth()) InventoryFlagsGuard displacedFlags(0x10);
            SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup> &holder = inventory.Get()->backpack;
            move.MoveItemsTo(holder.Get());
        }
        if (localItem->GetBaseItemType() == 3 || localItem->GetBaseItemType() == 2 || localItem->GetBaseItemType() == 5)
        {
            ItemLocationKey ammoKey(0, 0, ItemLocationKeySlotSet(ScriptConst::INVENTORY_SLOT_RANGEDAMMO, weaponSet));
            CCItem *ammo = equipment.Get()->GetItemAt(ammoKey);
            if (ammo != 0 && !ammo->defaultAmmo.Get())
            {
                Unequip(ammo);
            }
        }
        if (g_clientExoApp->GetParty() != 0)
        {
            unsigned int myId = CGameObject_data.Get();
            if (g_clientExoApp->GetParty()->IsInParty(myId))
            {
                if (g_clientExoApp->GetModule() != 0)
                {
                    if (g_clientExoApp->GetModule()->tutorialControl != 0)
                    {
                        TutorialControl *tutorialControl = g_clientExoApp->GetModule()->tutorialControl;
                        tutorialControl->SendEvent(0x42f, move.key.slot);
                    }
                }
            }
        }
    }

    if (g_clientExoApp->GetGameMode() != 9)
    {
        SetModelRoom();
    }
    stats.Get()->UpdateQuickbarUsable();
    return move.success;
}

// FUNCTION: 0x006BCC30
void CCCreature::LoadEquipItemList(CResGFF *gff, unsigned int *gffStruct, bool replaceInventory)
{
    CCCreature *self = this;
    if (self->loading == 0)
    {
        CResGFF::ListRef list;
        if (gff->GetList(&list, gffStruct, "Equip_ItemList") == 1)
        {
            unsigned int count = gff->GetListCount(&list);
            unsigned int i = 0;
            if (i < count)
            {
                do
                {
                    unsigned int structHandle;
                    gff->GetListElement(&structHandle, &list, i);
                    CCItem *item = new CCItem(-1, 0);
                    if (item != 0)
                    {
                        if (item->LoadFromListEntry(gff, &structHandle) == 0)
                        {
                            delete item;
                        }
                        else
                        {
                            unsigned int slot = gff->GetStructType(&structHandle);
                            unsigned char reason;
                            if (CanEquipItemInSlot(item, slot, &reason))
                            {
                                int success = 0;
                                int setNumber = gff->ReadFieldINT(&structHandle, "SetNumber", &success, -1);
                                Equip(item, slot, setNumber);
                            }
                            else
                            {
                                if (reason == 0)
                                    (*inventory.GetValueAddress())->AddItemFindingPlace(item);
                                else if (reason == 2)
                                    (*inventory.GetValueAddress())->AddItemFindingPlace(item);
                            }
                        }
                    }
                    i = i + 1;
                } while (i < count);
            }
        }
        if (replaceInventory)
        {
            if (inventory.Get() != 0)
            {
                (*inventory.GetValueAddress())->LoadItemsFromTemplate(gff, gffStruct);
            }
        }
    }
}

// FUNCTION: 0x006BCE50
int CCCreature::GetSummonEffectObject()
{
    int result = -1;
    if (isSummonedCreature.Get() != 0)
    {
        EffectMatcherVector matchers(0);
        EffectMatcher m;
        m.fn = &EffectMatcherVector::TypeIs;
        m.arg = 0x3f1;
        m.flag = 0;
        matchers.push_back(m);
        ECBase::ECDynArray<CGameEffect *> found(0);
        EffectList *list = vf04();
        if (list != 0)
        {
            list->CollectEffectsMatchingPattern(&found, &matchers);
        }
        int count = found.InlineSize();
        if (count == 1)
        {
            result = found[0]->GetObject(0);
        }
    }
    return result;
}

// FUNCTION: 0x006BCF50
void CCCreature::UpdateAbilityEffectStatus()
{
    RefreshPoolMemberState();
    ECBase::ECDynArray<CGameEffect *> abilityEffects(0);
    GetAbilityEffects(&abilityEffects);
    ECBase::ECDynArray<unsigned int> seen(0);
    seen.ReserveIfAboveSize(abilityEffects.InlineSize());
    unsigned int i = 0;
loop: {
    if (i >= abilityEffects.size())
        goto done;
    unsigned int id = abilityEffects[i]->abilityId;
    if (!seen.VectorContains(id))
    {
        id = abilityEffects[i]->abilityId;
        seen.push_back(id);
        unsigned int id2 = abilityEffects[i]->abilityId;
        EffectGUIInfo *g = FindInListByAttribute0x58(id2, effectList.GetValueAddress());
        if (g != 0)
            g->SyncFromEffect(abilityEffects[i]);
    }
    ++i;
    goto loop;
}
done:;
}

// FUNCTION: 0x006BD0E0
void CCCreature::ForScript_SetSoundSet(const ECBase::ECString *name, bool updateDefault)
{
    if (soundSetName == *name)
    {
        return;
    }
    if (!soundSetName.empty())
    {
        SoundManager::Get()->UnloadProject(&soundSetName, 0);
    }
    soundSetName = *name;
    if (updateDefault)
    {
        soundSetName_988 = *name;
    }
    if (!name->empty())
    {
        if (SoundManager::Get()->LoadProject(name, 0))
        {
            ECBase::ECString propName(L"Disable2DAProbabilities");
            ECBase::ECString groupName(L"VO");
            int propVal = 0;
            SoundManager::Get()->GetProjectGroupProperty(*name, &groupName, &propName, &propVal);
            if (propVal == 1)
            {
                disable2daProbabilities = true;
            }
            ECBase::ECString tableName;
            ECBase::ECString::Format(&tableName, L"sse_%ls", name->c_str());
            GdaStore *store = g_rules->gdaStore;
            C2DASource *table = store->FindTableByName(&tableName);
            if (table != 0)
            {
                int rowCount = table->vf14();
                int col = table->FindColumn(0xd7bb7367);
                for (int row = 0; row < rowCount; ++row)
                {
                    int entryId;
                    bool hasEntry = table->GetIntByIndices(row, col, &entryId);
                    if (hasEntry)
                    {
                        ECBase::ECString fxe = ECBase::ECString(static_cast<long>(entryId), 0) + L"_m.fxe";
                        if (!soundSetData.Contains(fxe))
                        {
                            Resources res = Resources::FindNoWait(fxe, DAT_00AF0468);
                            if (res.State() != 3)
                            {
                                soundSetData.Insert(fxe, res);
                            }
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x006BD3B0
CCCreature *CCCreature::Clone()
{
    return new CCCreature(*this);
}

// The compiler emits this covariant return adjuster for SmartData::SmartObject::Clone
// (adds +0x18 to adjust CCCreature* to its SmartData::SmartObject base subobject).
// FUNCTION: 0x006BD4A0 CCCreature::Clone

// FUNCTION: 0x006BD4D0
void CCCreature::AIUpdate(float arg)
{
    if (!ThrottleUpdate(&arg))
    {
        DispatchAnimationEvents(false);
        return;
    }
    if (combatantType == ScriptConst::CREATURE_TYPE_COMBATANT)
    {
        unsigned int id = CGameObject_data.Get();
        isInParty.Set(g_clientExoApp->GetParty()->IsInParty(id) == 1);
    }
    UpdateMovementSoundState(arg);
    DispatchAnimationEvents(false);
    UpdateMovement(arg);
    UpdateBodyTilt(arg);
    UpdateLookAt(arg);
    UpdateCorpseDecay((int)(arg * 1000.0));
    if (notHeldByCutscene)
    {
        SetShownInRoom(room != 0 && (room)->GetDarknessLevel() < DAT_00B58750);
    }
    unsigned count = meleeRings.rings.InlineSize();
    for (unsigned int i = 0; i < count; ++i)
    {
        UpdateMeleeRingCentre(i);
    }
    if (combatantType == ScriptConst::CREATURE_TYPE_COMBATANT)
    {
        int cur = isDeadAttribute.Get();
        if (cur != (IsDead() == 1))
        {
            isDeadAttribute.Set(IsDead() == 1);
        }
        unsigned int targetId = combatData->attackTargetId;
        combatTarget.Set(g_clientExoApp->GetCreatureById(targetId));
        if (stats.Get() != 0)
        {
            stats.Get()->TickCooldowns(arg);
        }
        stats.Get()->UpdateQuickbarUsable();
        stats.Get()->RebuildQuickbar();
        UpdateSelectionRing(false);
        stats.Get()->RefreshCreatureAttributes();
        RefreshPoolMemberState();
        RefreshHandItemStealth();
    }
    ApplyFade(false);
    UpdateControllerExtents();
}

// FUNCTION: 0x006BD700
void __cdecl CCCreature::ApplyHeadMorph(CAppearance *appearance, AnimBase *model)
{
    typedef Multithreading::SynchSafePointer<Morph> MorphRef;
    MorphRef morph(*appearance->GetHeadMorph(true));
    ECBase::ECDynArray<ECString> &names = morph.Get()->tintFileNames;
    TintBlock blocks[12];
    for (unsigned i = 0; i < 12; ++i)
    {
        if (i < names.size() && !names[i].empty())
        {
            ECString name(names[i]);
            name.append(L".tnt");
            appearance->LoadTint(&blocks[i], &name);
        }
    }

    appearance->CopySkinColor(&blocks[1], &blocks[0]);
    appearance->CopySkinColor(&blocks[2], &blocks[0]);
    appearance->CopySkinColor(&blocks[3], &blocks[0]);
    blocks[1].Colour(4).Math::VectorUA4f::VectorUA4f(blocks[4].Colour(4));
    blocks[1].Colour(8).Math::VectorUA4f::VectorUA4f(blocks[4].Colour(8));
    blocks[1].Colour(0).y = blocks[4].Colour(0).y;
    blocks[1].Colour(5).Math::VectorUA4f::VectorUA4f(blocks[5].Colour(5));
    blocks[1].Colour(9).Math::VectorUA4f::VectorUA4f(blocks[5].Colour(9));
    blocks[1].Colour(0).z = blocks[5].Colour(0).z;

    {
        ECString name;
        appearance->HeadPartName(&name, 0);
        Morph::NodeInfo &node = FindNode(morph.Get(), name);
        ECBase::ECDynArray<Math::VectorUA4f> *values = node.FindVector4ArrayParameter(&s_tintMaskColoursParamName);
        if (values)
        {
            blocks[1].Colour(0).x = (*values)[0].x;
            blocks[1].Colour(0).y = (*values)[0].y;
            blocks[1].Colour(0).z = (*values)[0].z;
        }
        blocks[6].Colour(4).Math::VectorUA4f::VectorUA4f(blocks[7].Colour(4));
        blocks[6].Colour(5).Math::VectorUA4f::VectorUA4f(blocks[8].Colour(5));
        blocks[6].Colour(2).Math::VectorUA4f::VectorUA4f(blocks[9].Colour(2));
    }

    ECString part;
    appearance->HeadPartName(&part, 0);
    model->AddModelByName(&part, &blocks[1]);
    ApplyFacialHairColor(appearance, model, &part, &blocks[10]);
    ApplyTattooTintParameters(model, &part, &blocks[6]);
    appearance->HeadPartName(&part, 1);
    model->AddModelByName(&part, &blocks[2]);
    appearance->eyeTint = blocks[2];
    appearance->hasEyeTint = true;
    appearance->HeadPartName(&part, 2);
    model->AddModelByName(&part, &blocks[3]);
    ApplyFacialHairColor(appearance, model, &part, &blocks[11]);
    appearance->HeadPartName(&part, 3);
    model->AddModelByName(&part, &blocks[3]);
    appearance->HeadPartName(&part, 5);
    model->AddModelByName(&part, &blocks[3]);
    appearance->HeadPartName(&part, 4);
    model->AddModelByName(&part, &blocks[0]);
    CopyNeckTintToBody(appearance, model, &blocks[0]);
}

// FUNCTION: 0x006BDC70
bool CCCreature::BuildModel(CAppearance *input, char update, unsigned char rebuild, bool preserve)
{
    if (modelBuildAllowed && input)
    {
        AnimBase *anim = GetAnimation();
        if (!anim)
            return false;
        Math::Vector4f pos(0.0f, 0.0f, 0.0f);
        Math::Vector4f dir(0.0f, 0.0f, 0.0f);

        if (!preserve)
        {
            anim->SetPosition(&position);
            anim->SetFacingFromDirection(&orientation, false);
            UpdateRoom();
            SetModelFlag0x80(1);
            pos.v = position.v;
            dir.v = orientation.v;
        }
        if ((unsigned char)input->GetModelKind(0) != 1 && CAppearance::IsCombatHumanoid(input->GetAppearanceType()))
        {
            anim->modelActivatedCallback = 0;
            anim->modelActivatedCallbackArg = 0;
            rebuild |= static_cast<unsigned char>(ReapplyGoreThreshold(input));
            unsigned int id = CGameObject_data.Get();
            anim->modelActivatedCallback = OnModelLoadedCallback;
            anim->modelActivatedCallbackArg = id;
        }
        if (rebuild == 1)
        {
            if (input->loaded == 1 && !preserve)
            {
                SetPosition(&pos, false);
                SetOrientation(&dir);
            }
            AnimBase *current = GetAnimation();
            if (current)
            {
                unsigned int row = appearance->GetAppearanceType(), other = input->GetAppearanceType();
                AnimBase::LoadAppearanceTree(current, row, other, 0x500976ec, input->GetGender(),
                                             appearance->GetGender(), 0);
                AnimBase::LoadAppearanceTree(current, row, other, 0x367842f0, input->GetGender(),
                                             appearance->GetGender(), 0);
                AnimBase::LoadAppearanceTree(current, row, other, 0xeb48d02a, input->GetGender(),
                                             appearance->GetGender(), 0);
                AnimBase::LoadAppearanceTree(current, row, other, 0xde80b418, input->GetGender(),
                                             appearance->GetGender(), 0);
                AnimBase::LoadAppearanceTree(current, row, other, 0x75f492ec, input->GetGender(),
                                             appearance->GetGender(), 0);
                AnimBase::LoadAppearanceTree(current, row, other, 0x4375dac6, input->GetGender(),
                                             appearance->GetGender(), 0);
                AnimBase::LoadAppearanceTree(current, row, other, 0xd56e6e09, input->GetGender(),
                                             appearance->GetGender(), 1);
                ECBase::ECString text;
                if (g_rules->GetString(2, other, 0xc351732a, &text))
                    current->LoadTransitionMap(&text);
                if (stats.Get())
                    stats.Get()->ReapplyAnimationTrees();
            }
        }
        appearance->CopyFrom(input);
        if (update)
        {
            unsigned short originalType = appearance->GetOriginalAppearanceType();
            unsigned short soundType = appearance->GetAppearanceType();
            if (originalType == soundType)
                ForScript_SetSoundSet(&soundSetName_988, false);
            else
            {
                ECBase::ECString text;
                if (g_rules->GetString(2, soundType, 0x1f6b90f1, &text))
                    ForScript_SetSoundSet(&text, false);
            }
            if (g_clientExoApp->GetGameMode() != 9)
            {
                ApplyAllEffects(false);
                unsigned int count = equipment.Get()->CountItems();
                for (unsigned int i = 0; i < count; ++i)
                {
                    CCItem *item = equipment.Get()->GetItemByIndex(i);
                    if (item)
                        item->ApplyAllEffects(false);
                }
            }
            movementController.SetAppearanceType(appearance->appearanceType, GetGender());
            AnimBase *current = GetAnimation();
            if (current)
            {
                MoveUpdateFrame info;
                info.milliseconds = 0;
                info.area = GetArea();
                info.position.v = position.v;
                info.direction.v = orientation.v;
                RefreshGroundCache();
                info.ground.v = groundVector.v;
                movementController.CreateAnimController(&info, current, GetGender());
            }
            SetCombatTrees(IsInCombat());
            UpdateSelectionRing(true);
            RebuildPhysicsAtPosition();
            UpdateCoarseSelectionActor();
            MarkPlacementDirty(true);
            CreateMeleeRings();
            if (ForScript_IsHumanoid())
            {
                RefreshWeaponStyleTrees();
                AddWeaponAnimationTrees(0);
                UpdateWeaponTrees(0, 0);
                SetBodyOverlayWeightSlot0(s_wieldBodyOverlayWeight);
            }
        }
        if (!preserve)
        {
            if (!IsDead())
                GetLookAt()->Enable();
            else
                GetLookAt()->ResetToNeutralNoRestart();
            GetLookAt()->StartPartClips();
            Play(GetNextAnimation(), 1.0f, -1.0f, 1);
        }
        if (!g_clientExoApp->saveLoadProxy->importingAppearanceOnly && portraitRenderer)
        {
            ApplySavedPortraitSettings();
            portraitRenderer->Render(true, true, true);
        }
        SetupMovementPath();
        ApplyGoreLevel(input);
        SetSoundMaterials(preserve);
        SetBodyOverlayWeightSlot1(-1.0f);
        ReplayEffectAnimation(0);
    }
    return true;
}

// FUNCTION: 0x006BE330
bool CCCreature::HandleMessage(const EquipItemMessage &msg)
{
    CCItem *item = g_clientExoApp->GetItemById(msg.itemId);
    if (item != 0)
    {
        int sound = item->GetSoundVariation();
        int type = item->GetBaseItemType();
        int row;
        switch (type)
        {
        case 4:
            row = sound == 0 ? 0x19 : 0x17;
            break;
        case 3:
            row = 0x17;
            break;
        case 2:
            row = sound != 0 ? 0x15 : 0x13;
            break;
        case 5:
            row = 0x15;
            break;
        case 6:
            row = 0x1b;
            break;
        case 8:
            row = 0x4e;
            break;
        case 1:
            row = 0xe;
            break;
        default:
            row = 0xe;
            break;
        }
        InventoryFlagsGuard guard(0x80);
        if (Equip(item, msg.equipSlot, -1))
        {
            GUI::GUIManager::Get()->PlayGUISound(row, L"Click");
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x006BE480
bool CCCreature::HandleMessage(const SetSoundSetMessage &msg)
{
    ForScript_SetSoundSet(&msg.name, false);
    soundSetName_988 = msg.name;
    return true;
}

// FUNCTION: 0x006BE4B0
void CCCreature::Update()
{
    static const float s_partyCheckPeriod = 3000.0f;
    if (!active)
        return;

    GameModeController *controller = g_clientExoApp->gameModeController;
    GameMode *mode = controller->currentModeObject;
    if (!mode)
        return;
    if (mode->modeNumber == 4 &&
        static_cast<GameModeDialog *>(controller->modes[4])->IsParticipant(CGameObject_data.Get()))
        return;

    unsigned __int64 start = Clock::Microseconds();
    CCParty *party = GetParty();
    bool controlled = false;
    bool inParty = false;
    if (party)
    {
        inParty = party->IsInParty(CGameObject_data.Get()) == 1;
        int id;
        if (!g_clientExoApp)
            id = -1;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        controlled = id == CGameObject_data.Get();
    }

    objectTimer->Update();
    int delta = objectTimer->deltaMilliseconds;
    float ms = (float)delta;
    float dt = ms * 0.001f;
    bool ambient = false;
    ScriptVariableTable *table = &scriptVariables;
    if (!inParty && table)
    {
        int flags;
        {
            ScriptVariableKey key;
            key.mode = 1;
            flags = scriptVariables.ForScript_GetLocalInt(&key);
        }
        ambient = (flags & 1) > 0;
        if (ambient)
        {
            ambientAccumulatorMs += ms;
            if (ambientAccumulatorMs > s_partyCheckPeriod)
            {
                ambientAccumulatorMs = 0.0;
                if (!(flags & 0x40))
                {
                    unsigned id = -1;
                    if (party && party->FindMemberWithinRange2D(&position, s_partyRangeSquared, &id))
                    {
                        int owner = CGameObject_data.Get();
                        CScriptEvent *event = new CScriptEvent;
                        event->type = 0x402;
                        event->creator = owner;
                        event->SetObject(0, id);
                        event->target = owner;
                        RunEventScript(event);
                    }
                }
            }
            UpdateIdleTwitch();
        }
    }

    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification> &objectId = CGameObject_data;
    if (roomId == -1)
        UpdateRoom();
    UpdateEffects();
    CGameEffect *effect = GetEffectList()->GetTopAnimationEffect();
    if (effect && !effect->invalid)
    {
        if (!HasCommandOfType(0x20))
            QueueExecuteEffect(effect);
        if (HasTopDeathEffect(false) && GetHealth() > 0 && GetPlayingAnimation() != 1 &&
            IsAnimationLooping(GetPlayingAnimation()))
            SetCurrentHealth(0, 1);
    }
    if (!visible)
        UpdateCorpseDecay(delta);

    if (!combatantType)
    {
        if (mode->RunsPerception())
            UpdatePerception();
        if (!isStatue)
        {
            inPartyByte = isInParty.Get() || (party && party->IsNonPartyFollower(CGameObject_data.Get()));
            UpdateThreatTable();
            TickApproachTimer();
            CheckRoamDistance();
            combatData->ClearTargetIfGone();
            CCCombatData *data = combatData;
            stats.Get()->UpdateRegeneration(delta, data->combatState == 1);
            unsigned count = meleeRings.rings.RawFirstRef() == 0
                                 ? 0
                                 : meleeRings.rings.RawLastRef() - meleeRings.rings.RawFirstRef();
            for (unsigned i = 0; i < count; ++i)
                RefreshMeleeRing(i);
            if (controlled && party)
                party->Update(dt);
            if (!ambient)
                UpdateIdleTwitch();
        }
    }

    if (heartbeatPeriod > 0.0f)
    {
        heartbeatTimer += dt;
        if (heartbeatPeriod < heartbeatTimer)
        {
            CScriptEvent *event = new CScriptEvent();
            event->creator = objectId.Get();
            event->type = 0x51;
            event->SetFloat(0, heartbeatTimer);
            g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, objectId.Get(), objectId.Get(), 10, event);
            heartbeatTimer = 0.0;
        }
    }
    StepCommands((int)start, (int)(start >> 32));
}

// FUNCTION: 0x006BE980
int CCCreature::LoadFromStruct(Gff4::BlockRef *saveStruct)
{
    Gff4::BlockRef *block = saveStruct;
    if (block->block)
    {
        SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
        const unsigned char loadingNow = proxy->importingHero;
        if (!loadingNow && !proxy->importingAppearanceOnly)
            spawnEventSent = 1;
        else
            spawnEventSent = 0;
        CCObject::LoadFromStruct(block);
        importance = -1;
        if (block->HasField(Gff4::FieldId::SavegameObjectImportance) &&
            !block->IsFieldUnset(Gff4::FieldId::SavegameObjectImportance))
            importance = block->GetRawDword(Gff4::FieldId::SavegameObjectImportance,
                                            reinterpret_cast<const unsigned int &>(importance));
        unsigned savedValue;
        if (block->HasField(Gff4::FieldId::SavegamePartyMembers))
        {
            unsigned char def = 0;
            signed char state = block->GetUInt8(Gff4::FieldId::SavegamePartyMembers, def);
            if (state == ScriptConst::FOLLOWER_STATE_ACTIVE || state == ScriptConst::FOLLOWER_STATE_LOCKEDACTIVE)
                active = 1;
            if (state && g_clientExoApp->GetParty())
            {
                unsigned id = CGameObject_data.Get();
                g_clientExoApp->GetParty()->SetFollowerState(id, state);
                playerId = GetPlayer(g_clientExoApp)->GetPlayerId();
            }
        }
        if (block->HasField(Gff4::FieldId::SavegameNonPartyMembers))
        {
            unsigned char def = 0;
            if (block->GetUInt8(Gff4::FieldId::SavegameNonPartyMembers, def) && g_clientExoApp->GetParty())
            {
                unsigned id = CGameObject_data.Get();
                g_clientExoApp->GetParty()->ForScript_AddNonPartyFollower(id);
            }
        }
        {
            if (combatantType == 0)
            {
                Gff4::Handle ref = block->GetReferenceField(Gff4::FieldId::SavegameCreatureStats);
                Gff4::BlockRef data(0, 0, 0);
                if (ref.block)
                    data = ref.ResolveReference();
                else
                    data = block->GetStructField(Gff4::FieldId::SavegameCreatureStats);
                if (data.block && stats.Get())
                    (*stats.GetValueAddress())->LoadFromStruct(&data);
                UpdateCanLevelUp();
            }
            if (HasTopDeathEffect(false) && GetHealth() > 0)
                SetCurrentHealth(0, 1);
            if (block->HasField(Gff4::FieldId::SavegamePartyMemberSubstate))
            {
                savedValue = 0;
                unsigned id = CGameObject_data.Get();
                GetParty()->ForScript_SetFollowerSubState(
                    id, block->GetRawDword(Gff4::FieldId::SavegamePartyMemberSubstate, savedValue));
                unsigned char def8 = 0;
                id = CGameObject_data.Get();
                GetParty()->ForScript_SetFollowerLocked(
                    id, block->GetUInt8(Gff4::FieldId::SavegamePartyMemberLocked, def8) != 0);
                def8 = 1;
                id = CGameObject_data.Get();
                GetParty()->ForScript_SetFollowPartyLeader(
                    id, block->GetUInt8(Gff4::FieldId::SavegamePartyMemberFollow, def8) != 0);
            }
            if (block->HasField(Gff4::FieldId::SavegameTacticsHasTable))
            {
                unsigned char def = 0;
                bool enabled = block->GetUInt8(Gff4::FieldId::SavegameTacticsHasTable, def) != 0;
                if (enabled)
                {
                    EnsurePartyTactics();
                    if (tactics.Get())
                        tactics.Get()->Load(block);
                }
            }
            {
                unsigned char def = (unsigned char)stealthMode;
                SetStealthEnabled(block->GetUInt8(Gff4::FieldId::SavegameCreatureStealth, def));
            }
            {
                unsigned def = groupId;
                ForScript_SetGroupId(block->GetRawDword(Gff4::FieldId::SavegameGroupID, def));
            }
            {
                unsigned char def = isPlotGiver;
                SetPlotGiver(block->GetUInt8(Gff4::FieldId::SavegameIsPlotGiver, def) != 0);
            }
            {
                unsigned char def = (unsigned char)ghost;
                ghost = block->GetUInt8(Gff4::FieldId::SavegameCreatureIsGhost, def);
            }
            if (block->HasField(Gff4::FieldId::SavegameCreatureIsStatue))
            {
                unsigned char def = 0;
                isStatue = block->GetUInt8(Gff4::FieldId::SavegameCreatureIsStatue, def) != 0;
            }
            if (block->HasField(Gff4::FieldId::SavegameCreatureItemsScaled))
            {
                unsigned char def = 0;
                equippedItemsScaled = block->GetUInt8(Gff4::FieldId::SavegameCreatureItemsScaled, def) != 0;
            }
            {
                unsigned char def = (unsigned char)trackable;
                trackable = block->GetUInt8(Gff4::FieldId::SavegameCreatureTrackable, def);
            }
            if (block->HasField(Gff4::FieldId::SavegameCreatureRace))
            {
                unsigned char def = (unsigned char)GetRacialType();
                SetRacialType(block->GetUInt8(Gff4::FieldId::SavegameCreatureRace, def));
            }
            if (block->HasField(Gff4::FieldId::SavegameCreatureInteractive))
            {
                unsigned char def = interactive;
                SetObjectInteractive(block->GetUInt8(Gff4::FieldId::SavegameCreatureInteractive, def) != 0);
            }
            {
                unsigned char def = controllable;
                ForScript_SetControllable(block->GetUInt8(Gff4::FieldId::SavegameCreatureControllable, def) != 0);
            }
            if (block->HasField(Gff4::FieldId::SavegameCreatureClassRankList))
            {
                Gff4::BlockRef list;
                block->GetStructListField(&list, Gff4::FieldId::SavegameCreatureClassRankList);
                if (list.block)
                {
                    unsigned count = list.GetListCount();
                    unsigned i = 0;
                    if (count > 0)
                    {
                        unsigned defClass = 0;
                        savedValue = 0;
                        do
                        {
                            const Gff4::BlockRef *__restrict element =
                                (list.GetStructListElement(&Gff4::BlockRef(), i));
                            Gff4::BlockRef data = *element;
                            unsigned classId = data.GetRawDword(Gff4::FieldId::SavegameCreatureClassID, defClass);
                            unsigned classRank = data.GetRawDword(Gff4::FieldId::SavegameCreatureClassRank, savedValue);
                            ForScript_SetClassRank(classId, classRank);
                            ++i;
                        } while (i < count);
                    }
                }
            }
            equipment.Get()->Load(block);
            inventory.Get()->Load(block);
            bodyBagId = block->GetRawDword(Gff4::FieldId::SavegameBodybagID, bodyBagId);
            {
                unsigned def = rank.Get();
                unsigned value = block->GetRawDword(Gff4::FieldId::SavegameCreatureRank, def);
                rank.Set(value);
            }
            if (block->HasField(Gff4::FieldId::SavegameObjectTreasureGroup))
                treasureCategory = block->GetRawDword(Gff4::FieldId::SavegameObjectTreasureGroup,
                                                      reinterpret_cast<const unsigned int &>(treasureCategory));
            if (block->HasField(Gff4::FieldId::SavegameAppearance))
            {
                Gff4::BlockRef list = block->GetStructField(Gff4::FieldId::SavegameAppearance);
                appearance->LoadFromStruct(&list);
            }
        }
        if (block->HasField(Gff4::FieldId::SavegameDefaultSoundSet))
            soundSetName_988 = block->GetStringById(Gff4::FieldId::SavegameDefaultSoundSet, soundSetName);
        if (block->HasField(Gff4::FieldId::SavegamePlayerSoundSet))
        {
            ECBase::ECString name = block->GetStringById(Gff4::FieldId::SavegamePlayerSoundSet, soundSetName);
            ForScript_SetSoundSet(&name, false);
        }
        if (block->HasField(Gff4::FieldId::SavegamePlayerPortraitPitch))
        {
            float value = ReadPortraitFloat(*block, Gff4::FieldId::SavegamePlayerPortraitPitch);
            (*portraitProperties.GetValueAddress())->f58 = value;
        }
        if (block->HasField(Gff4::FieldId::SavegamePlayerPortraitYaw))
        {
            float value = ReadPortraitFloat(*block, Gff4::FieldId::SavegamePlayerPortraitYaw);
            (*portraitProperties.GetValueAddress())->f5c = value;
        }
        if (block->HasField(Gff4::FieldId::SavegamePlayerPortraitDistance))
        {
            float value = ReadPortraitFloat(*block, Gff4::FieldId::SavegamePlayerPortraitDistance);
            (*portraitProperties.GetValueAddress())->f60 = value;
        }
        if (block->HasField(Gff4::FieldId::SavegamePlayerPortraitPositionH))
        {
            float value = ReadPortraitFloat(*block, Gff4::FieldId::SavegamePlayerPortraitPositionH);
            (*portraitProperties.GetValueAddress())->f64 = value;
        }
        if (block->HasField(Gff4::FieldId::SavegamePlayerPortraitPositionV))
        {
            float value = ReadPortraitFloat(*block, Gff4::FieldId::SavegamePlayerPortraitPositionV);
            (*portraitProperties.GetValueAddress())->f68 = value;
        }
        if (block->HasField(Gff4::FieldId::SavegamePlayerPortraitTint))
        {
            float fallback;
            memset(&fallback, 0, sizeof(fallback));
            (*portraitProperties.GetValueAddress())
                ->portraitTint.Set(block->GetFloat(Gff4::FieldId::SavegamePlayerPortraitTint, fallback));
        }
        if (block->HasField(Gff4::FieldId::SavegamePlayerPortraitExpression))
        {
            float value = ReadPortraitFloat(*block, Gff4::FieldId::SavegamePlayerPortraitExpression);
            (*portraitProperties.GetValueAddress())->expressionTime = value;
        }
        {
            unsigned char def = canChangeEquipment.Get();
            canChangeEquipment.Set(block->GetUInt8(Gff4::FieldId::SavegameCreatureCanChangeEquipment, def) != 0);
        }
        if (block->HasField(Gff4::FieldId::SavegameCreatureShowAsAllyOnMap))
        {
            unsigned char def = showAsAllyOnMap.Get();
            bool value = block->GetUInt8(Gff4::FieldId::SavegameCreatureShowAsAllyOnMap, def) != 0;
            showAsAllyOnMap.Set(value);
        }
        if (block->HasField(Gff4::FieldId::SavegameCreatureMinimizedSkillHeaderList))
        {
            Gff4::BlockRef list;
            block->GetStructListField(&list, Gff4::FieldId::SavegameCreatureMinimizedSkillHeaderList);
            if (list.block)
            {
                savedValue = list.GetListCount();
                unsigned i = 0;
                if (savedValue > 0)
                {
                    unsigned short def = 0;
                    ECBase::ECDynArray<SmartData::Attribute<short> > *headers = minimizedSkillHeaders.GetValueAddress();
                    do
                    {
                        const Gff4::BlockRef *__restrict element =
                            (list.GetStructListElement(&Gff4::BlockRef(), i));
                        Gff4::BlockRef data = *element;
                        short value = data.GetUInt16(Gff4::FieldId::SavegameCreatureAbilityHeaderID, def);
                        {
                            SmartData::Attribute<short> header(value);
                            headers->push_back(header);
                        }
                        ++i;
                    } while (i < savedValue);
                }
            }
        }
        if (block->HasField(Gff4::FieldId::SavegameCreatureMinimizedTalentHeaderList))
        {
            Gff4::BlockRef list;
            block->GetStructListField(&list, Gff4::FieldId::SavegameCreatureMinimizedTalentHeaderList);
            if (list.block)
            {
                savedValue = list.GetListCount();
                unsigned i = 0;
                if (savedValue > 0)
                {
                    unsigned short def = 0;
                    ECBase::ECDynArray<SmartData::Attribute<short> > *headers =
                        minimizedTalentHeaders.GetValueAddress();
                    do
                    {
                        const Gff4::BlockRef *__restrict element =
                            (list.GetStructListElement(&Gff4::BlockRef(), i));
                        Gff4::BlockRef data = *element;
                        short value = data.GetUInt16(Gff4::FieldId::SavegameCreatureAbilityHeaderID, def);
                        {
                            SmartData::Attribute<short> header(value);
                            headers->push_back(header);
                        }
                        ++i;
                    } while (i < savedValue);
                }
            }
        }
        proxy = g_clientExoApp->saveLoadProxy;
        if (!proxy->importingHero && !proxy->importingAppearanceOnly &&
            block->HasField(Gff4::FieldId::SavegameCreatureHeartbeatInterval))
            heartbeatPeriod = block->GetFloat(Gff4::FieldId::SavegameCreatureHeartbeatInterval, heartbeatPeriod);
        if (block->HasField(Gff4::FieldId::SavegameCreatureRoamCenter) &&
            !block->IsFieldUnset(Gff4::FieldId::SavegameCreatureRoamCenter))
        {
            Math::Vector4f def;
            def.x = roamCenter.x;
            def.y = roamCenter.y;
            def.z = roamCenter.z;
            roamCenter.v = block->ReadVector3ById(&Math::Vector4f(), Gff4::FieldId::SavegameCreatureRoamCenter, def)->v;
        }
        if (block->HasField(Gff4::FieldId::SavegameCreatureRoamRadius) &&
            !block->IsFieldUnset(Gff4::FieldId::SavegameCreatureRoamRadius))
        {
            float def = roamDistance;
            roamDistance = block->GetFloat(Gff4::FieldId::SavegameCreatureRoamRadius, def);
        }
        if (block->HasField(Gff4::FieldId::SavegameCreaturePoolName) &&
            !block->IsFieldUnset(Gff4::FieldId::SavegameCreaturePoolName))
        {
            void *const def = 0;
            ECBase::ECString name = block->GetStringById(Gff4::FieldId::SavegameCreaturePoolName,
                                                         *reinterpret_cast<const ECBase::ECString *>(&def));
            if (!name.empty())
            {
                creaturePoolRef.Ensure(name);
                if (block->HasField(Gff4::FieldId::SavegameCreaturePoolAvailable))
                {
                    unsigned def = 0;
                    creaturePoolRef.SetAvailable(block->GetUInt8(Gff4::FieldId::SavegameCreaturePoolAvailable,
                                                                 *(const unsigned char *)&def) != 0);
                }
            }
        }
        if (block->HasField(Gff4::FieldId::SavegameCreatureNoPermDeath) &&
            !block->IsFieldUnset(Gff4::FieldId::SavegameCreatureNoPermDeath))
        {
            unsigned def = 0;
            noPermanentDeath =
                block->GetUInt8(Gff4::FieldId::SavegameCreatureNoPermDeath, *(const unsigned char *)&def);
        }
        if (block->HasField(Gff4::FieldId::SavegameCreatureTimeSinceDeath) &&
            !block->IsFieldUnset(Gff4::FieldId::SavegameCreatureTimeSinceDeath))
        {
            unsigned int def = 0;
            decayTime = block->GetRawDword(Gff4::FieldId::SavegameCreatureTimeSinceDeath, def);
        }
        return 1;
    }
    spawnEventSent = 0;
    return 0;
}

// FUNCTION: 0x006BF710
bool CCCreature::ApplySpawnDead()
{
    CGameEffect *eff = 0;
    int result = 0;
    ScriptVariableTable *vars = &scriptVariables;
    unsigned char savedActive = active;
    unsigned char savedDeact = deactivationPending;
    active = 1;
    deactivationPending = 0;
    if (vars != 0)
    {
        result = GetLocalIntByMode(vars, 4);
        switch (result)
        {
        case -1: {
            immediate = 1;
            RemoveDeathEffects();
            EffectMatcherVector filter(&EffectMatcherVector::TypeIs, 0x415, false);
            RemoveMatchingEffects(&filter, true);
            immediate = 0;
        }
        break;
        case 1:
            SetCurrentHealth(0, 1);
            break;
        case 2:
            if (!HasSimulateDeath(true))
            {
                eff = new CGameEffect(0x415);
                unsigned int id = Get();
                eff->SetCreator(id);
                eff->durationType = ScriptConst::EFFECT_DURATION_TYPE_PERMANENT;
                eff->engineParams.SetFlag(4, 1);
                AddEffect(eff);
                SEffectsHolder_OnDeath();
            }
            break;
        }
    }
    active = savedActive;
    deactivationPending = savedDeact;
    return result != 0;
}

struct KillerDeathMatcher : EffectMatcher
{
    int padding;
};

// FUNCTION: 0x006BF8A0
int CCCreature::GetKillerDeathAnimation()
{
    int result = 0;
    ECBase::ECDynArray<CGameEffect *> list(0);
    {
        KillerDeathMatcher m;
        EffectMatcherVector filter(m, &EffectMatcherVector::TypeIs, 7, false);
        CollectEffects(&list, &filter, true);
    }
    if (list.RawFirst() != 0)
    {
        int n = (list.RawLast() - list.RawFirst());
        if (n != 0)
        {
            CGameEffect **p = ((unsigned int)n > 0) ? list.RawFirst() : &ECBase::ECDynArray<CGameEffect *>::s_default;
            unsigned id = (*p)->creatorId;
            CClientExoApp *app = g_clientExoApp;
            CCCreature *creature = app->GetCreatureById(id);
            if (creature != 0)
            {
                CombatTreeSetRecord record = creature->combatData->GetCombatTreeSetRecord();
                int w = record.weaponSet;
                if (w == CCCombatData::s_weaponSetWS.weaponSet || w == CCCombatData::s_weaponSetOW.weaponSet)
                {
                    result = 0x16c;
                }
                else if (w == CCCombatData::s_weaponSetTW.weaponSet)
                {
                    result = 0x16d;
                }
                else if (w == CCCombatData::s_weaponSetDW.weaponSet)
                {
                    result = 0x16e;
                }
            }
        }
    }
    return result;
}

// FUNCTION: 0x006BF9F0 IntegerToECString<CCCreature *>

// FUNCTION: 0x006BFAE0 SmartData::Attribute<CCCreature *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetTextInto

// FUNCTION: 0x006BFB00 SmartData::Attribute<CCCreature *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetText

// FUNCTION: 0x006BFC80
bool CCCreature::OnAnimEventDeathblowDieMerge(AnimEvent *animEvent)
{
    int anim = GetKillerDeathAnimation();
    if (anim != 0)
    {
        ResetRootMotion();
        Play(anim, 1.0f, -1.0f, 0);
        return true;
    }
    return false;
}

// FUNCTION: 0x006BFCD0
bool __cdecl CAppearance::SetupHeadParts(CAppearance *a, AnimBase *sink)
{
    bool high;
    unsigned kind = a->GetModelKind(0);

    TintBlock body;
    a->LoadBodyTint(&body);
    a->LoadSkinTint(&body);
    TintBlock eye;
    TintBlock hair;
    a->LoadEyeTint(&eye);
    a->LoadHairTint(&hair);
    ECBase::ECDynArray<TintBlock> parts(0);
    ECBase::ECString mesh(L"mesh1");

    switch (kind)
    {
    case 1:
    case 2: {
        sink->ApplyMaterialOverrides(parts);
        sink->SetHeraldryMap(0, L"");
        ECBase::ECString mask = a->GetBodyTintMaskFile();
        if (!sink->SetTintMask(&mesh, &mask) || !sink->AddModelByName(&mesh, &body))
            return false;
        break;
    }
    case 4: {
        sink->ApplyMaterialOverrides(parts);
        sink->SetHeraldryMap(0, L"");
        ECBase::ECString mask = a->GetBodyTintMaskFile();
        if (mask.size() > 0)
        {
            sink->SetTintMask(&mesh, &mask);
            sink->AddModelByName(&mesh, &body);
        }
        Multithreading::SynchSafePointer<GraphicsStructures::Morph> morph(*a->GetHeadMorph(true));
        if (!morph.target)
        {
            ECBase::ECString part = a->PartModelName(255, 0, true);
            a->HeadPartName(&part, 0);
            mask = a->GetTattooMaskFile();
            if (mask.size() > 0)
            {
                TintBlock tattoo;
                a->LoadTattooTint(&tattoo);
                sink->SetTintMask(&part, &mask);
                sink->AddModelByName(&part, &tattoo);
            }
            a->HeadPartName(&part, 1);
            sink->AddModelByName(&part, &eye);
            a->eyeTint = eye;
            a->hasEyeTint = true;
            a->HeadPartName(&part, 2);
            sink->AddModelByName(&part, &hair);
            a->HeadPartName(&part, 3);
            sink->AddModelByName(&part, &hair);
            a->HeadPartName(&part, 5);
            sink->AddModelByName(&part, &hair);
        }
        else
        {
            high = sink->ownerLodLevel > 1;
            sink->modelLods->currentModel->SetMorph(&morph, high);
            CCCreature::ApplyHeadMorph(a, sink);
        }
        break;
    }
    case 8: {
        ECBase::ECDynArray<ECBase::ECString> names(0);
        a->BodyModels(&names, &parts);
        a->ApplySkinTintToParts(body, &parts);
        sink->ApplyMaterialOverrides(parts);
        sink->SetHeraldryMap(0, L"");
        Multithreading::SynchSafePointer<GraphicsStructures::Morph> morph(*a->GetHeadMorph(true));
        if (!morph.target)
        {
            ECBase::ECString part;
            a->HeadPartName(&part, 0);
            sink->AddModelByName(&part, &body);
            a->HeadPartName(&part, 1);
            sink->AddModelByName(&part, &eye);
            a->eyeTint = eye;
            a->hasEyeTint = true;
            a->HeadPartName(&part, 2);
            sink->AddModelByName(&part, &hair);
            a->HeadPartName(&part, 3);
            sink->AddModelByName(&part, &hair);
            a->HeadPartName(&part, 5);
            sink->AddModelByName(&part, &hair);
        }
        else
        {
            high = sink->ownerLodLevel > 1;
            sink->modelLods->currentModel->SetMorph(&morph, high);
            CCCreature::ApplyHeadMorph(a, sink);
        }
        break;
    }
    default:
        return false;
    }
    ApplyModelScale(a, sink);
    UpdateHeadPartVisibility(a, sink);
    return true;
}

// FUNCTION: 0x006C04C0
void CCCreature::OnModelLoaded(int mode)
{
    AnimBase *anim = GetAnimation();
    if (mode == 0)
    {
        if (anim != 0)
        {
            anim->SetPosition(&position);
            anim->SetFacingFromDirection(&orientation, false);
            if (pendingAppearance != 0)
            {
                CAppearance::SetupHeadParts(pendingAppearance, anim);
                BuildModel(pendingAppearance, pendingModelUpdate, pendingModelRebuild, pendingModelPreserve);
                if (pendingAppearance != 0)
                {
                    delete pendingAppearance;
                    pendingAppearance = 0;
                }
                CreateMeleeRings();
                SetActive(IsActive());
                CCCreatureStats *st = stats.Get();
                if (st != 0)
                {
                    unsigned int count = st->activeModalAbilities.Count();
                    for (unsigned int i = 0; i < count; ++i)
                    {
                        st->SetAbilityGuiAttribute(*st->activeModalAbilities.GetOrDefault(i), 1);
                    }
                }
                RecheckWeaponsDrawn(true, false);
                SetIsStatue(isStatue);
            }
        }
    }
    else if (mode == 1)
    {
        if (GetModelLodLevel() < 2 && appearance != 0 && appearance->hasEyeTint)
        {
            ECBase::ECString headPart;
            appearance->HeadPartName(&headPart, 1);
            AnimBase *anim2 = GetAnimation();
            if (anim2 != 0)
            {
                anim2->AddModelByName(&headPart, &appearance->eyeTint);
            }
        }
        syncAlign.RefreshWithPartner();
        handItemStealthDirty = 1;
    }
    ApplyFade(true);
}

// FUNCTION: 0x006C06F0
int CCCreature::ReadFields(CResGFF *gff, unsigned int *structHandle, unsigned int flagsIn)
{
    int success;
    unsigned int flags = flagsIn;
    CCObject::ReadFields(gff, structHandle, flags);
    importance = gff->ReadFieldINT(structHandle, "Importance", &success, importance);
    appearance->ReadFields(gff, structHandle, flags);
    CreateAnimBase(appearance->GetModelKind(0));
    stats.Get()->LoadFromTemplate(gff, structHandle, flags);
    SetTag(&gff->ReadFieldCExoString(structHandle, "Tag", &success, tagText));
    int race = GetRacialType();
    race = gff->ReadFieldINT(structHandle, "Race", &success, race);
    SetRacialType(race);
    unsigned int oldGroup = groupId;
    ForScript_SetGroupId(gff->ReadFieldDWORD(structHandle, "GroupId", &success, oldGroup));
    int oldPackage = package;
    package = gff->ReadFieldINT(structHandle, "Package", &success, oldPackage);
    int oldPackageAI = packageAI;
    packageAI = gff->ReadFieldINT(structHandle, "PackageAI", &success, oldPackageAI);
    SmartData::Attribute<int> *rankAttr = &rank;
    int rankCur = rankAttr->Get();
    int rankRead = gff->ReadFieldINT(structHandle, "Rank", &success, rankCur);
    rankAttr->Set(rankRead);
    int oldTreasureCategory = treasureCategory;
    treasureCategory = gff->ReadFieldINT(structHandle, "TreasureCategory", &success, oldTreasureCategory);
    int oldCombatant = combatantType;
    combatantType = gff->ReadFieldINT(structHandle, "Combatant", &success, oldCombatant);
    if (gff->GetFieldType(structHandle, "SoundSet", -1) == 0xb)
    {
        ResRef ref = gff->ReadFieldCResRef(structHandle, "SoundSet", &success, ResRef(""));
        if (success != 0)
        {
            if (ref.IsNotEmpty())
            {
                ECBase::ECString name;
                ref.ToString(&name);
                unsigned int pos = name.rfind(L'.');
                if (pos != 0xffffffff)
                    name = name.CheckedSubstring(0, pos);
                soundSetName_988 = name;
                ForScript_SetSoundSet(&name, false);
            }
        }
    }
    int oldNoPerm = noPermanentDeath;
    noPermanentDeath = gff->ReadFieldBYTE(structHandle, "NoPermDeath", &success, (unsigned char)oldNoPerm);
    unsigned char ct = charType;
    SetIsPlayerCharacter(gff->ReadFieldBYTE(structHandle, "CharType", &success, ct));
    unsigned char selectable = interactive;
    unsigned char sel = gff->ReadFieldBYTE(structHandle, "IsSelectable", &success, selectable);
    SetObjectInteractive(sel != 0);
    SetPlotGiver(gff->ReadFieldBYTE(structHandle, "IsPlotGiver", &success, isPlotGiver) != 0);
    trackable = gff->ReadFieldINT(structHandle, "Trackable", &success, trackable);
    unsigned char wd = combatData->templateWeaponsDrawn;
    combatData->templateWeaponsDrawn = gff->ReadFieldBYTE(structHandle, "WeaponsDrawn", &success, wd) != 0;
    int sm = gff->ReadFieldBYTE(structHandle, "StealthMode", &success, (unsigned char)stealthMode);
    SetStealthEnabled(sm);
    stealthRadius = gff->ReadFieldFLOAT(structHandle, "StealthRadius", &success, stealthRadius);
    LoadEquipItemList(gff, structHandle, true);
    int dialogSuccess = 0;
    ResRef dlgRes = gff->ReadFieldCResRef(structHandle, "DialogResRef", &dialogSuccess, resRef);
    if (dialogSuccess != 0)
    {
        resRef.CopyLowered(dlgRes);
        dialogNotEmpty = resRef.IsNotEmpty() != 0;
    }
    if (flags == 2)
    {
        ApplySpawnDead();
        ChooseAmbientIdle();
    }
    return 1;
}

// FUNCTION: 0x006C0BF0
bool CCCreature::OnAnimationEvent(AnimationEvent *event, bool skip)
{
    if (!skip)
    {
        bool handled = false;
        switch (event->type)
        {
        case 1:
            OnAnimEventAttackImpact(event);
            handled = true;
            break;
        case 2:
            OnAttackImpactReactionEvent(event);
            handled = true;
            break;
        case 7: {
            const wchar_t *value = event->value;
            GetCastRecord()->eventName.Assign(value);
            RaiseAbilityImpact(event);
            handled = true;
            break;
        }
        case 0x1c:
            handled = OnDecapitateEvent(event);
            break;
        case 0x1d:
            handled = OnAnimEventDecapitateVFX(event);
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            handled = OnEquipAnimationEvent(event);
            break;
        case 0x15:
            handled = OnAnimEventWeaponBlocked(event);
            break;
        case 0x1e:
            OnAnimEventDeathblowDamage(event);
            handled = true;
            break;
        case 0x1f:
            handled = OnDeathblowAttackEvent(event);
            break;
        case 0x20:
            handled = OnAnimEventDeathblowDieMerge(event);
            break;
        case 0x22:
        case 0x25:
            handled = OnAttachPointEvent(event);
            break;
        case 0x23:
            DisableControllerCollision();
            handled = true;
            break;
        case 0x24:
            EnableControllerCollision();
            handled = true;
            break;
        case 8: {
            const wchar_t *value = event->value;
            field_0xCF4 = ECBase::ECString(value).WideToLongSigned();
            break;
        }
        case 0x27:
        case 0x28:
            handled = OnHideShowNodeEvent(event);
            break;
        }
        PlayAnimationEventSound(event);
        ForwardAnimationEventToMovementController(event);
        if (!handled)
        {
            handled = CCObject::OnAnimationEvent(event, false);
        }
        return handled;
    }
    PlayAnimationEventSound(event);
    return true;
}

// FUNCTION: 0x006C0DE0
bool BuildAppearanceModel(CAppearance *appearance, AnimBase *anim, bool mode, unsigned id)
{
    appearance->hasEyeTint = false;
    if (g_clientExoApp && g_clientExoApp->saveGame && g_clientExoApp->GetCreatureById(id) &&
        g_clientExoApp->GetCreatureById(id)->charType == 1 &&
        !appearance->GetHeadMorph(true)->target)
    {
        unsigned short type = appearance->appearanceType;
        unsigned short original = appearance->originalAppearanceType;
        if (type == original)
        {
            Gff4::BlockRef list;
            SaveGame *save = g_clientExoApp->saveGame;
            Gff4::BlockRef root = save->GetPlayerCharCharStruct();
            if (root.block && (root.GetStructFieldRef(&list, 0x4236), list.block) && list.GetListCount() > 0)
            {
                unsigned int count = list.GetListCount();
                unsigned char *data = new unsigned char[count];
                for (unsigned int i = 0; i < count; ++i)
                    data[i] = list.GetListElementByte(i);
                Gff4::ImageView source(data, count);
                GraphicsStructures::MorphBuilderXML builder(
                    D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver());
                if (builder.Load(&source))
                {
                    Multithreading::SynchSafePointer<GraphicsStructures::Morph> morph(builder.TakeMorph());
                    if (morph.target)
                        appearance->morphRef = morph;
                }
                delete[] data;
            }
        }
    }
    ECBase::ECDynArray<ECBase::ECString> names(0);
    ECBase::ECString name;
    switch (appearance->GetModelKind(0))
    {
    case 1:
    case 2:
        name = appearance->PartModelName(255, 0, true);
        if (!name.size())
            return false;
        names.push_back(name);
        if (!AnimBase::LoadAppearanceModels(anim, &names, id, mode, appearance))
            return false;
        break;
    case 4:
        appearance->HeadModels(&names, true, 1);
        anim->AddLodModelName(names.At(1), 2);
        anim->AddLodModelName(names.At(1), 3);
        anim->AddLodModelName(names.At(5), 2);
        anim->AddLodModelName(names.At(5), 3);
        name = appearance->PartModelName(255, 0, true);
        if (!name.size())
            return false;
        names.push_back(name);
        if (!AnimBase::LoadAppearanceModels(anim, &names, id, mode, appearance))
            return false;
        break;
    case 8:
        appearance->HeadModels(&names, true, 1);
        anim->AddLodModelName(names.At(1), 2);
        anim->AddLodModelName(names.At(1), 3);
        anim->AddLodModelName(names.At(5), 2);
        anim->AddLodModelName(names.At(5), 3);
        {
            ECBase::ECDynArray<TintBlock> tints(0);
            appearance->BodyModels(&names, &tints);
            if (!AnimBase::LoadAppearanceModels(anim, &names, id, mode, appearance))
                return false;
        }
        break;
    default:
        return false;
    }
    if (!mode)
        return CAppearance::SetupHeadParts(appearance, anim);
    return true;
}

// FUNCTION: 0x006AA0B0 MessageRegistry::RegisterHandler<CCCreature,AcquireItemMessage,{CCCreature::HandleMessage,0}>

// FUNCTION: 0x006AA130 MessageRegistry::RegisterHandler<CCCreature,AcquireAllItemsMessage,{CCCreature::HandleMessage,0}>

// FUNCTION: 0x006AA1B0 MessageRegistry::RegisterHandler<CCCreature,DropItemMessage,{CCCreature::HandleMessage,0}>

// FUNCTION: 0x006AA230 MessageRegistry::RegisterHandler<CCCreature,DisplayFloatyMessage,{CCCreature::HandleMessage,0}>

// FUNCTION: 0x006AA2B0 MessageRegistry::RegisterHandler<CCCreature,SetQuickslotMessage,{CCCreature::HandleMessage,0}>

// FUNCTION: 0x006AD5F0 MessageRegistry::RegisterHandler<CCCreature,SwitchWeaponSetMessage,{CCCreature::HandleMessage,0}>

// FUNCTION: 0x006AD670 MessageRegistry::RegisterHandler<CCCreature,SwitchWeaponSetNowMessage,{CCCreature::HandleMessage,0}>

// FUNCTION: 0x006B0E90 MessageRegistry::RegisterHandler<CCCreature,ShowAbilityHeaderMessage,{CCCreature::HandleMessage,0}>

// FUNCTION: 0x006B9DD0 MessageRegistry::RegisterHandler<CCCreature,PlaySoundSetEntryMessage,{CCCreature::HandleMessage,0}>

// FUNCTION: 0x006B9E50 MessageRegistry::RegisterHandler<CCCreature,HideAbilityHeaderMessage,{CCCreature::HandleMessage,0}>

// FUNCTION: 0x006BD420 MessageRegistry::RegisterHandler<CCCreature,UnequipItemMessage,{CCCreature::HandleMessage,0}>

// FUNCTION: 0x006BFB80 MessageRegistry::RegisterHandler<CCCreature,EquipItemMessage,{CCCreature::HandleMessage,0}>

// FUNCTION: 0x006BFC00 MessageRegistry::RegisterHandler<CCCreature,SetSoundSetMessage,{CCCreature::HandleMessage,0}>

// FUNCTION: 0x006C1310
void CCCreature::RegisterMessageHandlers()
{
    MessageRegistry::Get()->RegisterHandler<CCCreature, AcquireItemMessage, &CCCreature::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<CCCreature, AcquireAllItemsMessage, &CCCreature::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<CCCreature, DropItemMessage, &CCCreature::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<CCCreature, EquipItemMessage, &CCCreature::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<CCCreature, UnequipItemMessage, &CCCreature::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<CCCreature, SwitchWeaponSetMessage, &CCCreature::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<CCCreature, SwitchWeaponSetNowMessage, &CCCreature::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<CCCreature, DisplayFloatyMessage, &CCCreature::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<CCCreature, SetQuickslotMessage, &CCCreature::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<CCCreature, SetSoundSetMessage, &CCCreature::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<CCCreature, PlaySoundSetEntryMessage, &CCCreature::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<CCCreature, HideAbilityHeaderMessage, &CCCreature::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<CCCreature, ShowAbilityHeaderMessage, &CCCreature::HandleMessage>();
}

// FUNCTION: 0x006C13B0
void CCCreature::OnModelLoadedCallback(unsigned int creatureId, int mode)
{
    CCCreature *c = g_clientExoApp->GetCreatureById(creatureId);
    if (c != 0)
    {
        c->OnModelLoaded(mode);
    }
}

// FUNCTION: 0x006C13E0
void CCCreature::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        CCCreature::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x006C1400
bool CCCreature::SetAppearance(CAppearance *requested, bool async, bool flag, bool force)
{
    if (!modelBuildAllowed)
        return true;
    if (!requested)
        return true;

    AnimBase *anim = GetAnimation();
    if (!anim)
        return false;

    bool changed;
    if (force || appearance->GetAppearanceType() != requested->GetAppearanceType())
        goto differentAppearance;
    {
        unsigned char currentGender = appearance->gender;
        unsigned char requestedGender = requested->gender;
        if (currentGender != requestedGender)
            goto differentAppearance;
    }
    changed = false;
    goto appearanceCompared;

differentAppearance:
    changed = true;
appearanceCompared:
    bool rebuild = !flag;
    if (rebuild)
    {
        SetSceneControlled(1);
        if (GetModelLodLevel() == -1)
        {
            if (CGameObject_data.Get() == g_clientExoApp->GetControlledCreatureId())
            {
                SetModelLodLevel(0);
            }
            else if (g_clientExoApp->GetGameMode() == 9)
            {
                SetModelLodLevel(g_lodManager.BandOfObject(this, 1));
            }
            else
            {
                for (int level = 3; level > -1; --level)
                {
                    if (!(anim->UnavailableLevels() & (1 << level)))
                    {
                        SetModelLodLevel(level);
                        break;
                    }
                }
                if (GetModelLodLevel() == -1)
                    SetModelLodLevel(3);
            }
        }

        lodClass = 1;
        unsigned int objectId = CGameObject_data.Get();
        anim->modelActivatedCallback = OnModelLoadedCallback;
        anim->modelActivatedCallbackArg = objectId;

        if (changed)
        {
            if (!force)
                stats.Get()->CheckModalAbilities(0, 0, 1);
            unsigned int targetId = CGameObject_data.Get();
            CProjectileManager *projectiles = g_clientExoApp->projectileManager;
            projectiles->RemoveProjectilesStuckInTarget(targetId);
            RemoveVisualEffects();
            ReloadHeldItemModels();
            unsigned int row = (requested)->appearanceType;
            if (!CAppearance::IsCombatHumanoid((unsigned short)row))
                AddWeaponAnimationTrees(2);
        }

        CAppearance *modelAppearance = (CAppearance *volatile &)requested;
        if (async)
        {
            pendingAppearance = new CAppearance;
            pendingAppearance->CopyFrom(requested);
            modelAppearance = pendingAppearance;
            pendingModelUpdate = changed;
            pendingModelRebuild = rebuild;
            pendingModelPreserve = flag;
        }
        if (!BuildAppearanceModel(modelAppearance, anim, async, CGameObject_data.Get()))
        {
            if (pendingAppearance)
            {
                delete pendingAppearance;
                pendingAppearance = 0;
            }
            return false;
        }
    }

    if (!async || !rebuild)
        return BuildModel(requested, changed, rebuild, flag);
    return true;
}

// FUNCTION: 0x006C16E0
void CCCreature::OnItemEquipped(CCItem *item, int slot)
{
    if (!item)
        return;
    if (item->IsTwoHanded())
    {
        Equipment *eq = equipment.Get();
        CCItem *other = eq->slots.ItemIn(ScriptConst::INVENTORY_SLOT_OFFHAND);
        if (other)
            Unequip(other);
    }
    if (slot == ScriptConst::INVENTORY_SLOT_OFFHAND)
    {
        Equipment *eq = equipment.Get();
        CCItem *other = eq->slots.ItemIn(ScriptConst::INVENTORY_SLOT_MAIN);
        if (other && other->IsTwoHanded())
            Unequip(other);
    }
    item->wearerId = CGameObject_data.Get();
    equipment.NotifyObservers();
    if (!loading)
    {
        stats.Get()->ApplyItemStats(item, 1.0f);
        item->ApplyProperties(this, item);
    }
    appearance->SetSlotFromItem(slot, item);
    RefreshWeaponStyleTrees();
    ApplyWieldModelTrees(item, 0);
    bool hand = slot == ScriptConst::INVENTORY_SLOT_MAIN || slot == ScriptConst::INVENTORY_SLOT_OFFHAND ||
                slot == ScriptConst::INVENTORY_SLOT_RANGEDAMMO;
    CAppearance *current = appearance;
    SetAppearance(current, false, hand, false);
    RefreshWieldedWeapons(slot);
    if (!hand)
        item->ApplyAllEffects(false);
    else
    {
        if (isInParty.Get() && stealthMode)
            ApplyHandItemStealth(item);
        if (ghost)
            ApplyGhostVfxToItem(item);
    }
    stats.Get()->ReapplyPassivesForCondition();
    if (IsEventEnabled(ScriptConst::EVENT_TYPE_EQUIP) == 1 && !item->defaultAmmo.Get())
    {
        bool flag = (g_inventoryFlags >> 7) & 1;
        CScriptEvent *ev = new CScriptEvent;
        ev->type = ScriptConst::EVENT_TYPE_EQUIP;
        ev->creator = CGameObject_data.Get();
        ev->SetObject(0, item->CGameObject_data.Get());
        ev->SetInteger(0, slot);
        ev->SetInteger(1, flag);
        g_clientExoApp->aiMaster->DeliverNow(item->CGameObject_data.Get(), CGameObject_data.Get(), 10, ev);
    }
    if (g_clientExoApp->GetParty())
    {
        CClientExoApp *app = g_clientExoApp;
        CCCreature *hero = app->GetCreatureById(g_clientExoApp->GetParty()->GetHero());
        if (hero && hero->CGameObject_data.Get() == CGameObject_data.Get())
            g_clientExoApp->GetParty()->heroEquipmentChanged = true;
    }
}

// The creature's appearance through an inline accessor (the call's argument
// is read after the hand flag is computed).
static __forceinline CAppearance *CreatureAppearance(const CCCreature *creature)
{
    return creature->appearance;
}

// FUNCTION: 0x006C19F0
void CCCreature::OnItemUnequipped(CCItem *item, int slot)
{
    if (item != 0)
    {
        item->wearerId = 0xffffffff;
        equipment.NotifyObservers();
        item->RemoveCreatedEffects(this, 0xffffffff);
        stats.Get()->ApplyItemStats(item, -1.0f);
        item->RemoveAllEffects();
        if (!HasLootableBodyBag())
        {
            appearance->ClearInventorySlot(slot, item);
            RefreshWeaponStyleTrees();
            ApplyWieldModelTrees(item, 2);
            SetAppearance(CreatureAppearance(this), false,
                          slot == ScriptConst::INVENTORY_SLOT_MAIN || slot == ScriptConst::INVENTORY_SLOT_OFFHAND ||
                              slot == ScriptConst::INVENTORY_SLOT_RANGEDAMMO,
                          false);
            RefreshWieldedWeapons(slot);
        }
        stats.Get()->ReapplyPassivesForCondition();
        if (IsEventEnabled(ScriptConst::EVENT_TYPE_UNEQUIP) == 1)
        {
            if (!item->defaultAmmo.Get())
            {
                CScriptEvent *ev = new CScriptEvent();
                ev->type = ScriptConst::EVENT_TYPE_UNEQUIP;
                ev->creator = CGameObject_data.Get();
                ev->SetObject(0, item->CGameObject_data.Get());
                ev->SetInteger(0, slot);
                g_clientExoApp->aiMaster->DeliverNow(item->CGameObject_data.Get(), CGameObject_data.Get(), 10, ev);
            }
        }
        if (g_clientExoApp->GetParty() != 0)
        {
            CClientExoApp *app = g_clientExoApp;
            unsigned int hero = g_clientExoApp->GetParty()->GetHero();
            CCCreature *creature = app->GetCreatureById(hero);
            if (creature != 0)
            {
                unsigned int heroId = creature->CGameObject_data.Get();
                unsigned int ownId = CGameObject_data.Get();
                if (heroId == ownId)
                {
                    g_clientExoApp->GetParty()->heroEquipmentChanged = 1;
                }
            }
        }
    }
}

// FUNCTION: 0x006C1BF0
int CCCreature::RebuildAppearanceFromEquipment()
{
    if (appearanceSnapshot == 0)
        return 0;
    int result = 1;
    CAppearance local;
    local.CopyFrom(appearance);
    local.ClearSlots();

    int activeSet = equipment.Get()->GetActiveWeaponSet();
    {
        ItemIteratorHandle it(equipment.Get());
        while (it.IsValid())
        {
            CCItem *item = IteratorCurrent(it);
            int slotSet = it.GetLocation().set;
            if (item != 0 && (slotSet == -1 || slotSet == activeSet))
            {
                local.SetSlotFromItem(it.GetLocation().slot, IteratorCurrent(it));
            }
            IteratorNext(it);
        }
    }

    if (local.IsDifferentFrom(appearance))
    {
        appearance->CopyFrom(&local);
        result = SetAppearance(appearance, false, false, false);
        ReapplyGoreThreshold(appearance);
        ApplyGoreLevel(appearance);
    }

    if (appearanceSnapshot != 0)
    {
        delete appearanceSnapshot;
        appearanceSnapshot = 0;
    }
    return result;
}

// FUNCTION: 0x006C1E00
int CCCreature::LoadAppearance(CAppearance *a, bool async, bool flag, bool force)
{
    SetAppearance(a, async, flag, force);
    return 1;
}

// FUNCTION: 0x006C1E30
void CCCreature::ForScript_LoadItemsFromTemplate(void *resref, bool destroyInventory)
{
    CExoGFF *gff = new CExoGFF(&ResRef(*static_cast<const ECBase::ECString *>(resref)), 0x7eb);
    int loaded = gff->loaded;
    if (loaded != 0)
    {
        bool savedModelBuildAllowed = modelBuildAllowed;
        modelBuildAllowed = false;
        ECBase::ECDynArray<CCItem *> equipped(0);
        equipment.Get()->AppendItemsTo(&equipped);
        for (unsigned int i = 0; i < equipped.size(); ++i)
        {
            equipped[i]->ForScript_DestroyObject(0);
        }
        if (destroyInventory)
        {
            ECBase::ECDynArray<CCItem *> carried(0);
            inventory.Get()->AppendItemsTo(&carried);
            for (unsigned int i = 0; i < carried.size(); ++i)
            {
                carried[i]->ForScript_DestroyObject(0);
            }
        }
        unsigned int root;
        gff->GetRootStruct(&root);
        LoadEquipItemList(gff, &root, destroyInventory);
        modelBuildAllowed = savedModelBuildAllowed;
        CAppearance *app = appearance;
        SetAppearance(app, false, false, true);
    }
    delete gff;
}

// FUNCTION: 0x006C2010
void CCCreature::OnCreated(bool async)
{
    if (&scriptVariables != 0)
    {
        ScriptVariableKey key;
        key.mode = 11;
        bool hasLocal = scriptVariables.ForScript_GetLocalInt(&key) != 0;
        if (hasLocal)
        {
            SetControllerInteractionCount(0);
        }
    }
    CAppearance *a = appearance;
    unsigned short type = a->appearanceType;
    movementController.SetAppearanceType(type, GetGender());
    int attr = CGameObject_data.Get();
    g_clientExoApp->GetModule()->SetNamedSlot(&tagText, attr);
    CAppearance *ap = appearance;
    LoadAppearance(ap, async, false, true);
    int id = g_clientExoApp->GetControlledCreatureId();
    if (!IsHostileTo(id))
    {
        ResetTwitchCountdown(rand() % 5000);
    }
    else
    {
        ResetTwitchCountdown(-(int)CRules::GetGlobalFloat(13, 0x3fc13de1, 0.0f));
    }
    if (HasTopDeathEffect(false))
    {
        AddInteractiveEffect();
    }
    ECBase::ECString label;
    ECBase::ECString::Format(&label, L"(%u)%ls", CGameObject_data.Get(), tagText.c_str());
    CCCreature *self = this;
    self->vf70(label.c_str());
    self->vf64();
}

// Folded with CCPlaceable::SetPlotGiver (0x0074E6A0).
void CCCreature::SetPlotGiver(bool flag)
{
    if (static_cast<unsigned char>(flag) != isPlotGiver)
    {
        isPlotGiver = flag;
        Journal *journal = g_clientExoApp->GetJournal();
        if (journal != 0)
        {
            unsigned int id = CGameObject_data.Get();
            if (flag)
            {
                journal->AddPlotGiver(id);
                UpdatePlotMarker();
                return;
            }
            journal->RemovePlotGiver(id);
        }
        UpdatePlotMarker();
    }
}

Messages::ClassInfo CCCreature::s_classInfo = {-1, 0};

// ItemPossessor's slot 5: the body the exe shares at 0x007EBCF0 (Store's).
unsigned int CCCreature::GetOwnerId()
{
    return CGameObject_data.Get();
}

// CCCreature's plain .data, in the exe's order (0x00C021B8..0x00C021CC).
int CCCreature::s_stealthCrustVfxId = 90284;
int g_timeBeforeDecay = 60000;
int CCCreature::s_corpseFadeMs = 2000;
int CCCreature::s_corpseDecayStepMs = 1500;

// FUNCTION: 0x00AD1390 `dynamic initializer for 'DAT_00c353bc''
// FUNCTION: 0x00AD7180 `dynamic atexit destructor for 'DAT_00c353bc''
MapWithDescriptor DAT_00c353bc((LocString()));
// FUNCTION: 0x00AD13C0 `dynamic initializer for 'DAT_00c353f4''
// FUNCTION: 0x00AD7190 `dynamic atexit destructor for 'DAT_00c353f4''
MapWithDescriptor DAT_00c353f4((LocString()));
// FUNCTION: 0x00AD13F0 `dynamic initializer for 'DAT_00c3542c''
// FUNCTION: 0x00AD71A0 `dynamic atexit destructor for 'DAT_00c3542c''
MapWithDescriptor DAT_00c3542c((LocString()));
// FUNCTION: 0x00AD1420 `dynamic initializer for 'DAT_00c35464''
// FUNCTION: 0x00AD71B0 `dynamic atexit destructor for 'DAT_00c35464''
MapWithDescriptor DAT_00c35464((LocString()));

// FUNCTION: 0x00AD1450 `dynamic initializer for 'CCCreature::s_tintMaskColoursParamName''
// FUNCTION: 0x00AD70A0 `dynamic atexit destructor for 'CCCreature::s_tintMaskColoursParamName''
ECBase::ECString CCCreature::s_tintMaskColoursParamName(L"mml_vTintMaskColours");

// FUNCTION: 0x00AD1470 `dynamic initializer for 'CCCreature::s_coarseSelectionActorName''
// FUNCTION: 0x00AD70B0 `dynamic atexit destructor for 'CCCreature::s_coarseSelectionActorName''
ECBase::ECString CCCreature::s_coarseSelectionActorName(L"CoarseSelectionActor");

// FUNCTION: 0x00AD1490 `dynamic initializer for 'CCCreature::s_pendingCorpseIds''
// FUNCTION: 0x00AD7170 `dynamic atexit destructor for 'CCCreature::s_pendingCorpseIds''
ECBase::ECDynArray<unsigned int> CCCreature::s_pendingCorpseIds(0);

extern const float g_defaultCreatureHeight = 1.75f;
const float CCCreature::s_partyRangeSquared = 2500.0f;
