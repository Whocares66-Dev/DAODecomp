// The original translation unit of the object 0x0069E260..0x006C21C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include <new>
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
#include "Gff4/StructReader.h"
#include "Gff4/FlatFile.h"
#include "Gff4/TemplateView.h"
#include "SmartData/Attribute.h"
#include "TlkString.h"
class CreatureProperty;
// Out-of-line specializations already defined in other plain .objs (verified in measure.map).
template <> __declspec(noalias) SmartData::Attribute<unsigned int>::Attribute(const unsigned int &) throw();
template <> __declspec(noalias) SmartData::Attribute<bool>::Attribute(const bool &) throw();
template <> __declspec(noalias) SmartData::Attribute<float>::Attribute(const float &) throw();
template <> __declspec(noalias) SmartData::Attribute<short>::Attribute(const short &) throw();
template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() const throw()
{
    return this->value;
}
template <> SmartData::Attribute<ECBase::ECString>::Attribute(const ECBase::ECString &);
template <> SmartData::Attribute<TlkString>::Attribute(const LocString &);
template <> SmartData::Attribute<float>::~Attribute();
template <> SmartData::Attribute<unsigned int>::~Attribute();
template <> SmartData::Attribute<int>::~Attribute();
template <> SmartData::Attribute<short>::~Attribute();
template <> SmartData::Attribute<TlkString>::~Attribute();
template <> SmartData::Attribute<ECBase::ECString>::~Attribute();
template <> void *ECBase::ECDynArray<CreatureProperty *>::At(unsigned int);
template <> void ECBase::PoolString::resize(ECBase::PoolString::size_type);
template <> void ECBase::ECDynArray<ECBase::ECString>::Clear(bool);
template <> void std::vector<void *>::push_back(void *const &);
template <> void std::list<unsigned int>::push_back(const unsigned int &);
#include "CRules.h"
#include "CCParty.h"
#include "CreatureAbilities.h"
#include "CodexEntry.h"
#include "CClientOptions.h"
#include "NoWinClassMacros.h"
#define NOMINMAX
#define FADE_MAX(x) ((x) > 0.0f ? (x) : 0.0f)
#define FADE_MIN(x) ((x) < 1.0f ? (x) : 1.0f)
#include "ECBase/ECStringHashParams.h"
#include "Gff4/FieldIds.h"
#include "Math/Vector3f.h"
#include "EffectVectorStorage.h"
#include "Graphics/IRenderableNode.h"
#include "CCCreature.h"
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
#include "Abilities.h"
#include "FormPackage.h"
#include "AnimationEvent.h"
#include "ShowAbilityHeaderMessage.h"
#include "MinimizedAbilityHeaderList.h"
#include "Physics/IPhysicsScene.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/MaterialObjectInstance.h"
#include "ECResMan/TypeList.h"
#include "PlayerSteering.h"
#include "CProjectile.h"
#include "CProjectileManager.h"
#include "ExploredAreaMap.h"
#include "Eclipse/IGraphicsInternal.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "Conversation.h"
#include "EclipseGame.h"
#include "CCPlaceable.h"
#include "CClientExoApp.h"
#include "CCItem.h"
#include "CCArea.h"
#include "CExoGFF.h"
#include "GameModeDialog.h"
#include "CutscenePlayer.h"
#include "MovementPath.h"
#include "GroupHostility.h"
#include "ObjectTimer.h"
#include "Clock.h"
#include "CameraRig.h"
#include "CScriptEvent.h"
#include <math.h>
#include "AppearanceCache.h"
#include "Location.h"
#include "MovementAnimController.h"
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
#include "ECStack.h"
#include "CurrentActionQueue.h"
#include "SubAction.h"
#include <dao_x87.h>
#include "CCAreaOfEffectObject.h"
#include "CAmbientDialogManager.h"
#include "AnimModelLods.h"
#include "Physics/PhysicsObject.h"
#include "InputModes.h"
#include "SoundManager.h"
#include "GraphicsStructures/ObjectNode.h"
#include "AcquireAllItemsMessage.h"
#include "GUI/InvokeCallbackMessage.h"
#include "LoadVFXTask.h"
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
#include "StringPairEntry.h"
#include "MoveUpdateFrame.h"
#include "Graphics/MaterialObject.h"
#include "StringHandlePair.h"
#include "LodManager.h"
#include "NameRegistry.h"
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
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "TintFile.h"
#include "Gff4/Template.h"
#include "MapWithDescriptor.h"
#include "AnimationRequest.h"
#include "CVirtualMachine.h"
#include "LocString.h"
#include "Animation/AnimationManager.h"
#include "ObjectMap.h"
#include "CGameObjectArray.h"
#include "EventListener.h"
#include "AnimationPlacement.h"
#include "SpellRimSlots.h"
#include "Input.h"
#include "CameraControllerExplore.h"
#include "Math/Plane.h"
#include "World.h"
#include "GameModeLoadingState.h"
#include "RepairItemMessage.h"
#include "AttachRuneToItemMessage.h"
#include "DetachRuneFromItemMessage.h"
#include "Messages/DataStream.h"
#include "EC/ChunkManager.h"
#include "CScriptLocation.h"
#include "CooldownEntry.h"
#include "CooldownManager.h"
#include "GUI/GUILoading.h"
#include "QuickslotEntry.h"
#include "SetFullScreenGUIMessage.h"
#include "WorldMap.h"
#include "ClientScriptCommand.h"
#include "AnimBaseVFX.h"
#include "Animation/KeyedEntryList.h"
#include "AnimBaseHead.h"
#include "AnimBaseParts.h"
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "Animation/AnimationTree.h"
#include "AnimTbi.h"
#include "AnimBase/TreeClipCache.h"
#include "GraphicsStructures/ObjectNodeWeapontrail.h"
#include <cmath>
#include "ClampedUnitFloat.h"
#include "Gff4/Block.h"
#include "Gff4/File.h"
#include "SoundPlayParams.h"
#include "SaveSchema.h"
#include "Gff4/RootedFile.h"
#include "CCCreature/LockedQueue.h"
#include "GUI/DragData.h"
#include <sstream>

unsigned int AcquireAllItemsMessage::GetType::s_guard;
unsigned int AcquireItemMessage::GetType::s_guard;
unsigned int DropItemMessage::GetType::s_guard;
unsigned int EquipItemMessage::GetType::s_guard;
unsigned int HideAbilityHeaderMessage::GetType::s_guard;
unsigned int SetQuickslotMessage::GetType::s_guard;
unsigned int ShowAbilityHeaderMessage::GetType::s_guard;
unsigned int SwitchWeaponSetNowMessage::GetType::s_guard;
unsigned int UnequipItemMessage::GetType::s_guard;

typedef unsigned long DWORD;
extern "C" unsigned long __stdcall GetTickCount();

template __declspec(noinline) void std::vector<int>::push_back(const int &);

// The exe's 0x00631890 (followerStates key test): `!empty() && find != end`.
template <>
inline __declspec(noinline) ECBase::ECHashMap<unsigned int, FollowerInfo>::size_type ECBase::ECHashMap<
    unsigned int, FollowerInfo>::_Mybase::count(const unsigned int &key) const
{
    return !empty() && const_cast<_Hash *>(this)->find(key) != end();
}

extern CClientExoApp *g_clientExoApp;

extern const float DAT_00B0F284; // 0.35f: min party-member personal-space radius stored in CreatePhysicsController

extern const double DAT_00B0FED8; // 0.35 (double): min party-member personal-space radius comparison threshold

extern const float DAT_00B0F280; // 1.426f: min party-member controller height stored in CreatePhysicsController

extern const double DAT_00B0FEE0; // 1.426 (double): min party-member controller height comparison threshold

// CCCreature tuning constants in .rdata (0x00B0F270..0x00B0F2AC; 0x00B0F264/68/6C/80/84 are in
// ScriptingConstants.cpp and GameConstants.cpp; 0x00B0F2A4 is Math::EPSILON). External linkage keeps
// the non-COMDAT .rdata block intact.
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

int __cdecl rand();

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
    if (world->GetCellData(static_cast<void *>(&location), &cell, 0))
    {
        surfaceRow = cell;
    }
}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

extern const float DAT_00B58750;

EffectGUIInfo *FindInListByAttribute0x58(int id, ECBase::ECDynArray<EffectGUIInfo *> *list);

int g_timeBeforeDecay = 60000;

CRules *g_rules;

class CCCreatureStats;

class CCParty;

extern AppearanceCache g_appearanceCache;

extern ECBase::ECString g_emptyString;

bool AttachWeaponPart(AnimBaseWield *param_1, CAppearance *param_2, unsigned char param_3,
                      unsigned char param_4); // 0x006A1350 (no header yet)

extern CTlkTable *g_tlkTable;

extern const bool DAT_00AF1111; // true (1): female gender argument for CTlkTable::SetGender

extern const bool DAT_00AF1110; // false (0): male gender argument for CTlkTable::SetGender

extern CClientOptions *g_ClientOptions;

class ItemLocation;

extern CRules *g_rules; // 0x00C1D090 (no header declares it)

class CCItem;

class CCCreature;

class CreatureProperties;

template __declspec(noinline) std::pair<std::list<Command *>::iterator, bool>::pair();

template __declspec(noinline) std::pair<std::list<SubAction *>::iterator, bool>::pair();

template <>
void std::_Tree<
    std::_Tset_traits<unsigned long, std::less<unsigned long>, std::allocator<unsigned long>, true> >::clear();

// The input mode names are the caller's temporaries (no /GS buffer cookie, as
// the original): inline helpers taking them by const reference (AGENTS.md's
// string rules).
static __forceinline void PushInputMode(const ECBase::ECString &name)
{
    static_cast<InputModes *>(InputModes::Get())->Push(&name);
}

static __forceinline void PopInputMode(const ECBase::ECString &name)
{
    static_cast<InputModes *>(InputModes::Get())->Pop(name);
}

class SoundPlayParams;

extern const float g_defaultCreatureHeight;

// The node name is the caller's temporary, built before the lookup's receiver.
static __forceinline GraphicsStructures::ObjectNode *FindNodeNamed(Graphics::IAnimatable *animatable,
                                                                   const ECBase::ECString &name)
{
    return animatable->FindNodeByName(&name);
}

// Each bone name is the caller's temporary (no /GS buffer cookie).
static __forceinline GraphicsStructures::ObjectNode *FindBoneNamed(Graphics::IAnimatable *skeleton,
                                                                   const ECBase::ECString &name)
{
    return skeleton->FindNodeByName(&name);
}

namespace Messages
{
bool Send(const GUI::InvokeCallbackMessage &, void *);

}

unsigned int g_inventoryFlags;

class InventoryFlagsGuard
{
  public:
    unsigned int old;
    __forceinline InventoryFlagsGuard(unsigned int flags = 0x424) : old(g_inventoryFlags)
    {
        g_inventoryFlags |= flags;
    }
    __forceinline ~InventoryFlagsGuard()
    {
        g_inventoryFlags = old;
    }
};

static __forceinline unsigned int CreatureOwnerId(CCCreature *c)
{
    return c->CGameObject_data.Get();
}

extern unsigned int g_inventoryFlags;

struct InventoryFlagGuard
{
    unsigned int saved;
    InventoryFlagGuard()
    {
        g_inventoryFlags = (saved = g_inventoryFlags) | 2;
    }
    ~InventoryFlagGuard()
    {
        g_inventoryFlags = saved;
    }
};

class InventoryFlagScope
{
  public:
    unsigned int saved;
    InventoryFlagScope(unsigned int bits)
    {
        saved = g_inventoryFlags;
        g_inventoryFlags = g_inventoryFlags | bits;
    }
    ~InventoryFlagScope()
    {
        g_inventoryFlags = saved;
    }
};

class CreaturePool;

static __forceinline int GetLocal(ScriptVariableTable *sb)
{
    ScriptVariableKey key;
    key.mode = 4;
    return sb->ForScript_GetLocalInt(&key);
}

namespace Audio
{
unsigned char __cdecl ShouldPlayMovementSound(CCCreature *creature); // 0x007C4A80 (no header yet)

}

namespace Lod
{
unsigned char __cdecl IsModelLevelAtMost2(void *object); // 0x007C4990 (no header yet)

}

// Visual effects release their optional tint when the placement request ends.

namespace
{
struct CreatureScopedVisualEffectParams
{
    VisualEffectParams value;
    __forceinline CreatureScopedVisualEffectParams()
    {
        value.tint = 0;
        value.scale = 1.0f;
    }
    __forceinline ~CreatureScopedVisualEffectParams()
    {
        value.ReleaseTint();
    }
};

} // namespace

static __forceinline float TiltAbs(float v)
{
    return fabsf(v);
}

template <> GraphicsStructures::Morph *Multithreading::SynchSafePointer<GraphicsStructures::Morph>::Get();

static __forceinline void *TemplateResourceAddress(const CResRef &resource)
{
    return const_cast<CResRef *>(&resource);
}

namespace GraphicsStructures
{
Multithreading::SynchSafePointer<Morph> CreateWithRenderDevice(ECBase::ECString *name);

}

template __declspec(noinline) void std::vector<ECBase::ECString>::resize(size_type count);

template __declspec(noinline) void std::vector<TintBlock>::push_back(const TintBlock &value);

Graphics::IRenderableNode *FindEquipmentPartNode(CAppearance *app, AnimBase *model, unsigned char part);

static __forceinline void SetNodeHidden(Graphics::IRenderableNode *node, bool hidden)
{
    unsigned int oldFlags = node->flags;
    if (hidden)
        node->flags |= 0x400;
    else
        node->flags &= ~0x400;
    if (node->flags != oldFlags)
        node->SyncUmbraProperties(oldFlags);
}

static __forceinline void SetMorphNamed(CAppearance *appearance, const ECBase::ECString &name)
{
    appearance->SetMorphName(&name);
}

typedef TwoDimArrayCache::Entry *EntryPtr;

typedef stdext::_Hash<stdext::_Hmap_traits<int, EntryPtr, ECBase::ECHashParams<int>,
                                           std::allocator<std::pair<const int, EntryPtr> >, false> >
    EntryHash;

namespace std
{
template __declspec(noinline) EntryPtr &list<EntryPtr>::front(); // 0x00697BF0

template __declspec(noinline) void list<EntryPtr>::push_back(const EntryPtr &value); // 0x00698C30

} // namespace std

extern "C" void _ReadWriteBarrier(void);

static __forceinline int ReadAppearanceInt(CResGFF *gff, unsigned int *handle, char *name, int *success,
                                           unsigned int value)
{
    return gff->ReadFieldINT(handle, name, success, value);
}

template <class T> static __forceinline T Snapshot(const T &field)
{
    T value = field;
    _ReadWriteBarrier();
    return value;
}

extern const unsigned int DAT_00AF0468;

template __declspec(noinline) CCCreature::SoundSetMap::iterator CCCreature::SoundSetMap::_Mybase::lower_bound(
    const ECBase::ECString &key);

extern Eclipse::IGraphicsInternal *g_graphics;

extern const unsigned char DAT_00B59407;

extern unsigned char g_objectGlowEnabled;

namespace
{
class ScopedVisualEffectParams : public VisualEffectParams
{
  public:
    ScopedVisualEffectParams()
    {
        f0 = 0;
        owner = -1;
        scale = 1.0f;
        tint = 0;
    }
    ~ScopedVisualEffectParams()
    {
        ReleaseTint();
    }
};

} // namespace

extern "C" void __cdecl _invalid_parameter_noinfo();

extern LodManager g_lodManager;

typedef ECBase::ECList<Command *>::Cursor CommandCursor;

namespace std
{
template __declspec(noinline) void list<unsigned int>::pop_front();

} // namespace std

bool IsLogSuppressed();

namespace std
{
template __declspec(noinline) void list<SubAction *>::push_front(SubAction *const &);

template __declspec(noinline) void list<SubAction *>::push_back(SubAction *const &);

} // namespace std

void *operator new(unsigned int size);

void operator delete(void *p);

extern CVirtualMachine *g_pVirtualMachine;

extern "C" __declspec(noalias) void __cdecl _invalid_parameter_noinfo();

template __declspec(noinline) __declspec(noalias) std::pair<std::list<Command *>::iterator, bool>::pair();

template <> __declspec(noalias) Command **ECBase::ECList<Command *>::GetFirst(Cursor *cursor);

template <> __declspec(noalias) Command **ECBase::ECList<Command *>::GetNext_0xC(Cursor *cursor);

static __forceinline Command *&ReadCurrentCommand(Core::ListQueue<Command *> &queue,
                                                  const ECBase::ECList<Command *>::Cursor *__restrict position)
{
    if (position->second)
    {
        return *position->first;
    }
    return queue.defaultValue;
}

template <class T> __forceinline void DeleteAndClear(T *&ptr)
{
    if (ptr)
    {
        delete ptr;
        ptr = 0;
    }
}

template <>
inline __declspec(noinline) std::vector<int>::iterator std::vector<int>::insert(std::vector<int>::iterator _Where,
                                                                                const int &_Val)
{
    size_type _Off = size() == 0 ? 0 : _Where - begin();
    const int saved = _Val;
    insert(_Where, (size_type)1, saved);
    return (begin() + _Off);
}

__forceinline int MaxInt(int a, int b)
{
    return a < b ? b : a;
}

namespace Items
{
ECBase::ECString __cdecl GetVariationModelName(int baseItem, int variation);
}

using ECBase::ECString;
using GraphicsStructures::Morph;

template __declspec(noinline) void std::vector<unsigned int>::push_back(const unsigned int &);

template <> __declspec(noalias) SmartData::Attribute<int>::Attribute(const int &) throw();

extern const unsigned char DAT_00B593FC; // 6: creature game object type ID

void __cdecl ApplyFacialHairColor(void *creature, void *model, void *name, void *block);
void __cdecl ApplyTattooTintParameters(AnimBase *model, const ECString *part, TintBlock *tintBlock);

namespace
{
__forceinline void RegisterMember(SmartData::IAttribute *attributes, const ECBase::ECString &name, void *member)
{
    const unsigned int key = Crc32Wide(name.c_str(), name.size());
    attributes->AddMember(key, member);
    attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}
} // namespace

template <class T, template <class> class L> static __forceinline void DeleteAttribute(SmartData::Attribute<T *, L> &a)
{
    if (a.Get())
    {
        delete a.Get();
        a.Set(0);
    }
}

static __forceinline void RemoveNamedMember(SmartData::IAttribute *self, const ECBase::ECString &name)
{
    self->RemoveMember(self->GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

static __forceinline Morph::NodeInfo &FindNode(Morph *morph, const ECString &name)
{
    Morph::NodeMap &nodes = morph->nodes;
    if (!nodes.map.empty())
    {
        Morph::NodeMap::Map::iterator it = nodes.map.find(name);
        if (it != nodes.map.end())
            return it->second;
    }
    return nodes.defaultValue;
}

static __forceinline void ApplyTint(AnimBase *model, ECString &part, TintBlock &tint)
{
    model->AddModelByName(&part, &tint);
}

static __forceinline CCPlayer *GetPlayer(CClientExoApp *app)
{
    return app->player;
}

static __forceinline float ReadPortraitFloat(Gff4::BlockRef &block, unsigned field)
{
    union {
        unsigned bits;
        float value;
    } fallback;
    fallback.bits = 0;
    return block.GetFloat(field, fallback.value);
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

static __forceinline unsigned int GetFieldOffset(const Gff4::Field *field)
{
    return field->offset;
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

static __forceinline void AddField(Gff4::Template *builder, unsigned int id, unsigned int value)
{
    builder->AddField(id, Gff4::FieldType(value));
}

// FUNCTION: 0x005066E0 CCCreature::SoundSetData::Contains
bool CCCreature::SoundSetData::Contains(const ECBase::ECString &key)
{
    return !map.empty() && map.find(key) != map.end();
}

extern Graphics::IRenderableNode *__cdecl FindEquipmentPartNode(CAppearance *, AnimBase *, unsigned char);

static __forceinline void DeliverNamedEvent(CCObject *owner, CScriptEvent *&event, const ECBase::ECString &name)
{
    owner->DeliverEventScript(event, const_cast<ECBase::ECString *>(&name));
}

extern int g_timeBeforeDecay;

bool __cdecl SetModelGoreThreshold(AnimBaseWield *model, float level);

void __cdecl ApplyGhostVfxToItem(void *item);

static __forceinline bool IteratorValid(const ItemIteratorHandle &it)
{
    return it.handle && static_cast<ItemIteratorImpl *>(it)->IsValidBool();
}

static __forceinline CCItem *IteratorCurrent(const ItemIteratorHandle &it)
{
    return it.handle ? static_cast<ItemIteratorImpl *>(it)->Current() : 0;
}

static __forceinline void IteratorNext(const ItemIteratorHandle &it)
{
    if (it.handle)
        static_cast<ItemIteratorImpl *>(it)->Next();
}

// Helper for 0x006957A0 AnimationStepLength
__forceinline void MeasureStep(CCCreature *creature, unsigned int animId, int &total)
{
    if (creature->IsAnimationLooping(animId))
    {
        total = creature->animBase->GetNodeLengthById(animId);
        return;
    }
    AnimBase::ClipEventsEntry *node = creature->animBase->FindNodeByAnimationId(animId);
    int stepKind = 0;
    if (node != 0)
    {
        if (node->GetEventTimeMs(0x1f) != -1)
            stepKind = 1;
        else if (node->GetEventTimeMs(0x20) != -1)
            stepKind = 2;
    }
    int id;
    CCCreature *self;
    if (stepKind == 0)
    {
        int counter = 0;
        do
        {
            total += creature->animBase->GetNodeLengthById(animId);
            animId = GdaTables::GetAnimTransitionTo(animId);
            ++counter;
            if (creature->IsAnimationLooping(animId))
                return;
        } while (counter < 5);
        return;
    }
    else if (stepKind == 1)
    {
        total = creature->animBase->GetNodeLengthById(animId);
        self = creature->GetCreature();
        if (self != 0)
        {
            id = self->GetDeathblowAttackAnimationId();
            total += creature->animBase->GetNodeLengthById(id);
        }
        return;
    }
    else
    {
        total = creature->animBase->GetNodeLengthById(animId);
        self = creature->GetCreature();
        if (self != 0)
        {
            id = self->GetKillerDeathAnimation();
            total += creature->animBase->GetNodeLengthById(id);
        }
    }
}

namespace Eclipse
{
class IGraphicsInternal;

}

namespace Physics
{
class RigidBodyPrototype;

RigidBodyPrototype *MakeCapsuleBody(float radius, float height, float *pos, const Math::VectorUA4f &orientation);

class PhysicsActor;

PhysicsActor *GetActorOwner(NxActor *actor);

int GetActorRoomId(NxActor *actor);

void SetActorObjectId(NxActor *actor, int objectId);

} // namespace Physics

bool __cdecl IsObjectNearCameraFocus(CCObject *obj);

namespace AI
{
int __cdecl AdjustAILevelForBand(void *creature, int baseLevel);

}

template <class T, template <class> class L, template <class> class S, class N>
__forceinline const T &AttrValueRef(SmartData::Attribute<T, L, S, N> &a)
{
    return *a.GetValueAddress();
}

int __fastcall ControlledCreatureId(CCParty *party);

static __forceinline CreatureProperty *&CreaturePropAt(CreatureProperties *props, unsigned int index)
{
    if (index < props->InlineSize())
        return props->CheckedAt(index);
    return ECBase::ECDynArray<CreatureProperty *>::s_default;
}

static __forceinline int &IntArrayAt(ECBase::ECDynArray<int> *arr, unsigned int index)
{
    if (index < arr->InlineSize())
        return arr->CheckedAt(index);
    return ECBase::ECDynArray<int>::s_default;
}

static __forceinline unsigned int &UIntArrayAt(ECBase::ECDynArray<unsigned int> *arr, unsigned int index)
{
    if (index < arr->InlineSize())
        return arr->CheckedAt(index);
    return ECBase::ECDynArray<unsigned int>::s_default;
}

static __forceinline EffectGUIInfo *&EffectGuiAt(ECBase::ECDynArray<EffectGUIInfo *> *arr, unsigned int index)
{
    if (index < arr->InlineSize())
        return arr->CheckedAt(index);
    return ECBase::ECDynArray<EffectGUIInfo *>::s_default;
}

static __forceinline Math::VectorUA4f *VectorUA4fAt(ECBase::ECDynArray<Math::VectorUA4f> *arr, unsigned int index)
{
    if (index < arr->InlineSize())
        return &arr->CheckedAt(index);
    return &ECBase::ECDynArray<Math::VectorUA4f>::s_default;
}

static __forceinline float CreatureProperties_GetFloat(CreatureProperties *props, unsigned int index)
{
    if (index < props->size() && CreaturePropAt(props, index) != 0)
        return (*props->GetProperty(index))->GetTotal();
    return 0.0f;
}

static __forceinline double ReadStatValue(SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> *attr,
                                          unsigned int idx)
{
    CCCreatureStats *st = attr->Get();
    CreatureProperties *props = &st->properties;
    if (idx < props->size() && CreaturePropAt(props, idx) != 0)
    {
        CreatureProperty *o = *props->GetProperty(idx);
        return o->GetTotal();
    }
    return 0.0f;
}

int __cdecl GetAbilityType(unsigned int ability, int hint);

bool EquipWeaponModel(unsigned int slot, CAppearance *app, AnimBaseWield *anim, unsigned int attr);

static __forceinline float CreatureProperties_GetCurrent(CreatureProperties *props, unsigned int id)
{
    static CreatureProperty *const empty = 0;
    CreatureProperty *const *p = id < props->size() ? &CreaturePropAt(props, id) : &empty;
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
    self->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}

static __forceinline unsigned int InventoryOwnerId(CCCreature *self)
{
    unsigned int result = self->CGameObject_data.Get();
    _ReadWriteBarrier();
    return result;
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
void SwitchWeaponSetMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&weaponSet);
}

Messages::ClassInfo SwitchWeaponSetMessage::s_classInfo = {-1, 0};
unsigned int SwitchWeaponSetMessage::GetType::s_guard;

// From src/Game/0x0069F930_CCCreature_StaticClassInfo.cpp

// FUNCTION: 0x0054B380 ECBase::ECDynArray<ECString>::FindOrAppend
// FUNCTION: 0x0062F590 SmartData::Attribute<CCCreature *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x0062F5C0 SmartData::Attribute<CCCreature *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::HasMember
// FUNCTION: 0x0062F5E0 SmartData::Attribute<CCCreature *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x0062F740 SmartData::Attribute<CCCreature *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::FindMember
// FUNCTION: 0x0062F760 SmartData::Attribute<CCCreature *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x0062F7C0 SmartData::Attribute<CCCreature *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::AddMember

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

// From src/Messaging/0x0069E320_AcquireItemMessage_GetType.cpp
// FUNCTION: 0x0069E320
void *AcquireItemMessage::GetType()
{
    if ((AcquireItemMessage::GetType::s_guard & 1) == 0)
    {
        AcquireItemMessage::GetType::s_guard = AcquireItemMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0069E360_DropItemMessage_GetType.cpp
// FUNCTION: 0x0069E360
void *DropItemMessage::GetType()
{
    if ((DropItemMessage::GetType::s_guard & 1) == 0)
    {
        DropItemMessage::GetType::s_guard = DropItemMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0069E3A0_UnequipItemMessage_GetType.cpp
// FUNCTION: 0x0069E3A0
void *UnequipItemMessage::GetType()
{
    if ((UnequipItemMessage::GetType::s_guard & 1) == 0)
    {
        UnequipItemMessage::GetType::s_guard = UnequipItemMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0069E3E0_SwitchWeaponSetMessage_GetType.cpp
// FUNCTION: 0x0069E3E0
void *SwitchWeaponSetMessage::GetType()
{
    if ((SwitchWeaponSetMessage::GetType::s_guard & 1) == 0)
    {
        SwitchWeaponSetMessage::GetType::s_guard = SwitchWeaponSetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0069E420_SwitchWeaponSetMessage_InitType.cpp
// FUNCTION: 0x0069E420
void SwitchWeaponSetMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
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

// From src/Game/0x0069E4C0_CCCreature_RemoveFloaty.cpp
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

// From src/Game/0x0069E520_CCCreature_DestroyStatsFloaty.cpp
// FUNCTION: 0x0069E520
void CCCreature::DestroyStatsFloaty()
{
    if (statsFloaty != 0)
    {
        FloatyLayer::Get()->RemoveFloaty(statsFloaty);
        statsFloaty = 0;
    }
}

// From src/Game/0x0069E550_CCCreature_SetLightSubsetIndex.cpp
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

// From src/Game/0x0069E590_CCCreature_StopAllSounds.cpp
// FUNCTION: 0x0069E590
void CCCreature::StopAllSounds()
{
    soundEmitter.StopAllInstances();
    soundEmitter2.StopAllInstances();
}

// From src/Game/0x0069E5B0_CCCreature_OnAttachPointEvent.cpp
// FUNCTION: 0x0069E5B0
bool CCCreature::OnAttachPointEvent(void *event)
{
    static int s_syncAlignAttachPointEnabled = 1;
    if (syncAlign.partnerId != -1 && s_syncAlignAttachPointEnabled != 0)
    {
        bool flag = static_cast<AnimEvent *>(event)->type == 0x25;
        const wchar_t *str = static_cast<AnimEvent *>(event)->value;
        ECBase::ECString s(str);
        float f = ((ECBase::ECString *)&s)->WideToFloat();
        float zero = 0.0f;
        if (f > zero)
        {
            syncAlign.AttachRecord(flag);
        }
        syncAlign.SetRate(f);
    }
    return true;
}

// From src/Game/0x0069E690_CCCreature_SwingIsMainHand.cpp
// FUNCTION: 0x0069E690
bool CCCreature::SwingIsMainHand(void *event)
{
    ECBase::ECString text(static_cast<AnimEvent *>(event)->value);
    int found = ((ECBase::ECString *)&text)->Find(L"|Left", 0);
    return found == -1;
}

// FUNCTION: 0x0069E720
bool CCCreature::EventStringHasPlayHit(void *event)
{
    ECBase::ECString text(static_cast<AnimEvent *>(event)->value);
    return text.Find(L"|PlayHit", 0) >= 0;
}

// From src/Game/0x0069E7B0_CCCreature_GetHandWeaponSoundMaterial.cpp
// FUNCTION: 0x0069E7B0
unsigned int CCCreature::GetHandWeaponSoundMaterial(void *event, unsigned char *hand)
{
    unsigned char isMain;
    if (hand != 0)
    {
        isMain = *hand;
    }
    else
    {
        isMain = SwingIsMainHand(event);
    }
    if (isMain != 0)
    {
        return mainHandSoundMaterial;
    }
    return offHandSoundMaterial;
}

// FUNCTION: 0x0069E7F0
bool CCCreature::BuildMovementSoundKey(void *event, void *key)
{
    if (Audio::ShouldPlayMovementSound(this))
    {
        const wchar_t *name = static_cast<AnimEvent *>(event)->value;
        unsigned int crc = ECBase::ECString(name).Trim(L" \t").ToLowerAscii().Crc32();
        ((int *)key)[0] = 2;
        ((int *)key)[2] = bodySoundMaterial;
        ((int *)key)[1] = crc;
        return true;
    }
    return false;
}

// From src/Game/0x0069E8E0_CCCreature_BuildProjectileLoadSoundKey.cpp
// FUNCTION: 0x0069E8E0
bool CCCreature::BuildProjectileLoadSoundKey(void *event, void *key)
{
    unsigned int *k = (unsigned int *)key;
    k[0] = 3;
    k[1] = 0x5ff7e447;
    k[2] = GetHandWeaponSoundMaterial(event, 0);
    return true;
}

// From src/Game/0x0069E910_CCCreature_BuildProjectileFireSoundKey.cpp
// FUNCTION: 0x0069E910
bool CCCreature::BuildProjectileFireSoundKey(void *event, void *key)
{
    unsigned int *k = (unsigned int *)key;
    k[0] = 3;
    k[1] = 0x85e1df32;
    k[2] = GetHandWeaponSoundMaterial(event, 0);
    return true;
}

// From src/Game/0x0069E940_CCCreature_BuildSwishSoundKey.cpp
// FUNCTION: 0x0069E940
bool CCCreature::BuildSwishSoundKey(void *event, unsigned int *key)
{
    key[0] = 3;
    key[1] = 0xa3347e2b;
    key[2] = GetHandWeaponSoundMaterial(event, (unsigned char *)0);
    return true;
}

// From src/Game/0x0069E970_CCCreature_BuildEquipSoundKey.cpp
// FUNCTION: 0x0069E970
bool CCCreature::BuildEquipSoundKey(void *event, void *key, int right)
{
    unsigned int *k = (unsigned int *)key;
    k[0] = 3;
    k[1] = 0xf8eb75ab;
    unsigned int m = GetHandWeaponSoundMaterial(event, (unsigned char *)&right);
    k[2] = m;
    return true;
}

// From src/Game/0x0069E9A0_CCCreature_BuildUnequipSoundKey.cpp
// FUNCTION: 0x0069E9A0
bool CCCreature::BuildUnequipSoundKey(void *event, void *key, int right)
{
    unsigned int *k = (unsigned int *)key;
    k[0] = 3;
    k[1] = 0x8dfc4c37;
    k[2] = GetHandWeaponSoundMaterial(event, (unsigned char *)&right);
    return true;
}

// From src/Game/0x0069E9D0_CCCreature_GetLookAt.cpp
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
                LookAt *l = (LookAt *)GetLookAt();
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

// From src/Game/0x0069EB30_CCCreature_MarkEffectsDirty.cpp
// FUNCTION: 0x0069EB30
void CCCreature::MarkEffectsDirty()
{
    effectsDirty = true;
}

// From src/Game/0x0069EB40_CCCreature_SEffectsHolder_SetAbilityUpkeepCost.cpp
// FUNCTION: 0x0069EB40
void CCCreature::SEffectsHolder_SetAbilityUpkeepCost(float value)
{
    abilityUpkeepCost.Set(value);
}

// From src/Game/0x0069EB60_CCCreature_ApplyControllerInteraction.cpp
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

// From src/Game/0x0069EBB0_CCCreature_SetControllerInteractionCount.cpp
// FUNCTION: 0x0069EBB0
void CCCreature::SetControllerInteractionCount(unsigned char count)
{
    controllerInteractionCount = count;
    ApplyControllerInteraction(count);
}

// From src/Game/0x0069EBD0_CCCreature_RefreshControllerInteraction.cpp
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
void CCItem::RemoveAllEffectsCallback(void *item)
{
    static_cast<CCItem *>(item)->RemoveAllEffects();
}

// FUNCTION: 0x0069EC50
void CCItem::ApplyAllEffectsCallback(void *item)
{
    static_cast<CCItem *>(item)->ApplyAllEffects(0);
}

// 0x007572D0 CCItem::ReadFields left standalone: address library misnames
// 0x00756510 as std::vector::ReserveIfLarger.

// 0x00758340 CCItem::LoadFromStruct left standalone: address library misnames
// 0x00756510 as std::vector::ReserveIfLarger.

// FUNCTION: 0x0069EC70
TintBlock::TintBlock(const TintBlock &src) : name(src.name)
{
    ((Math::VectorUA4f *)colourStorage)[0].Math::VectorUA4f::VectorUA4f(
        ((const Math::VectorUA4f *)src.colourStorage)[0]);
    ((Math::VectorUA4f *)colourStorage)[1].Math::VectorUA4f::VectorUA4f(
        ((const Math::VectorUA4f *)src.colourStorage)[1]);
    ((Math::VectorUA4f *)colourStorage)[2].Math::VectorUA4f::VectorUA4f(
        ((const Math::VectorUA4f *)src.colourStorage)[2]);
    ((Math::VectorUA4f *)colourStorage)[3].Math::VectorUA4f::VectorUA4f(
        ((const Math::VectorUA4f *)src.colourStorage)[3]);
    ((Math::VectorUA4f *)colourStorage)[4].Math::VectorUA4f::VectorUA4f(
        ((const Math::VectorUA4f *)src.colourStorage)[4]);
    ((Math::VectorUA4f *)colourStorage)[5].Math::VectorUA4f::VectorUA4f(
        ((const Math::VectorUA4f *)src.colourStorage)[5]);
    ((Math::VectorUA4f *)colourStorage)[6].Math::VectorUA4f::VectorUA4f(
        ((const Math::VectorUA4f *)src.colourStorage)[6]);
    ((Math::VectorUA4f *)colourStorage)[7].Math::VectorUA4f::VectorUA4f(
        ((const Math::VectorUA4f *)src.colourStorage)[7]);
    ((Math::VectorUA4f *)colourStorage)[8].Math::VectorUA4f::VectorUA4f(
        ((const Math::VectorUA4f *)src.colourStorage)[8]);
    ((Math::VectorUA4f *)colourStorage)[9].Math::VectorUA4f::VectorUA4f(
        ((const Math::VectorUA4f *)src.colourStorage)[9]);
}

// From src/Game/0x0069ED50_CCCreature_RenderPortrait.cpp
// FUNCTION: 0x0069ED50
unsigned char CCCreature::RenderPortrait()
{
    unsigned char result = 1;
    if (portraitRenderer != 0)
        result = portraitRenderer->Render(0, 1, 1);
    return result;
}

// From src/Messaging/0x0069ED70_HideAbilityHeaderMessage_GetType.cpp
// FUNCTION: 0x0069ED70
void *HideAbilityHeaderMessage::GetType()
{
    if ((HideAbilityHeaderMessage::GetType::s_guard & 1) == 0)
    {
        HideAbilityHeaderMessage::GetType::s_guard = HideAbilityHeaderMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// Compiler-emitted COMDAT destructor instantiated by CreatePhysicsController.
// FUNCTION: 0x0069EDB0 Physics::SCtrlDesc::~SCtrlDesc

// From src/Game/0x0069EDC0_CCCreature_DestroyPhysicsController.cpp
// FUNCTION: 0x0069EDC0
void CCCreature::DestroyPhysicsController()
{
    if (physicsController != 0)
    {
        Graphics::IMemoryFootprint *obj = static_cast<Graphics::IMemoryFootprint *>(physicsController->GetUserObject());
        if (obj != 0)
        {
            physicsController->SetUserObject(0);
            delete obj;
        }
        physicsController->QueueRelease();
        physicsController = 0;
    }
}

// From src/Game/0x0069EE10_CCCreature_GetControllerHeight.cpp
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

// From src/Game/0x0069EE60_CCCreature_MarkPlacementDirty.cpp
// FUNCTION: 0x0069EE60
void CCCreature::MarkPlacementDirty(bool applyAtOnce)
{
    placementDirty = 1;
    this->applyAtOnce = applyAtOnce;
}

// From src/Game/0x0069EE80_CCCreature_QueueStartConversation.cpp
// FUNCTION: 0x0069EE80
int CCCreature::QueueStartConversation(int targetId, void *name, int a, ECBase::ECString *b)
{
    CDataArrays *arr = new CDataArrays();
    arr->SetObject(0, targetId);
    arr->SetString(0, b);
    QueueNewCommand(ScriptConst::COMMAND_TYPE_START_CONVERSATION, (int)arr, (int)name, a, 0, -1, 1);
    return 1;
}

// From src/Game/0x0069EF30_CCCreature_QueueMoveToLocation.cpp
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
    QueueNewCommand(ScriptConst::COMMAND_TYPE_MOVE_TO_LOCATION, (int)arr, c, d, e, g, 1);
    return 1;
}

// From src/Game/0x0069F030_CAppearance_IsCombatHumanoid.cpp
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

// From src/Game/0x0069F110_CCCreature_HasEquippableSlotMatch.cpp
// FUNCTION: 0x0069F110
bool CCCreature::HasEquippableSlotMatch(void *item)
{
    return (((CItem *)((char *)item + 0x440))->GetEquippableSlots() & equippableSlotMask) != 0;
}

// From src/Game/0x0069F140_CCCreature_InPartyByte.cpp
// FUNCTION: 0x0069F140
bool CCCreature::InPartyByte()
{
    return inPartyByte;
}

// From src/Game/0x0069F150_CCCreature_UpdateApproachTimeout.cpp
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

// From src/Game/0x0069F180_CCCreature_SetModelLodLevel.cpp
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
    if (isPlotDestination != value)
    {
        isPlotDestination = value;
        UpdatePlotMarker();
    }
}

// From src/Game/0x0069F200_CCCreature_RefreshInputEffectGroups.cpp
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

// From src/Game/0x0069F330_ClampReach60.cpp
extern const float DAT_00ADEF18; // 60.0f: ranged attack reach cap

// Caps a ranged attack's reach at 60.0f. Defined as a __thiscall member even
// though it never reads `this`, matching the exe callers that load ecx.
// FUNCTION: 0x0069F330
float CCCreature::ClampReach60(float value)
{
    double d;
    if (!(value < 60.0))
        d = DAT_00ADEF18; // 60.0f
    else
        d = value;
    return (float)d;
}

// From src/Game/0x0069F360_CCCreature_SetDecayDelay.cpp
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

// From src/Game/0x0069F3A0_CCCreature_SnapshotAppearance.cpp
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

// From src/Game/0x0069F460_CCCreature_ForScript_EndHeartbeat.cpp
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

// From src/Game/0x0069F4A0_CCCreature_SetIsStatue.cpp
// FUNCTION: 0x0069F4A0
void CCCreature::SetIsStatue(bool on)
{
    isStatue = on;
    if (on)
    {
        ForScript_ClearAllCommands(1, 1);
        static_cast<SEffectsHolder *>(this)->SetAnimationPaused(true);
        Play(GetNextAnimation(), 1.0f, -2.0f, 1);
        static_cast<SEffectsHolder *>(this)->SetMovementSpeedMultiplier(0.0f);
        return;
    }
    static_cast<SEffectsHolder *>(this)->SetAnimationPaused(false);
    static_cast<SEffectsHolder *>(this)->SetMovementSpeedMultiplier(1.0f);
}

// From src/Game/0x0069F530_Combat_MergeAttackResults.cpp
// FUNCTION: 0x0069F530
int Combat::MergeAttackResults(int a, int b)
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

// From src/Game/0x0069F590_CCCreature_SetAnimationPaused.cpp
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
    if (Vector3::NotEquals(reinterpret_cast<const Vector3 *>(&position), reinterpret_cast<const Vector3 *>(pos)))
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
    TintBlock *s = const_cast<TintBlock *>(&source);
    this->name = s->name;
    Colour(0).Math::VectorUA4f::VectorUA4f(s->Colour(0));
    Colour(1).Math::VectorUA4f::VectorUA4f(s->Colour(1));
    Colour(2).Math::VectorUA4f::VectorUA4f(s->Colour(2));
    Colour(3).Math::VectorUA4f::VectorUA4f(s->Colour(3));
    Colour(4).Math::VectorUA4f::VectorUA4f(s->Colour(4));
    Colour(5).Math::VectorUA4f::VectorUA4f(s->Colour(5));
    Colour(6).Math::VectorUA4f::VectorUA4f(s->Colour(6));
    Colour(7).Math::VectorUA4f::VectorUA4f(s->Colour(7));
    Colour(8).Math::VectorUA4f::VectorUA4f(s->Colour(8));
    Colour(9).Math::VectorUA4f::VectorUA4f(s->Colour(9));
    return *this;
}

// Compiler-emitted COMDAT: the base destructor of CWalkHitInfo (its constructor 0x006A43F0 emits the vftable).
// FUNCTION: 0x0069F740 Math::CollisionOutputParameter::~CollisionOutputParameter

// From src/Game/0x0069F750_MoveUpdateFrame_MoveUpdateFrame.cpp
// FUNCTION: 0x0069F750
MoveUpdateFrame::MoveUpdateFrame()
    : position(0.0f, 0.0f, 0.0f), facing(0.0f, 0.0f, 0.0f), groundNormal(0.0f, 0.0f, 0.0f)
{
    area = 0;
    targetObject = 0;
}

// FUNCTION: 0x0069F780
StringHandlePair::~StringHandlePair()
{
    res.Release();
}

// FUNCTION: 0x0069F7E0
StringPairEntry &StringPairEntry::operator=(const StringPairEntry &source)
{
    this->kind = source.kind;
    this->first = source.first;
    this->second = source.second;
    return *this;
}

// FUNCTION: 0x0069F810
bool SyncAlign::IsRatePositive()
{
    if (record != 0)
    {
        return record->rate > 9.999999974752427e-07f ? 1 : 0;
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
void ClampedUnitFloat::SetValue(float value)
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

// FUNCTION: 0x0069F990
StringHandlePair::StringHandlePair(const ECBase::ECString &name, const void *handle)
    : text(name), res(*(const Resources *)handle)
{
}

// FUNCTION: 0x0069F9F0
void Gff4::BlockRef::SetReferenceNull()
{
    block->RemoveChild(blockOffset);
}

// FUNCTION: 0x0069FA00
int ItemRepository::CountItemsIf(unsigned char (*predicate)(CCItem *))
{
    int count = 0;
    ItemIteratorHandle handle(this);

    while (handle.handle ? static_cast<ItemIteratorImpl *>(handle.handle)->IsValidBool() : false)
    {
        if (!handle.handle)
            break;
        CCItem *item = static_cast<CCItem *>(static_cast<ItemIteratorImpl *>(handle.handle)->Current());
        if (item && predicate(item))
            ++count;
        if (!handle.handle)
            break;
        static_cast<ItemIteratorImpl *>(handle.handle)->Next();
    }
    return count;
}

// FUNCTION: 0x0069FAB0
StringHandlePair::StringHandlePair(const StringHandlePair &source) : text(source.text), res(source.res)
{
}

// Compiler-emitted COMDAT: the copy GOG keeps is this object's (its EH unwind code calls it).
// FUNCTION: 0x0069FB10 std::vector<TintBlock,std::allocator<TintBlock> >::size

// FUNCTION: 0x0069FB40 SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

#pragma inline_depth(0)
// FUNCTION: 0x0069FC20
template <>
bool SmartData::operator==
    <short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>(
        const SmartData::Attribute<short, SmartData::NoMemberLookup> &a,
        const SmartData::Attribute<short, SmartData::NoMemberLookup> &b)
{
    return a.Get() == b.Get();
}
#pragma inline_depth()

namespace SmartData
{
bool operator==(const Attribute<short, NoMemberLookup> &a, const Attribute<short, NoMemberLookup> &b)
{
    return a.value == b.value;
}
} // namespace SmartData

// FUNCTION: 0x0069FC90 PartLookAtController::~PartLookAtController

// FUNCTION: 0x0069FCC0
void CreaturePoolRef::Ensure(const ECBase::ECString &name)
{
    if (ptr == 0)
    {
        ptr = new CreaturePool(name);
    }
}

// From src/Messaging/0x0069FD40_SwitchWeaponSetMessage_Clone.cpp
// FUNCTION: 0x0069FD40
void *SwitchWeaponSetMessage::Clone()
{
    return new SwitchWeaponSetMessage(*this);
}

// From src/Messaging/0x0069FDB0_SwitchWeaponSetMessage_GetName.cpp
// FUNCTION: 0x0069FDB0
void *SwitchWeaponSetMessage::GetName()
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

// From src/Game/0x0069FE50_CCCreature_PlaySoundSetVoice.cpp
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
            EclipseGame *game = EclipseGame::Get();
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

// From src/Game/0x0069FFF0_CCCreature_SetMouseOver.cpp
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

// From src/Game/0x006A0040_CCCreature_ResumeLookAt.cpp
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

// From src/Game/0x006A00B0_CCCreature_OnCommandStarted.cpp
// FUNCTION: 0x006A00B0
void CCCreature::OnCommandStarted(int commandType)
{
    if (commandType != 0x20)
    {
        syncAlign.SetRate(0.0f);
    }
}

// From src/Game/0x006A00D0_CCCreature_SetEquippedItemsEffectsActive.cpp
// FUNCTION: 0x006A00D0
void CCCreature::SetEquippedItemsEffectsActive(bool active)
{
    unsigned int count = equipment.Get()->ItemLocation::GetItemCount();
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
                    static_cast<SEffectsHolder *>(item)->ApplyAllEffects(0);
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
                static_cast<SEffectsHolder *>(item)->RemoveAllEffects();
            }
            i = i + 1;
        } while (i < count);
    }
}

// From src/Game/0x006A0160_CCCreature_GetMainHandAttackRecord.cpp
// FUNCTION: 0x006A0160
void *CCCreature::GetMainHandAttackRecord()
{
    return attackRecords.Get(0);
}

// From src/Game/0x006A0170_CCCreature_GetOffHandAttackRecord.cpp
// FUNCTION: 0x006A0170
void *CCCreature::GetOffHandAttackRecord()
{
    return attackRecords.Get(1);
}

// From src/Game/0x006A0180_CCCreature_GetCastRecord.cpp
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

// From src/Game/0x006A01B0_CCCreature_ForScript_EnableWeaponTrail.cpp
// FUNCTION: 0x006A01B0
void CCCreature::ForScript_EnableWeaponTrail(bool enable)
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        unkB6D = (unsigned char)enable;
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

// From src/Game/0x006A0220_CCCreature_PlayImpactSound.cpp
// FUNCTION: 0x006A0220
void CCCreature::PlayImpactSound(int weaponMaterial, int eventId)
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
            ((SoundManager *)SoundManager::Get())->PlayOneShot(&result, (void *)eventId, false, 0);
        }
    }
}

// From src/Game/0x006A0480_AttackRecord_GetTarget.cpp
// FUNCTION: 0x006A0480
CCObject *AttackRecord::GetTarget(void *record)
{
    if (record == 0)
        return 0;
    unsigned int id = ((AttackRecord *)record)->targetId;
    record = (void *)id;
    return g_clientExoApp->GetObjectById((unsigned int)record);
}

// From src/Game/0x006A04A0_CCCreature_BuildAttackImpactSoundKey.cpp
// FUNCTION: 0x006A04A0
bool CCCreature::BuildAttackImpactSoundKey(void *event, void *key)
{
    unsigned int uVar5 = 0;
    unsigned int uVar4 = 0;
    unsigned int local = 0;
    void *record;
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
        int type = *(int *)record;
        if (type == 0 || type == 3 || type == 8)
        {
            return true;
        }
        CCObject *target = reinterpret_cast<AttackRecord *>(this)->GetTarget(record);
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
    unsigned int *k = (unsigned int *)key;
    k[0] = 4;
    k[1] = uVar5;
    k[2] = uVar4;
    k[3] = local;
    return true;
}

// From
// src/Game/0x006A05B0_CCCreature_ForwardAnimationEventToMovementController.cpp
// From src/Game/0x006A0590_CCCreature_GetSurfaceSoundRow.cpp
// FUNCTION: 0x006A0590
unsigned int CCCreature::GetSurfaceSoundRow()
{
    return surfaceSoundRow & 0xf;
}

// From src/Game/0x006A05A0_CCCreature_GetVegetationSoundRow.cpp
// FUNCTION: 0x006A05A0
unsigned int CCCreature::GetVegetationSoundRow()
{
    return surfaceSoundRow >> 4;
}

// FUNCTION: 0x006A05B0
void CCCreature::ForwardAnimationEventToMovementController(void *event)
{
    movementController.OnAnimEvent((AnimEvent *)event);
}

// From src/Game/0x006A05C0_CCCreature_OnHideShowNodeEvent.cpp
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
                unsigned int oldFlags = node->flags;
                unsigned int newFlags = oldFlags | 0x400;
                node->flags = newFlags;
                if (newFlags != oldFlags)
                {
                    node->SyncUmbraProperties(oldFlags);
                }
            }
            else if (isShow)
            {
                unsigned int oldFlags = node->flags;
                unsigned int newFlags = oldFlags & ~0x400;
                node->flags = newFlags;
                if (newFlags != oldFlags)
                {
                    node->SyncUmbraProperties(oldFlags);
                }
            }
        }
    }
    return true;
}

// From src/Game/0x006A06B0_CCCreature_ReleaseAnimationState.cpp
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

// From src/Game/0x006A0710_CCCreature_ReloadHeldItemModels.cpp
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

// From src/Game/0x006A0730_CCCreature_ReloadHeldItemModel.cpp
// FUNCTION: 0x006A0730
void CCCreature::ReloadHeldItemModel(unsigned char slot)
{
    AnimBaseWield *anim = static_cast<AnimBaseWield *>(GetAnimation());
    if (anim != 0 && (anim->flags & 2) != 0)
    {
        anim->ResetWeaponLods((unsigned char)slot);
    }
}

// From src/Game/0x006A0750_CCCreature_MakeAmmunition.cpp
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
            item->LoadTemplate((void *)&static_cast<const CResRef &>(str), false, 0);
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

// From src/Game/0x006A0910_CCCreature_SetSoundMaterials.cpp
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
        unsigned int row2 = (unsigned short)base4;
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

// From src/Game/0x006A0CE0_CCCreature_ReserveAreaSlot.cpp
// FUNCTION: 0x006A0CE0
void CCCreature::ReserveAreaSlot(Math::Vector4f *a, const Vector3 &b)
{
    if (GetArea() != 0)
    {
        // CGameObject slot 2: the object as an area (CCArea's 0x0079AF30 returns
        // this)
        CCArea *area = (CCArea *)static_cast<CGameObject *>(GetArea())->AsArea();
        if (area != 0)
        {
            unsigned int v = area->PlacePooledVfx(CGameObject_data.Get(), (void *)a, (void *)&b);
            pooledVfxHandle = v;
        }
    }
}

// From src/Game/0x006A0D40_CCCreature_ReleaseAreaSlot.cpp
// FUNCTION: 0x006A0D40
void CCCreature::ReleaseAreaSlot()
{
    if (pooledVfxHandle != -1)
    {
        if (GetArea() != 0)
        {
            // CGameObject slot 2: the object as an area (CCArea's 0x0079AF30 returns
            // this)
            CCArea *area = (CCArea *)static_cast<CGameObject *>(GetArea())->AsArea();
            if (area != 0)
            {
                int key = CGameObject_data.Get();
                area->StopVfxByKey(key);
            }
        }
        pooledVfxHandle = -1;
    }
}

// From src/Game/0x006A0DA0_Abilities_SetItemObjectForAbility.cpp
// FUNCTION: 0x006A0DA0
bool Abilities::SetItemObjectForAbility(void *data, int ability, int objectId, int index)
{
    if (GetAbilityType(ability, 0) == 4)
    {
        ((CDataArrays *)data)->SetObject(index, objectId);
        return true;
    }
    ((CDataArrays *)data)->SetObject(index, -1);
    return false;
}

// From src/Game/0x006A0DF0_CCCreature_DisableControllerCollision.cpp
// FUNCTION: 0x006A0DF0
void CCCreature::DisableControllerCollision()
{
    animBase->rootMotion.runWithoutClip = 1;
    SetControllerInteractionCount(0);
    manualPlacement = 1;
}

// From src/Game/0x006A0E10_CCCreature_EnableControllerCollision.cpp
// FUNCTION: 0x006A0E10
void CCCreature::EnableControllerCollision()
{
    SetControllerInteractionCount(1);
    EndManualPlacement();
}

// From src/Game/0x006A0E30_CCCreature_AdjustControllerInteractionCount.cpp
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

// From src/Game/0x006A0E70_CCCreature_GetShownInRoom.cpp
// FUNCTION: 0x006A0E70
bool CCCreature::GetShownInRoom()
{
    return CCObject::GetShownInRoom() && (isInParty.Get() || stealthMode == 0);
}

// From src/Game/0x006A0EA0_CCCreature_SetShownInRoom.cpp
// FUNCTION: 0x006A0EA0
void CCCreature::SetShownInRoom(unsigned char on)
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

// From src/Game/0x006A0ED0_CCCreature_ForEachHandSlotItem.cpp
// FUNCTION: 0x006A0ED0
void CCCreature::ForEachHandSlotItem(void(__cdecl *callback)(void *))
{
    static const unsigned int s_handSlots[3] = {0, 1, 2};
    for (unsigned int i = 0; i < 3; ++i)
    {
        unsigned int slot = s_handSlots[i];
        Equipment *eq = equipment.Get();
        void *item = eq->slots.ItemIn(slot);
        if (item != 0)
        {
            callback(item);
        }
    }
}

// From src/Game/0x006A0F10_CCCreature_SetEffectsActive.cpp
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
void __cdecl ApplyFacialHairColor(void *creature, void *model, void *name, void *block)
{
    static ECBase::ECString s_facialHairColourParamName(L"g_vFacialHairColour");
    Graphics::IRenderableNode *node = static_cast<AnimBase *>(model)->modelLods->currentModel->FindRenderableNodeByName(
        static_cast<const ECBase::ECString *>(name));
    if (node != 0)
    {
        void *v = static_cast<Graphics::MaterialObjectInstance *>(node->GetMaterialInstance())
                      ->GetVector4Parameter((void *)&s_facialHairColourParamName);
        if (v != 0)
        {
            ((Math::VectorUA4f *)v)->Math::VectorUA4f::VectorUA4f(&static_cast<TintBlock *>(block)->Colour(3));
            return;
        }
        static_cast<Graphics::MaterialObjectInstance *>(node->GetMaterialInstance())
            ->SetParameter(s_facialHairColourParamName, static_cast<TintBlock *>(block)->Colour(3), false);
    }
}

// From src/Game/0x006A1090_FindEquipmentPartNode.cpp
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
            if (((ECBase::ECString *)&name)->operator==(L"<chest>"))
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

// From src/Animation/0x006A1180_AnimBase_LoadAppearanceModels.cpp
// FUNCTION: 0x006A1180
bool AnimBase::LoadAppearanceModels(void *animBase, void *nameList, int mask, int unused, void *appearance)
{
    AnimBase *self = (AnimBase *)animBase;
    void *g = 0;
    Math::Vector4f position;
    Math::Vector4f rotation;
    volatile bool result;
    unsigned int key;

    key = 0xffffffff;
    if (appearance != 0)
    {
        CAppearance *ap = static_cast<CAppearance *>(appearance);
        if (ap->originalAppearanceType == ap->appearanceType)
        {
            g = KeyedEntryList::TakeByKey(mask, &key);
        }
        else
        {
            KeyedEntryList::Replace(mask, self->modelLods->currentModel, self->ownerLodLevel);
        }
    }
    rotation.x = 0.0f;
    rotation.y = 0.0f;
    rotation.z = 0.0f;
    rotation.w = 1.0f;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    bool success = self->LoadModels(nameList, mask, mask, 2, &position.x, &rotation.x, unused, g);
    result = success;
    if (g != 0 && key != 0xffffffff)
    {
        self->SetOwnerLodLevel(key);
        return result;
    }
    return success;
}

// From src/Game/0x006A1240_LoadWeaponAndApplyTint.cpp
// FUNCTION: 0x006A1240
bool __cdecl LoadWeaponAndApplyTint(void *animBase, void *a2, void *tint, int slot, void *a5, void *a6)
{
    bool r = false;
    if (animBase != 0 && (((AnimBaseWield *)animBase)->flags & 2) != 0)
    {
        r = ((AnimBaseWield *)animBase)->LoadWeapon(a2, slot, a5, a5, a6);
        if (r == true)
        {
            ((AnimBaseWield *)animBase)->ApplyWeaponTint(tint, slot);
        }
    }
    return r;
}

// FUNCTION: 0x006A1290
bool AnimBaseWield::ApplyHeraldry(AnimBaseWield *wield, int slot, unsigned char heraldryId)
{
    bool result = false;
    if (wield != 0 && (wield->flags & 2) != 0)
    {
        ECBase::ECString text;
        C2DASource *table = g_rules->gdaStore->FindTable(99);
        table->GetStringByRowId(heraldryId, 0x34312823, &text);
        result = wield->SetWeaponHeraldryMap((unsigned char)slot, text);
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

// From src/Game/0x006A13C0_CAppearance_ApplyModelScale.cpp
// Sets the animation translation scale via AnimBase slot 0x7C -> animatable slot 0x30
// (applied to translation keys of clips without AnimationIgnoreScale); does not scale model geometry.
// FUNCTION: 0x006A13C0
bool __cdecl CAppearance::ApplyModelScale(const CAppearance *appearance, AnimBase *model)
{
    __declspec(align(16)) Vector3 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;

    if (g_rules->GetFloat(2, appearance->GetAppearanceType(), 0xa3977767, &v.x))
    {
        if (g_rules->GetFloat(2, appearance->GetAppearanceType(), 0xba8c4626, &v.y))
        {
            if (g_rules->GetFloat(2, appearance->GetAppearanceType(), 0x91a115e5, &v.z))
            {
                model->ForwardAnimatable30(reinterpret_cast<int>(&v));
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

// From src/Game/0x006A1730_CCCreature_CreateCoarseSelectionActor.cpp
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
                            Physics::RigidBodyPrototype *rb = Physics::MakeCapsuleBody(
                                radius, GetHeight(false), const_cast<float *>(&Vector3f::Zero().x),
                                Math::VectorUA4f(true));
                            float h2 = GetHeight(false);
                            __declspec(align(16)) Math::Vector4f offset(0.0f, 0.0f, h2);
                            _mm_store_ps(&rb->position.x, _mm_add_ps(position.v, *(__m128 *)&offset));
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
                                    Physics::PhysicsActor *owner = Physics::GetActorOwner(actor->GetNxActor(0));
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

// From src/Game/0x006A19E0_CCCreature_FindCoarseSelectionActor.cpp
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
                        return static_cast<Physics::PhysicsActor *>(
                            physicsObject->FindActorByName(s_coarseSelectionActorName));
                    }
                }
            }
        }
    }
    return 0;
}

// From src/Game/0x006A1A30_CCCreature_GetHeight.cpp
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

// Not in CCCreature.cpp: SetGlow calls the out-of-line Vector3::Zero copy
// 0x004D4F10, CreateCoarseSelectionActor there the copy 0x00465770: the two
// came from different object files, and one unit emits only one copy.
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

// From src/Game/0x006A1BF0_CCCreature_EyesLocal.cpp
// FUNCTION: 0x006A1BF0
Vector3 *CCCreature::EyesLocal(Vector3 *out)
{
    __declspec(align(16)) float m[16];
    __declspec(align(16)) float e[16];
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        Graphics::IBaseObject *model = anim->modelLods->currentModel;
        if (model != 0 && model->AsAnimatable() != 0)
        {
            GraphicsStructures::ObjectNode *left;
            GraphicsStructures::ObjectNode *right;
            left = FindBoneNamed(model->AsAnimatable(), L"eye_Left");
            right = FindBoneNamed(model->AsAnimatable(), L"eye_Right");
            if (left == 0 || right == 0)
            {
                left = FindBoneNamed(model->AsAnimatable(), L"LeftEye");
                right = FindBoneNamed(model->AsAnimatable(), L"RightEye");
            }
            if (left != 0 && right != 0)
            {
                __declspec(align(16)) float v1[4];
                __declspec(align(16)) float v2[4];
                left->GetBindMatrices(m, e);
                Math::Matrix4x4f::MultiplyVector4(v1, m, (float *)Math::Vector4f::UnitW());
                right->GetBindMatrices(m, e);
                Math::Matrix4x4f::MultiplyVector4(v2, m, (float *)Math::Vector4f::UnitW());
                out->x = (v1[0] + v2[0]) * 0.5f;
                out->y = (v1[1] + v2[1]) * 0.5f;
                out->z = (v1[2] + v2[2]) * 0.5f;
                return out;
            }
            GraphicsStructures::ObjectNode *head;
            head = FindBoneNamed(model->AsAnimatable(), L"Head");
            if (head != 0)
            {
                __declspec(align(16)) float v[4];
                head->GetBindMatrices(m, e);
                Math::Matrix4x4f::MultiplyVector4(v, m, (float *)Math::Vector4f::UnitW());
                out->x = v[0];
                out->y = v[1];
                out->z = v[2];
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

// From src/Game/0x006A1FD0_CCCreature_HandleMessage_AcquireAllItemsMessage.cpp
// FUNCTION: 0x006A1FD0
unsigned char CCCreature::HandleMessage_AcquireAllItemsMessage(AcquireAllItemsMessage *msg)
{
    InventoryFlagsGuard guard;
    ItemMove move = MoveAllItemsIn(msg->sourceId);
    if (!move.success)
    {
        Messages::Send(
            &GUI::InvokeCallbackMessage(L"inventory", L"Inventory.FlashFullOverlay", *move.message.GetText()),
            g_clientExoApp->guiSystem);
    }
    return move.success;
}

// From src/Game/0x006A2150_CCCreature_ResetRootMotion.cpp
// FUNCTION: 0x006A2150
void CCCreature::ResetRootMotion()
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        anim->rootMotion.Reset();
    }
}

// From src/Game/0x006A2170_CCCreature_SetTag.cpp
// FUNCTION: 0x006A2170
void CCCreature::SetTag(void *tagValue)
{
    CCObject::SetTag(tagValue);
    tag.Set(tagText);
}

void CCObject::OnCommandStarted(int)
{
}

// From src/Game/0x006A21A0_CCCreature_PersonalSpace.cpp
// FUNCTION: 0x006A21A0
float CCCreature::PersonalSpace()
{
    if (appearance != 0)
        return appearance->radius;
    return 0.0f;
}

// From src/Game/0x006A21C0_CCCreature_QueueDriveCommand.cpp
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

// From src/Game/0x006A22D0_CCCreature_QueueTurnCommand.cpp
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

// From src/Game/0x006A2400_CCCreature_SetStealthEnabled.cpp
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
                    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x47535448, &s, 0);
                }
            }
        }
    }
    field_0x948->SetVolume(volume);
    field_0x94C->SetVolume(volume);
    field_0x95C->SetVolume(volume);
    field_0x960->SetVolume(volume);
    handItemStealthDirty = 1;
}

// From src/Game/0x006A2570_CCCreature_Movement.cpp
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

// From src/Game/0x006A25C0_CCCreature_EventHandler.cpp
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
        CCObject *creature = (CCObject *)g_clientExoApp->GetCreatureById(id);
        CCArea *area = Area();
        if (creature != 0 && area != 0)
        {
            __declspec(align(16)) Math::Vector4f pos;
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

// From src/Game/0x006A26D0_CCCreature_ChooseAmbientIdle.cpp
// FUNCTION: 0x006A26D0
void CCCreature::ChooseAmbientIdle()
{
    ScriptVariableTable *sb = &scriptVariables;
    if (sb != 0)
    {
        union {
            int buf[4];
            float f;
        } u;
        u.buf[0] = 0;
        u.buf[1] = 1;
        int r = sb->ForScript_GetLocalInt((const ScriptVariableKey *)&u.buf[0]);
        if ((r & 1) > 0 && (r & 2) > 0)
        {
            u.buf[2] = 0;
            u.buf[3] = 3;
            int n = sb->ForScript_GetLocalInt((const ScriptVariableKey *)&u.buf[2]);
            u.f = 0.0f;
            if (n > 0 && g_rules->GetFloat(0xaa, n, 0x52be3c5e, &u.f) == true)
            {
                int v = (int)u.f;
                if (v >= 0)
                {
                    CCObject *obj = (CCObject *)this;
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

// From src/Game/0x006A27B0_CCCreature_LoadTemplate.cpp
// FUNCTION: 0x006A27B0
int CCCreature::LoadTemplate(void *resref, bool flag, void *tag)
{
    CExoGFF *gff = new CExoGFF(resref, 0x7eb);
    if (gff->loaded == 0)
    {
        delete gff;
        {
            ECBase::ECString s(((ResRef *)resref)->ToCString());
        }
        return 0;
    }
    unsigned int root;
    gff->GetRootStruct(&root);
    this->ReadFields(gff, &root, flag ? 9u : 1u);
    const char *text = ((ResRef *)resref)->ToCString();
    {
        ECBase::ECString converted(text);
        wsA = converted;
    }
    if (tag != 0 && static_cast<ECBase::ECString *>(tag)->size() != 0)
    {
        this->SetTag(tag);
    }
    delete gff;
    return 1;
}

// From src/Game/0x006A2900_CCCreature_LoadTemplateAndFinish.cpp
// FUNCTION: 0x006A2900
int CCCreature::LoadTemplateAndFinish(void *resref, void *fields, void *tag)
{
    bool saved = modelBuildAllowed;
    modelBuildAllowed = false;
    int ok = LoadTemplate(resref, false, tag);
    modelBuildAllowed = saved;
    if (ok)
    {
        OnCreated((int)fields);
        return 1;
    }
    return 0;
}

// From src/Game/0x006A2960_CCCreature_IsInConversation.cpp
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

// From src/Game/0x006A29A0_CCCreature_CreateBackpack.cpp
// FUNCTION: 0x006A29A0
void CCCreature::CreateBackpack()
{
    Inventory *inv = 0;
    inv = new Inventory(CreatureOwnerId(this), 9, 12);
    inventory.Set(inv);
}

// From src/Game/0x006A2A20_CCCreature_DropWalk.cpp
// FUNCTION: 0x006A2A20
void CCCreature::DropWalk()
{
    Movement()->Clear();
    movementController.SetState(0);
}

// From src/Game/0x006A2A40_CCCreature_SetupMovementPath.cpp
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

// From src/Game/0x006A2AD0_CCCreature_HasRangedWeapon.cpp
// FUNCTION: 0x006A2AD0
int CCCreature::HasRangedWeapon()
{
    int result = 0;
    if (ForScript_IsHumanoid())
    {
        void *eq = equipment.Get();
        CCItem *item = ((SlotItemLocation *)((char *)eq + 0x24))->ItemIn(result);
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

// From src/Game/0x006A2B40_CCCreature_GetHandItems.cpp
// FUNCTION: 0x006A2B40
void CCCreature::GetHandItems(void **mainHand, void **offHand)
{
    Equipment *e = equipment.Get();
    *mainHand = (void *)e->slots.GetItemIdAt(0);
    e = equipment.Get();
    *offHand = (void *)e->slots.GetItemIdAt(1);
}

// From src/Game/0x006A2B80_CCCreature_IsHostileTo.cpp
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

// From src/Game/0x006A2BB0_CCCreature_CanPerceive.cpp
// FUNCTION: 0x006A2BB0
int CCCreature::CanPerceive(unsigned int id, int flag, CRoom *r, float *pos)
{
    if (flag != 0 && r != 0)
    {
        CCCreature *other = g_clientExoApp->GetCreatureById(id);
        if (other != 0 && other->areaId == this->areaId)
        {
            CRoom *otherRoom = other->room;
            if (r->SeesRoom(otherRoom))
            {
                if (this->IsDead() != 1)
                {
                    if (static_cast<unsigned char>(other->IsActive()))
                    {
                        if (other->IsDead() != 1)
                        {
                            __declspec(align(16)) Math::Vector4f p;
                            __declspec(align(16)) Math::Vector4f q;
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

// From src/Game/0x006A2CC0_CCCreature_GetParty.cpp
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

// From src/Game/0x006A2CE0_CCCreature_IsActivePartyMember.cpp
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

// From src/Game/0x006A2D30_CCCreature_CheckRoamDistance.cpp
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

// From src/Game/0x006A2E60_CCCreature_FindItemByTag.cpp
// FUNCTION: 0x006A2E60
void *CCCreature::FindItemByTag(void *tag)
{
    void *result = inventory.Get()->FindByTag(*static_cast<const ECBase::ECString *>(tag));
    if (result == 0)
    {
        result = equipment.Get()->FindByTag(*static_cast<const ECBase::ECString *>(tag));
    }
    return result;
}

// From src/Game/0x006A2EA0_CCCreature_CountItemsByTag.cpp
// FUNCTION: 0x006A2EA0
int CCCreature::CountItemsByTag(void *tag)
{
    int a = inventory.Get()->CountByTag(*static_cast<const ECBase::ECString *>(tag));
    int b = equipment.Get()->CountByTag(*static_cast<const ECBase::ECString *>(tag));
    return a + b;
}

// From src/Game/0x006A2EE0_CCCreature_OnItemAdded.cpp
// FUNCTION: 0x006A2EE0
void CCCreature::OnItemAdded(void *item)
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
    InventoryFlagGuard guard;
    ItemPossessor::OnItemAdded(item);
}

// From src/Game/0x006A2FA0_CCCreature_OnItemRemoved.cpp
// FUNCTION: 0x006A2FA0
void CCCreature::OnItemRemoved(void *item)
{
    if (GetParty() != 0)
    {
        unsigned int id = CGameObject_data.Get();
        if (!GetParty()->IsInParty(id))
        {
            InventoryFlagScope scope(2);
            ItemPossessor::OnItemRemoved(item);
            return;
        }
    }
    ItemPossessor::OnItemRemoved(item);
}

// From src/Game/0x006A3060_CCCreature_UpdateMeleeRingCentre.cpp
// FUNCTION: 0x006A3060
void CCCreature::UpdateMeleeRingCentre(int ringIndex)
{
    Math::Vector4f tmp;
    MeleeRing *ring = meleeRings.At(ringIndex);
    __declspec(align(16)) Math::Vector4f p;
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
                crust = static_cast<Graphics::IAnimatableNode *>(obj->FindCrustHookNode(node));
        }
    }
    if (crust != 0)
    {
        __declspec(align(16)) Math::Vector4f v(0.0f, 0.0f, 0.0f, 1.0f);
        crust->GetWorldTranslation(&v.x);
        base = *(__m128 *)((Vector3 *)&tmp)->FromHomogeneous(&v);
    }
    else
    {
        base = *(__m128 *)&p;
    }
    float off = ring->offset;
    __declspec(align(16)) Math::Vector4f d;
    d.x = orientation.x * off;
    d.y = orientation.y * off;
    d.z = orientation.z * off;
    *(__m128 *)&ring->centre = _mm_add_ps(base, *(__m128 *)&d);
}

// From src/Game/0x006A3150_CCCreature_ApplyRootMotion.cpp
__forceinline void *operator new(unsigned int, Quaternion *p)
{
    return p;
}

__forceinline void *operator new(unsigned int, Math::Vector4f *p)
{
    return p;
}

namespace
{
struct ApplyRootMotionModel
{
    Quaternion rotation;
    __declspec(align(16)) Math::Vector4f position;
    __declspec(align(16)) Quaternion scratch;
    ApplyRootMotionModel()
    {
    }
    ~ApplyRootMotionModel()
    {
    }
};

struct ApplyRootMotionState
{
    Quaternion rotation;
    volatile float absRate;
    struct
    {
        float x, y, z, w;
    } adjusted, source;
    ApplyRootMotionState()
    {
    }
    ~ApplyRootMotionState()
    {
    }
};

struct ApplyRootMotionGoal
{
    Math::Vector4f pos;
    Quaternion rot;
    ApplyRootMotionGoal()
    {
    }
    ~ApplyRootMotionGoal()
    {
    }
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
    ApplyRootMotionModel model;
    Math::Vector4f &modelA = model.position;
    Quaternion &modelB = model.rotation;
    Quaternion &angles = model.scratch;
    Graphics::IBaseObject *mo = static_cast<Graphics::IBaseObject *>(CCObject::GetCurrentModel());
    new (&modelA) Math::Vector4f(mo->GetPlace());
    mo = static_cast<Graphics::IBaseObject *>(CCObject::GetCurrentModel());
    new (&modelB) Quaternion(mo->GetOrientation());
    RootMotion *rm = &anim->rootMotion;
    ApplyRootMotionState motion;
    Math::Vector4f &rot = *(Math::Vector4f *)&motion.adjusted;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    rot.w = 1.0f;
    Quaternion &qStack58 = motion.rotation;
    qStack58.w = 1.0f;
    qStack58.x = 0.0f;
    qStack58.y = 0.0f;
    qStack58.z = 0.0f;
    Math::Vector4f &pos = *(Math::Vector4f *)&motion.source;
    pos.x = position.x;
    pos.y = position.y;
    pos.z = position.z;
    __declspec(align(16)) Math::Vector4f outRot;
    outRot.x = pos.x;
    outRot.y = pos.y;
    outRot.z = pos.z;
    __declspec(align(16)) Math::Vector4f vel;
    vel.x = orientation.x;
    vel.y = orientation.y;
    vel.z = orientation.z;
    __declspec(align(16)) Math::Vector4f velCopy;
    velCopy.x = pos.x;
    velCopy.y = pos.y;
    velCopy.z = pos.z;
    __declspec(align(16)) Math::Vector4f orient;
    orient.x = orientation.x;
    orient.y = orientation.y;
    orient.z = orientation.z;
    unsigned char moved = rm->Update(&velCopy, &orient, (int)(dt * 1000.0));
    if (moved)
        *(__m128 *)&pos = *(__m128 *)rm;
    SyncAlign *sa = &syncAlign;
    SyncRecord *rec = sa->record;
    bool bVar3;
    if (rec == 0 || !((motion.absRate = (float)fabs((double)rec->rate)) > 1e-06f))
    {
        bVar3 = false;
        if (!moved)
            return;
    }
    else
        bVar3 = true;
    rec = (SyncRecord *volatile &)sa->record;
    unsigned char uVar6 = 0;
    __declspec(align(16)) Math::Vector4f stepPos;
    if (rec == 0 || !(rec->rate > 1e-06f))
    {
        if (sa->IsRateNegative())
        {
            ApplyRootMotionGoal goal;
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
            stepPos.x = velCopy.x;
            stepPos.y = velCopy.y;
            stepPos.z = velCopy.z;
            stepPos.w = 1.0f;
            sa->StepToGoal(dt, &modelA, &modelB, &stepPos,
                           new (&angles) Quaternion(
                               Quaternion::FromYawPitchRoll(Vector3::ToAngle(*(Vector3 *)&orient), 0.0f, 0.0f)),
                           -1.0f, &goalPos, &goalRot);
            float *fp = Vector3::FromAngle(&angles.x, Quaternion::Yaw(&goalRot));
            *(__m128 *)&vel = *(__m128 *)fp;
            outRot.NormalizedW(&goalPos.x);
        }
        else
        {
            *(__m128 *)&outRot = *(__m128 *)&velCopy;
            *(__m128 *)&vel = *(__m128 *)&orient;
        }
    }
    else
    {
        sa->AdjustRootMotion(dt, &modelA, &modelB, &rot, &qStack58);
        float *fp = Vector3::FromAngle(&stepPos.x, Quaternion::Yaw(&qStack58));
        *(__m128 *)&vel = *(__m128 *)fp;
        outRot.NormalizedW(&rot.x);
    }
    RefreshGroundCache();
    outRot.z = groundHeight;
    if (manualPlacement == 0)
        MoveTo(dt, &outRot, (RootMotion *)&pos);
    else
        SetPosition(&outRot, false);
    vel.z = 0.0f;
    Vector3 *nv = Vector3::Normalized((Vector3 *)&angles, (const Vector3 *)&vel);
    *(__m128 *)&vel = *(__m128 *)nv;
    SetOrientation((const __m128 *)&vel);
    rec = sa->record;
    if (rec != 0 && rec->rate < -1e-06f)
    {
        RefreshGroundCache();
        velCopy.z = groundHeight;
        stepPos.x = velCopy.x;
        stepPos.y = velCopy.y;
        stepPos.z = velCopy.z;
        stepPos.w = 1.0f;
        uVar6 = sa->StepToGoal(
            dt, &modelA, &modelB, &stepPos,
            new (&angles) Quaternion(Quaternion::FromYawPitchRoll(Vector3::ToAngle(*(Vector3 *)&orient), 0.0f, 0.0f)),
            -1.0f, &rot, &qStack58);
    }
    if (bVar3)
    {
        mo = static_cast<Graphics::IBaseObject *>(CCObject::GetCurrentModel());
        mo->SetPlace(&rot);
        mo = static_cast<Graphics::IBaseObject *>(CCObject::GetCurrentModel());
        mo->SetOrientation(&qStack58);
        if (uVar6)
        {
            sa->SetRate(0.0f);
            return;
        }
    }
}

// From src/Game/0x006A3610_CCCreature_ReleaseMeleeRingClaim.cpp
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

// From src/Game/0x006A3650_CCCreature_GetGender.cpp
// FUNCTION: 0x006A3650
unsigned char CCCreature::GetGender()
{
    return appearance->gender;
}

// From src/Game/0x006A3660_CCCreature_IsDead.cpp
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

// From src/Game/0x006A3690_CCCreature_ResetStealthCheckCountdown.cpp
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

// From src/Game/0x006A3700_CCCreature_SetMovementSpeedMultiplier.cpp
// FUNCTION: 0x006A3700
void CCCreature::SetMovementSpeedMultiplier(float value)
{
    movementController.speedMultiplier = value;
}

// From src/Game/0x006A3710_CCCreature_DestroyTactics.cpp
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

// From src/Game/0x006A3750_CCCreature_IsImmortal.cpp
// FUNCTION: 0x006A3750
int CCCreature::IsImmortal()
{
    bool isType = GetCurrentCommandType() == ScriptConst::COMMAND_TYPE_DEATHBLOW;
    if (immortal != 0 || isType)
        return 1;
    return 0;
}

namespace
{
struct DeathblowSyncVectors
{
    Math::Vector4f off, scaled;
    DeathblowSyncVectors()
    {
    }
};
} // namespace

// From src/Game/0x006A3780_CCCreature_FindDeathblowSyncPlacement.cpp
// FUNCTION: 0x006A3780
int CCCreature::FindDeathblowSyncPlacement(CCCreature *target)
{
    static float s_deathblowSyncMaxDistance = 1.5f;
    struct
    {
        int chosen;
        float best;
        int row;
    } state;
    state.chosen = 0;
    state.row = 0;
    if (target->appearance != 0)
        state.row = target->appearance->appearanceType;
    state.best = 65505.0f;
    for (unsigned n = 0; n < 5; ++n)
    {
        int i = n + 1;
        struct
        {
            float angTgt, dist, pct;
        } placement;
        if (!GdaTables::GetSyncPlacement(i + 0x75, state.row, &placement.pct, &placement.pct, &placement.angTgt,
                                         &placement.dist))
            return state.chosen;
        DeathblowSyncVectors vectors;
        __declspec(align(16)) Vector3 rot;
        Quaternion q = Quaternion::FromYawPitchRoll(-placement.angTgt, 0.0f, 0.0f);
        Quaternion::RotateVector(&rot, &q, (Vector3 *)&target->orientation);
        vectors.scaled.x = placement.dist * rot.x;
        vectors.scaled.y = rot.y * placement.dist;
        vectors.scaled.z = placement.dist * rot.z;

        vectors.off.v = _mm_sub_ps(_mm_add_ps(target->position.v, vectors.scaled.v), position.v);
        float d = vectors.off.x * vectors.off.x + vectors.off.y * vectors.off.y + vectors.off.z * vectors.off.z;
        if (d < (float)(s_deathblowSyncMaxDistance * s_deathblowSyncMaxDistance) && state.best > d)
        {
            state.best = d;
            state.chosen = i;
            double a = PersonalSpace();
            double b = PersonalSpace();
            float prod = (float)(b * a);
            if (d < prod)
                break;
        }
    }
    return state.chosen;
}

// From src/Game/0x006A3920_CCCreature_QueueInteractCommand.cpp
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

// From src/Game/0x006A3A30_CCCreature_CanBleed.cpp
// FUNCTION: 0x006A3A30
bool CCCreature::CanBleed()
{
    C2DASource *table = g_rules->gdaStore->FindTable(2);
    unsigned short type = appearance->appearanceType;
    int value = 1;
    table->GetIntByRowId(type, 0x423ad260, &value);
    return value != 0;
}

// From src/Game/0x006A3A80_CCCreature_GetDecayBehaviour.cpp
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

// From src/Game/0x006A3AD0_CCCreature_CanCorpseDecay.cpp
// FUNCTION: 0x006A3AD0
bool CCCreature::CanCorpseDecay()
{
    if (!decayDelaySet)
    {
        if ((!noPermanentDeath || creaturePoolRef) && !combatantType &&
            (!g_clientExoApp->GetParty() ||
             !g_clientExoApp->GetParty()->IsInPartyPool(static_cast<int>(CGameObject_data.Get()))))
        {
            ScriptVariableTable *sb = &scriptVariables;
            if (!sb || GetLocal(sb) <= 0)
            {
                int behaviour = GetDecayBehaviour();
                return behaviour == 0 || behaviour == 3;
            }
        }
        return false;
    }
    return true;
}

// From src/Game/0x006A3B90_CCCreature_FillCastRecordFromEffect.cpp
// FUNCTION: 0x006A3B90
void CCCreature::FillCastRecordFromEffect(CDataArrays *effect)
{
    if (static_cast<CGameEffect *>(effect)->abilityId != 0)
    {
        CastRecord *record = GetCastRecord();
        if (record != 0)
        {
            record->ability = static_cast<CGameEffect *>(effect)->abilityId;
            record->targetId = (unsigned int)effect->GetObject(1);
        }
    }
}

// From src/Game/0x006A3BC0_CCCreature_PlaceObstacle.cpp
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
        Movement()->SetObstacle(&position, (void *)areaId, ghost != 0, flagB);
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

// From src/Game/0x006A3C50_CCCreature_StartRootMotionLunge.cpp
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
            *(__m128 *)&anim->rootMotion.targetPosition = *pos;
            anim->rootMotion.hasTargetPosition = 1;
            anim->rootMotion.endTimeMs = 0x1f4;
        }
    }
}

// From src/Game/0x006A3CB0_CCCreature_IsRootMotionLunging.cpp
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

// From src/Game/0x006A3CD0_CCCreature_ClearRootMotionFlags.cpp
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

// From src/Game/0x006A3D00_CCCreature_InMeleeReach.cpp
// FUNCTION: 0x006A3D00
bool CCCreature::InMeleeReach(CCCreature *other, Math::Vector4f *param_2)
{
    float fVar3 = (float)(CCObject::PersonalSpaces((int *)other, (int *)this) + (double)1.2f);
    __m128 d = _mm_sub_ps(other->position.v, position.v);
    float d2 = (d.m128_f32[1] * d.m128_f32[1] + d.m128_f32[0] * d.m128_f32[0]) + d.m128_f32[2] * d.m128_f32[2];
    float dist = sqrtf(d2);
    return dist <= fVar3 && SubActions::WithinBand(&other->position, param_2, 1.2f, 0.0f);
}

// From src/Game/0x006A3DC0_CCCreature_InStrikingReach.cpp
// FUNCTION: 0x006A3DC0
bool CCCreature::InStrikingReach(CCObject *target)
{
    bool result = true;
    if (target->objectType == 6)
    {
        float reach = (float)(CCObject::PersonalSpaces((int *)this, (int *)target) + 1.2000000476837158);
        Math::Vector4f out;
        target->GetStrikePoint(&out, (int)&position);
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

// From src/Game/0x006A3E80_CCCreature_IsWithinCameraRange.cpp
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
        struct
        {
            int flag;
            int count;
            int layout;
        } values;
        values.count = table->vf14();
        for (int row = 0; row < values.count; ++row)
        {
            ECBase::ECString str;
            table->GetStringByRowIndex(row, 0x88578372, &str);
            if (tagText == str || row == 0)
            {
                table->GetIntByRowIndex(row, 0x35a753c0, &values.layout);
                table->GetIntByRowIndex(row, 0xaf79ba5c, &values.flag);
                equipmentLayout.Set(values.layout);
                canSwitchWeaponSets.Set(values.flag != 0);
                table->GetIntByRowIndex(row, 0xbf749e61, (int *)&equippableSlotMask);
            }
        }
    }
}

// From src/Game/0x006A4000_CCCreature_SignalAttackPending.cpp
// FUNCTION: 0x006A4000
void CCCreature::SignalAttackPending(void *param)
{
    unsigned int id = CGameObject_data.Get();
    CScriptEvent *ev = new CScriptEvent();
    ev->creator = id;
    ev->type = ScriptConst::EVENT_TYPE_COMMAND_PENDING;
    ev->SetInteger(0, ScriptConst::COMMAND_TYPE_ATTACK);
    ev->SetInteger(1, 1);
    ev->SetObject(0, id);
    ev->SetObject(1, (int)param);
    RunEventScript(ev);
}

// FUNCTION: 0x006A40D0
bool CCCreature::GetSwingResults(int *result, int *wieldMask)
{
    unsigned mainType = 0;
    unsigned offType = 0;
    void *mainRec = GetMainHandAttackRecord();
    if (mainRec != 0)
    {
        mainType = *(int *)mainRec;
    }
    void *offRec = GetOffHandAttackRecord();
    if (offRec != 0)
    {
        offType = *(int *)offRec;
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
            int merged = reinterpret_cast<Combat *>(this)->MergeAttackResults(mainType, offType);
            *result = merged;
            return true;
        }
    }
    return false;
}

// From src/Game/0x006A41A0_CCCreature_PlayAttackAnimationRow.cpp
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

// From src/Game/0x006A4270_CCCreature_GetMinimapFlags.cpp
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

// From src/Game/0x006A42E0_CCCreature_UpdateModelOnScreen.cpp
// FUNCTION: 0x006A42E0
void CCCreature::UpdateModelOnScreen()
{
    modelOnScreen = 0;
    Graphics::IBaseObject *model = (Graphics::IBaseObject *)CCObject::GetCurrentModel();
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
            Graphics::IBaseObject *m2 = (Graphics::IBaseObject *)obj->CCObject::GetCurrentModel();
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
void EffectGUIInfo::SyncFromEffect(void *effect)
{
    CGameEffect *e = (CGameEffect *)effect;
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

// From src/Game/0x006A4450_CombatTreeSetRecord_CombatTreeSetRecord.cpp
// FUNCTION: 0x006A4450
CombatTreeSetRecord::CombatTreeSetRecord()
{
    weaponSet = CCCombatData::s_weaponSetNone.styleId;
    name = CCCombatData::s_weaponSetNone.nameA;
    desc = CCCombatData::s_weaponSetNone.nameB;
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

// FUNCTION: 0x006A4500
bool CCPlaceable::IsInventoryEmpty()
{
    ItemLocation *loc = inventory.Get();
    return loc->ItemLocation::GetItemCount() == 0;
}

// FUNCTION: 0x006A4520 SmartData::Attribute<PortraitProperties *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006A4550 SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::HasMember
// FUNCTION: 0x006A4570 SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberCount
// FUNCTION: 0x006A4590 SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetOwner
// FUNCTION: 0x006A45C0 SmartData::Attribute<CCCreatureStats *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006A45F0 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromAttribute
// FUNCTION: 0x006A4650 SmartData::Attribute<Equipment *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006A4680 SmartData::Attribute<Equipment *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberCount

// FUNCTION: 0x006A46A0
template <>
void *SmartData::IndexedPointerMemberLookup<Equipment *>::GetMemberName(Equipment *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006A4720 SmartData::Attribute<Inventory *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x006A4750
template <> void *SmartData::PointerArrayMemberIteratorImpl<Equipment>::GetValue()
{
    return location->GetItemAttributeByIndex(index);
}

// FUNCTION: 0x006A4770
template <>
void *SmartData::IndexedPointerMemberLookup<Inventory *>::GetMemberName(Inventory *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006A47F0 SmartData::Attribute<PartyTactics *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x006A4860
void Gff4::BlockRef::SetSint16(unsigned int fieldId, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = (Gff4::Field *)view.FindFieldById(fieldId);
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
        block->WriteUInt16(GetFieldOffset(field) + blockOffset, (unsigned short *)value);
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

namespace Messages
{
namespace Private
{
// FUNCTION: 0x006A4CF0
bool MessageHandler::Handle_GameObjectReceiver(void *receiver, void *message)
{
    char *p = receiver ? (char *)receiver - 0x18 : 0;
    return (((Target *)(p + adjust))->*handlerFn)(message);
}
} // namespace Private
} // namespace Messages

// FUNCTION: 0x006A4D50
unsigned short Gff4::Block::ReadUInt16(void *file, int offset)
{
    Gff4::Block *block = (Gff4::Block *)file;
    return *(unsigned short *)((unsigned char *)block->data + offset);
}

// From src/Game/0x006A4EA0_CCCreature_GetStrikePoint.cpp

// FUNCTION: 0x006A4EA0
Math::Vector4f *CCCreature::GetStrikePoint(Math::Vector4f *out, int from)
{
    MeleeRing *r;
    out->x = position.x;
    out->y = position.y;
    out->z = position.z;
    // the slot's second argument is a pointer (InStrikingReach 0x006A3DC0 passes
    // a position); CCObject.h has it as int
    r = meleeRings.NearestUsableRing((unsigned int *)from);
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

// From src/Game/0x006A4F00_CAppearance_LoadFromCreatureTemplate.cpp
// FUNCTION: 0x006A4F00
bool __cdecl CAppearance::LoadFromCreatureTemplate(CAppearance *appearance, void *resref)
{
    struct
    {
        char bytes[20];
    } list;
    unsigned int root;
    unsigned int elem;
    int success;
    unsigned char slot;
    unsigned int index;
    CExoGFF *gff = new CExoGFF(TemplateResourceAddress(*static_cast<const ECBase::ECString *>(resref)), 0x7eb);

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
                    ResRef slotRes = gff->ReadFieldCResRef(&elem, "TemplateResRef", &success, CResRef(""));
                    if (success != 0)
                    {
                        if (item.CCItem::LoadTemplate((CResRef *)&slotRes, false, 0) && slot != 0xff)
                        {
                            appearance->SetSlotBaseItem(slot, item.baseItemRow);
                            static_cast<CAppearance *volatile &>(appearance)->SetSlotVariation(slot, item.variation);
                            appearance->SetSlotMaterialType(slot, item.materialType.Get());
                            appearance->SetSlotTintOverride(slot, item.tintOverride);
                            static_cast<CAppearance *volatile &>(appearance)->SetSlotHeraldry(slot, item.heraldry);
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

// From src/Game/0x006A51C0_CCCreature_GetSyncTreeName.cpp
// FUNCTION: 0x006A51C0
bool CCCreature::GetSyncTreeName(ECBase::ECString *outName)
{
    CAppearance *a = appearance;
    bool result = false;
    if (a != 0)
    {
        AppearanceCache::AppearanceEntry *entry =
            (AppearanceCache::AppearanceEntry *)g_appearanceCache.GetEntry(a->appearanceType);
        *outName = entry->s60;
        result = outName->operator!=(&g_emptyString);
    }
    return result;
}

// From src/Game/0x006A5200_CCCreature_ThrottleUpdate.cpp
// FUNCTION: 0x006A5200
bool CCCreature::ThrottleUpdate(float *param_1)
{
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
            static unsigned char s_throttleUpdates = 1;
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

// From src/Game/0x006A52C0_CCCreature_UpdateInteractionMarker.cpp
// FUNCTION: 0x006A52C0
void CCCreature::UpdateInteractionMarker(bool force, bool highlightHeld)
{
    bool create = false;
    if (cursorTargeted != 0 || highlighted != 0 || force)
    {
        bool active = (unsigned char)static_cast<SEffectsHolder *>(this)->IsActive() ? true : false;
        active = active && deactivationPending == 0;
        bool ok = (!IsDead() && static_cast<unsigned char>(IsPickable()) && CanGlow()) ? true : false;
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

// From src/Game/0x006A53D0_CCCreature_OnAnimationPlayed.cpp
// FUNCTION: 0x006A53D0
void CCCreature::OnAnimationPlayed()
{
    CCObject::OnAnimationPlayed();
    ResumeLookAt();
}

// From src/Game/0x006A53E0_CCCreature_UpdateAILevel.cpp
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

// From src/Game/0x006A5490_CCCreature_UpdateLightSubsetIndex.cpp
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
        g_clientExoApp->pathfindingWorld->GetCellData((void *)&loc, 0, &subset);
        SetLightSubsetIndex(subset);
    }
}

// From src/Game/0x006A5510_CCCreature_UpdateVegetationSound.cpp
// FUNCTION: 0x006A5510
void CCCreature::UpdateVegetationSound(const float *position)
{
    if (Audio::ShouldPlayMovementSound(this))
    {
        __m128 pos;
        pos.m128_f32[0] = this->position.x;
        pos.m128_f32[1] = this->position.y;
        pos.m128_f32[2] = this->position.z;
        if (position != 0)
        {
            pos = *(const __m128 *)position;
        }
        {
            __m128 diff = _mm_sub_ps(vel9F0.v, pos);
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
                        vel9F0.v = pos;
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

static __forceinline unsigned AppearanceType(CAppearance *appearance)
{
    return appearance->appearanceType;
}

static __forceinline AppearanceCache::AppearanceEntry *AppearanceRow(CAppearance *appearance)
{
    return static_cast<AppearanceCache::AppearanceEntry *>(g_appearanceCache.GetEntry(AppearanceType(appearance)));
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
        CCItem *it = eq->slots.ItemIn(0);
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
        CCItem *it = eq->slots.ItemIn(0);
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

// From src/Game/0x006A59D0_CCCreature_ResetTwitchCountdown.cpp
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

// From src/Game/0x006A5B00_CCCreature_MakeAbilityCastSoundKey.cpp
// FUNCTION: 0x006A5B00
bool CCCreature::MakeAbilityCastSoundKey(void *eventString, unsigned int *key)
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

// From src/Game/0x006A5B70_CCCreature_OnAnimEventWeaponBlocked.cpp
// FUNCTION: 0x006A5B70
bool CCCreature::OnAnimEventWeaponBlocked(void *event)
{
    if (Lod::IsModelLevelAtMost2(this) != 0)
    {
        CreatureScopedVisualEffectParams buf;
        buf.value.f0 = 8;
        buf.value.owner = CGameObject_data.Get();
        VfxManager::Get()->Place(&buf.value, -1, 0, 0, 0, 0);
    }
    return true;
}

// From src/Game/0x006A5C10_CCCreature_OnAnimEventDecapitateVFX.cpp
// FUNCTION: 0x006A5C10
bool CCCreature::OnAnimEventDecapitateVFX(void *event)
{
    if (CanBleed())
    {
        CreatureScopedVisualEffectParams p;
        p.value.f0 = 0x402;
        p.value.owner = CGameObject_data.Get();
        int r = VfxManager::Get()->Place(&p.value, -1, 0, 0, 0, 0);
        return r != -1;
    }
    return true;
}

// FUNCTION: 0x006A5CD0
void CCCreature::DestroyMadeAmmo(int weaponSet)
{
    if (g_inventoryFlags & 0x200)
        return;
    ItemLocationKey key(0, 0, ItemLocationKeySlotSet(2, weaponSet));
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

// From src/Game/0x006A5DE0_CCCreature_SnapToGround.cpp
// FUNCTION: 0x006A5DE0
void CCCreature::SnapToGround(float *position)
{
    if (GetArea() != 0)
    {
        RefreshGroundCache();
        float fVar1 = groundHeight;
        volatile float z = this->position.z;
        position[2] = z;
        position[2] = GetArea()->GroundHeight(position, 0, 0);
        float h = GetHeight(0);
        float diff = position[2] - fVar1;
        if (fabs(diff) > h)
        {
            CWalkHitInfo hit;
            Math::Vector4f a0;
            Math::Vector4f start;
            start.x = position[0];
            start.y = position[1];
            Math::Vector4f a80;
            a80.x = 0;
            a80.y = 0;
            a80.z = 0;
            a0.x = 0;
            a0.y = 0;
            a0.z = 0;
            start.z = h + fVar1;
            // CCArea.h declares the hit record as HitInfo; the caller's is a
            // CWalkHitInfo
            unsigned char r =
                GetArea()->RaycastAllSegmentWalk(&this->position.v, &start.v, &a80.v, &a0.v, (HitInfo *)&hit);
            if (r == 0)
            {
                position[2] = fVar1;
            }
        }
    }
}

// From src/Game/0x006A5F40_CCCreature_ForScript_SetControllable.cpp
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

// From src/Game/0x006A5F90_CCCreature_SetSelectionVfx.cpp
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
            CreatureScopedVisualEffectParams args;
            args.value.f0 = param_1;
            args.value.owner = CGameObject_data.Get();
            selectionVfxHandle = VfxManager::Get()->Place(&args.value, -1, 0, 0, 0, 0);
        }
        selectionVfxRow = param_1;
    }
}

// From src/Game/0x006A6080_CCCreature_RaiseAttackImpact.cpp
// FUNCTION: 0x006A6080
void CCCreature::RaiseAttackImpact(void *swing, void *impact)
{
    AttackRecord *rec = static_cast<AttackRecord *>(impact);
    if (swing == 0 || impact == 0 || rec->result == 0)
        return;
    unsigned int id = CGameObject_data.Get();
    CScriptEvent *ev = new CScriptEvent();
    ev->type = ScriptConst::EVENT_TYPE_ATTACK_IMPACT;
    ev->creator = id;
    ev->SetObject(0, id);
    ev->SetObject(1, rec->targetId);
    ev->target = rec->targetId;
    ev->SetInteger(0, rec->result);
    ev->SetInteger(1, rec->effectId);
    g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, (int)CGameObject_data.Get(), (int)CGameObject_data.Get(), 10, ev);
    if (rec->result == 0 || rec->result == 3)
        return;
    Equipment *eq = equipment.Get();
    CCItem *pc = eq->slots.ItemIn(0xd);
    if (pc == 0)
    {
        bool right = SwingIsMainHand(swing);
        eq = equipment.Get();
        pc = eq->slots.ItemIn(!right);
    }
    if (pc != 0)
        pc->QueueOnHitEvents((unsigned int)impact, CGameObject_data.Get());
    CCCreature *other = g_clientExoApp->GetCreatureById(rec->targetId);
    if (other != 0)
    {
        Equipment *oq = other->equipment.Get();
        CCItem *pc2 = oq->slots.ItemIn(4);
        if (pc2 != 0)
            pc2->QueueOnHitEvents((unsigned int)impact, rec->targetId);
    }
}

// FUNCTION: 0x006A6230
void CCCreature::OnAnimEventAttackImpact(void *event)
{
    bool useMain = true;
    if (event != 0)
    {
        ECBase::ECString s(static_cast<AnimEvent *>(event)->value);
        if (s.Find(L"Left", 0) != -1)
            useMain = false;
    }
    void *impact;
    if (useMain)
        impact = GetMainHandAttackRecord();
    else
        impact = GetOffHandAttackRecord();
    RaiseAttackImpact(event, impact);
}

// From src/Game/0x006A62F0_CCCreature_OnAnimEventDeathblowDamage.cpp
// FUNCTION: 0x006A62F0
void CCCreature::OnAnimEventDeathblowDamage(AnimEvent *event)
{
    if (!CanBleed())
        return;
    int iVar3 = 0x3f7;
    if (event != 0)
    {
        event = (AnimEvent *)event->value; // the original reuses the parameter's
                                           // register for the text
        ECBase::ECString s((const wchar_t *)event);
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

// From src/Game/0x006A6400_CCCreature_FindAbilityItem.cpp
// FUNCTION: 0x006A6400
void *CCCreature::FindAbilityItem(int abilityId, ECBase::ECString *tag, bool allowAny)
{
    void *fallback = 0;
    ItemLocation *loc = inventory.Get()->backpack.Get();
    unsigned int count = loc->ItemLocation::GetItemCount();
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

// From src/Game/0x006A64B0_CCCreature_HandleEquipAnimationEvent.cpp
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

// From src/Game/0x006A6640_CCCreature_RefreshWieldedWeapons.cpp
// FUNCTION: 0x006A6640
void CCCreature::RefreshWieldedWeapons(int slot)
{
    bool bVar1;
    unsigned char cVar2;

    cVar2 = combatData->WeaponsDrawn();
    if (slot == 0 || slot == 1)
    {
        bVar1 = true;
    }
    else
    {
        bVar1 = false;
    }
    if (cVar2 != 0 && !bVar1)
    {
        HandleEquipAnimationEvent(3);
        HandleEquipAnimationEvent(4);
        return;
    }
    UpdateWeaponTrees(0, 0);
}

// FUNCTION: 0x006A6690
void __cdecl ApplyGhostVfxToItem(void *item)
{
    CGameEffect *effect = new CGameEffect(4);
    if (effect != 0)
    {
        effect->durationType = 4;
        effect->SetInteger(0, 0xbbf);
        effect->abilityId = 0x249f4;
        int creatorId = static_cast<CCItem *>(item)->CGameObject_data.Get();
        CGameEffect::SetCreatorFromObjectId(effect, creatorId);
        static_cast<CCItem *>(item)->AddEffect(effect);
    }
}

// From src/Game/0x006A6740_CCCreature_ConsumeAmmunition.cpp
// FUNCTION: 0x006A6740
void CCCreature::ConsumeAmmunition()
{
    Equipment *eq = equipment.Get();
    CCItem *loc = eq->slots.ItemIn(2);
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
                if (eq->slots.ItemIn(2) == 0)
                {
                    eq = equipment.Get();
                    CCItem *w = eq->slots.ItemIn(0);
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

// From src/Game/0x006A68C0_CCCreature_SetGender.cpp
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
bool EquipWeaponModel(unsigned int slot, CAppearance *app, AnimBaseWield *wield, volatile unsigned int p4)
{
    ECBase::ECString name;
    typedef ECBase::ECString (*VariationName)(unsigned short, unsigned char);
    VariationName lookup = reinterpret_cast<VariationName>(&Items::GetVariationModelName);
    name = lookup(app->GetSlotBaseItem((unsigned char)slot), app->GetSlotVariation((unsigned char)slot));
    if (name.size() != 0)
    {
        ECBase::ECString::Format(&name, L"%s%s", L"w_", name.c_str());
    }
    TintBlock tint;
    app->LoadSlotTints(&tint, slot);
    bool ok = LoadWeaponAndApplyTint(wield, &name, &tint, slot, (void *)p4, (void *)1);
    if (!ok)
    {
        return false;
    }
    AnimBaseWield::ApplyHeraldry(wield, slot, app->GetSlotHeraldry((unsigned char)slot));
    int c1 = -1;
    int c2 = -1;
    if (g_rules->GetInt(6, app->GetSlotBaseItem((unsigned char)slot), 0x7083f7d4, &c1))
    {
        if (g_rules->GetInt(6, app->GetSlotBaseItem((unsigned char)slot), 0xa4c2c80b, &c2))
        {
            unsigned char part = ((unsigned char)slot == 3) ? (unsigned char)c1 : (unsigned char)c2;
            if (!AttachWeaponPart(wield, app, (unsigned char)slot, part))
            {
                return false;
            }
        }
    }
    return true;
}

// From src/Game/0x006A6B90_CAppearance_UpdateHeadPartVisibility.cpp
// FUNCTION: 0x006A6B90
void CAppearance::UpdateHeadPartVisibility(void *appearance, void *model)
{
    if (appearance != 0 && model != 0)
    {
        Graphics::IBaseObject *holderModel = ((AnimBase *)model)->modelLods->currentModel;
        if (holderModel != 0)
        {
            unsigned char decap = ((CAppearance *)appearance)->decapitated;
            unsigned char part = 0;
            for (; part < 6; ++part)
            {
                ECBase::ECString name;
                ((CAppearance *)appearance)->HeadPartName(&name, part);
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

            Graphics::IRenderableNode *n = FindEquipmentPartNode((CAppearance *)appearance, (AnimBase *)model, 5);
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

// From src/Game/0x006A6D90_CCCreature_SetBodyOverlayWeightSlot0.cpp
// FUNCTION: 0x006A6D90
void CCCreature::SetBodyOverlayWeightSlot0(float blend)
{
    if (animBase == 0)
        return;
    unsigned short ty = appearance->appearanceType;
    bool c = (ty == 3);
    bool bVar3 = c && (GetGender() == ScriptConst::GENDER_FEMALE);
    bool bVar1 = movementController.combatSpeed;
    if (!bVar3)
    {
        Equipment *pEVar5 = equipment.Get();
        CCItem *iVar6 = pEVar5->slots.ItemIn(4);
        bool bOk = true;
        if (iVar6 != 0)
        {
            ECBase::ECString local_2c;
            unsigned short u = iVar6->baseItemRow;
            g_rules->GetString(6, u, 0x543cc507, &local_2c);
            if (local_2c.size() != 0 && !bVar1)
            {
                animBase->SetWeightRequest(0, 1, CRules::GetGlobalFloat(0x13, 0x3fc13de1, 0.1f), blend);
                bOk = false;
            }
        }
        if (!bOk)
            return;
        animBase->weightRequests.SetRequest(0, 1, 0.0f, blend);
    }
    else
    {
        Equipment *pEVar5 = equipment.Get();
        CCItem *iVar6 = pEVar5->slots.ItemIn(4);
        float local_30 = 0.0f;
        if (!bVar1 && iVar6 != 0)
        {
            int uVar2 = iVar6->baseItemRow;
            if (uVar2 >= 9)
            {
                if (uVar2 > 11)
                {
                    if (uVar2 == 12)
                        local_30 = 0.2f;
                    else
                        local_30 = 0.1f;
                }
                else
                    local_30 = 0.15f;
            }
            else
                local_30 = 0.1f;
        }
        animBase->weightRequests.SetRequest(0, 1, local_30, blend);
    }
}

// From src/Game/0x006A6F60_CCCreature_SetBodyOverlayWeightSlot1.cpp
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

// From src/Game/0x006A6FF0_CCCreature_UpdateCoarseSelectionActor.cpp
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
bool CCCreature::HandleMessage_AcquireItemMessage(AcquireItemMessage *msg)
{
    CCItem *item = g_clientExoApp->GetItemById(msg->itemId);
    if (item != 0)
    {
        GUI::GUIManager::Get()->PlayGUISound(0x12, L"Click");
        InventoryFlagsGuard restore;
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
bool CCCreature::HandleMessage_DropItemMessage(unsigned int *msg)
{
    CCItem *item = static_cast<CCItem *>(g_clientExoApp->GetItemById(msg[1]));
    if (item != 0)
    {
        InventoryFlagScope scope(0x400);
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

// From src/Game/0x006A73E0_CCCreature_HandleMessage_DisplayFloatyMessage.cpp
// FUNCTION: 0x006A73E0
bool CCCreature::HandleMessage_DisplayFloatyMessage(DisplayFloatyMessage *msg)
{
    CCParty *party = g_clientExoApp->GetParty();
    if (party == 0)
    {
        return false;
    }
    bool inParty = party->IsInParty(CGameObject_data.Get()) == 1;
    int style = msg->style;
    if (style != 1 && style != 2)
    {
        FloatyLayer::Get()->AddMessageFloaty(this, &msg->text, style, msg->colour, msg->duration);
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
    FloatyLayer::Get()->AddMessageFloaty(this, &msg->text, style, msg->colour, msg->duration);
    return true;
}

// From src/Game/0x006A74B0_CCCreature_HandleMessage_SetQuickslotMessage.cpp
static __forceinline CCCreatureStats *QuickslotStats(
    SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> &attribute)
{
    return attribute.Get();
}

// FUNCTION: 0x006A74B0
bool CCCreature::HandleMessage_SetQuickslotMessage(SetQuickslotMessage *m)
{
    QuickslotStats(stats)->SetQuickslot(m->slotIndex, m->abilityId, m->itemTag, m->itemTemplateResRef);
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
    AppearanceCache::AppearanceEntry::TerrainTilt tilt =
        static_cast<AppearanceCache::AppearanceEntry *>(g_appearanceCache.GetEntry(AppearanceType(appearance)))
            ->terrainTilt;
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
    float angle = DegreesToRadians(Vector3::ToAngle(reinterpret_cast<const Vector3 &>(direction)));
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
        Vector3f normal1(Vector3f::UnitZ());
        {
            Math::Vector4f probe = AddVectors(offset, front);
            area->GroundHeight(&probe, &found, &normal1);
        }
        if (found)
        {
            Vector3f normal2(Vector3f::UnitZ());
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
        float t = TiltAbs(pitch - curPitch);
        t = (float)(t / 180.0 < 1.0 ? t / 180.0 : 1.0);
        bodyTiltRateA = TiltLerp(s_terrainTiltMinRate, s_terrainTiltMaxRate, t);
        t = TiltAbs(roll - curRoll);
        t = (float)(t / 180.0 < 1.0 ? t / 180.0 : 1.0);
        bodyTiltRateB = TiltLerp(s_terrainTiltMinRate, s_terrainTiltMaxRate, t);
    }
    placementDirty = false;
}

// From src/Game/0x006A7AE0_CCCreature_UpdateBodyTilt.cpp
// FUNCTION: 0x006A7AE0
void CCCreature::UpdateBodyTilt(float dt)
{
    static volatile float s_bodyTiltRateScaleMode2 = 0.2f;
    static volatile float s_bodyTiltRateScaleMode1 = 0.8f;
    static volatile float s_bodyTiltRateScaleRootMotion = 0.1f;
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
    float diff = TiltAbs(bodyTiltA - pitch);
    if (diff < 1e-6f || applyAtOnce)
        newPitch = bodyTiltA;
    else
    {
        float step = bodyTiltRateA * rate * dt < diff ? bodyTiltRateA * rate * dt : diff;
        if (bodyTiltA < pitch)
            step = (float)(step * -1.0);
        newPitch = step + pitch;
    }
    float newRoll;
    diff = TiltAbs(bodyTiltB - roll);
    if (diff < 1e-6f || applyAtOnce)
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

// From src/Game/0x006A7D30_CCCreature_IsControlled.cpp
// FUNCTION: 0x006A7D30
bool CCCreature::IsControlled()
{
    int a = CGameObject_data.Get();
    if (a == g_clientExoApp->GetControlledCreatureId())
        return true;
    return false;
}

// From src/Game/0x006A7D50_CCCreature_SetRacialType.cpp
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

// From src/Game/0x006A7D90_CCCreature_GetRacialType.cpp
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

// From src/Game/0x006A7DD0_CCCreature_SetCurrentHealth.cpp
// FUNCTION: 0x006A7DD0
void CCCreature::SetCurrentHealth(int value, int flag)
{
    if (stats.Get())
    {
        (*stats.GetValueAddress())->SetCurrent(7, (float)value, flag);
    }
}

// From src/Game/0x006A7E10_CCCreature_PathBlocker.cpp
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
        __declspec(align(16)) Math::Vector4f pos;
        pos.x = bp->x;
        pos.y = bp->y;
        pos.z = bp->z;
        ECBase::ECDynArray<unsigned int> *objs = &area->objectIds;
        for (unsigned int i = 0; i < objs->size(); ++i)
        {
            pl = g_clientExoApp->GetPlaceableById(UIntArrayAt(objs, i));
            if (pl != 0)
            {
                __declspec(align(16)) Math::Vector4f diff;
                *(__m128 *)&diff = _mm_sub_ps(*(__m128 *)&pos, *(__m128 *)&pl->position);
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
        ECString *name = static_cast<ECString *>(anim->GetClipRootTreeName(clip));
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
                g_rules->GetString(1, IntArrayAt(abilities, i), 0x70f463fa, &tree);
                if (!tree.empty())
                    anim->SetBlendTreePriority(&tree, 0);
            }
        }
        name = static_cast<ECString *>(anim->GetClipRootTreeName(clip));
        ECString after(name ? *name : ECString(L""));
        if (!before.EqualsNoCase(after))
            Replay(this, anim->currentAnimId);
    }
}

// From src/Game/0x006A8380_CCCreature_IsWithinCombatApproachRange.cpp
// FUNCTION: 0x006A8380
bool CCCreature::IsWithinCombatApproachRange(unsigned int *outId, const Math::Vector4f *tpos, bool checkFacing)
{
    static float s_combatApproachSlack = 1.5f;
    static volatile float s_combatApproachRangeExtra = 0.25f;
    bool result = false;
    if (IsInCombat())
    {
        unsigned int id = combatData->attackTargetId;
        CCObject *target = (CCObject *)g_clientExoApp->GetObjectById(id);
        if (target != 0)
        {
            if (static_cast<unsigned char>(target->IsActive()))
            {
                __declspec(align(16)) Math::Vector4f tp;
                __declspec(align(16)) Math::Vector4f diff;
                tp.x = target->position.x;
                tp.y = target->position.y;
                tp.z = target->position.z;
                float extra;
                float radius = target->PersonalSpace();
                CCCreature *ct = target->GetCreature();
                if (ct != 0)
                {
                    MeleeRing *ring = ct->meleeRings.NearestUsableRing((unsigned int *)&this->position);
                    if (ring != 0)
                    {
                        diff.x = ring->centre.x;
                        diff.y = ring->centre.y;
                        diff.z = ring->centre.z;
                        radius = ring->radius;
                        *(__m128 *)&tp = *(__m128 *)&diff;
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
                                __declspec(align(16)) Math::Vector4f a;
                                *(__m128 *)&diff =
                                    _mm_sub_ps(*(__m128 *)static_cast<const Math::Vector4f *volatile &>(tpos),
                                               *(__m128 *)&this->position);
                                Vector3::Normalized((Vector3 *)&a, (const Vector3 *)&diff);
                                __m128 origin = _mm_load_ps(&this->position.x);
                                __m128 current = _mm_load_ps(&tp.x);
                                _ReadBarrier();
                                _mm_store_ps(&diff.x, _mm_sub_ps(current, origin));
                                Vector3::Normalized((Vector3 *)&tp, (const Vector3 *)&diff);
                                float dot = Vector3::Dot3(&a.x, &tp.x);
                                if (dot < 0.0f)
                                    result = false;
                            }
                            if (result)
                                *outId = *(volatile unsigned int *)&id;
                        }
                    }
                }
            }
        }
    }
    return result;
}

// From src/Game/0x006A8580_CCCreature_RecheckWeaponsDrawn.cpp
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
        QueueNewCommand(0x27, reinterpret_cast<int>(data), 0, 0, 0, 0, 0);
    }
    return true;
}

// From src/Game/0x006A8680_CCCreature_GetWeaponCombatRating.cpp
// FUNCTION: 0x006A8680
float CCCreature::GetWeaponCombatRating(int hand)
{
    float rating = 0.0f;
    void *mainHand;
    void *offHand;
    GetHandItems(&mainHand, &offHand);
    CCItem *pItem;
    if (hand == 1)
        pItem = g_clientExoApp->GetItemById((unsigned int)mainHand);
    else
        pItem = g_clientExoApp->GetItemById((unsigned int)offHand);
    if (pItem != 0)
    {
        g_rules->GetFloat(6, (unsigned int)pItem->baseItemRow, 0xa2ce7725, &rating);
    }
    return rating;
}

// From src/Game/0x006A86F0_CCCreature_GetWeaponBaseDamage.cpp
// FUNCTION: 0x006A86F0
int CCCreature::GetWeaponBaseDamage(int hand)
{
    int result = 0;
    void *mainHand;
    void *offHand;
    GetHandItems(&mainHand, &offHand);
    CCItem *pvVar2;
    if (hand == 1)
    {
        pvVar2 = g_clientExoApp->GetItemById((unsigned int)mainHand);
    }
    else
    {
        pvVar2 = g_clientExoApp->GetItemById((unsigned int)offHand);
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
    void *mainHand;
    void *offHand;
    GetHandItems(&mainHand, &offHand);
    CCItem *item;
    if (hand == 1)
    {
        item = g_clientExoApp->GetItemById((unsigned int)mainHand);
    }
    else
    {
        item = g_clientExoApp->GetItemById((unsigned int)offHand);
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

// From src/Game/0x006A87E0_CCCreature_GetHandWeaponArmourPenetration.cpp
// FUNCTION: 0x006A87E0
float CCCreature::GetHandWeaponArmourPenetration(void *target, int hand)
{
    float result = 0.0f;
    void *offHand;
    void *mainHand;
    GetHandItems(&mainHand, &offHand);
    CCItem *item;
    if (hand == 1)
    {
        item = g_clientExoApp->GetItemById((unsigned int)mainHand);
    }
    else
    {
        item = g_clientExoApp->GetItemById((unsigned int)offHand);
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

// From src/Game/0x006A8860_CCCreature_CanPerformPlaceableAction.cpp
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
            enabled = ((ItemLocation *)inventory.Get())->FindByTag(placeable->keyName) != 0;
        }
    }
    placeable->RefreshActionLabels(enabled);
    return enabled;
}

// From src/Game/0x006A88F0_CCCreature_ForScript_ScaleEquippedItems.cpp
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

// From src/Game/0x006A8A40_CCCreature_RemoveAbility.cpp
// FUNCTION: 0x006A8A40
void CCCreature::RemoveAbility(int abilityId, ECBase::ECString *tag, unsigned char flag)
{
    int mode = flag ? 2 : 3;
    stats.Get()->RemoveAbility(abilityId, 4, tag, mode);
}

// From src/Game/0x006A8A70_CCCreature_AddAbility.cpp
// FUNCTION: 0x006A8A70
void CCCreature::AddAbility(int abilityId, void *sourceObject)
{
    int v = ((SmartData::Attribute<int> *)((char *)sourceObject + 4))->Get();
    stats.Get()->AddAbility(abilityId, 4, v);
}

// From src/Game/0x006A8AA0_CCCreature_GetAppearanceHasTurnAttacks.cpp
// FUNCTION: 0x006A8AA0
unsigned char CCCreature::GetAppearanceHasTurnAttacks()
{
    unsigned int key = appearance->appearanceType;
    void *p = g_appearanceCache.GetEntry(key);
    return static_cast<AppearanceCache::AppearanceEntry *>(p)->flag98.v;
}

// From src/Game/0x006A8AC0_CCCreature_RestoreState.cpp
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

// From src/Game/0x006A8C10_CCCreature_JoinPartyInventory.cpp
// FUNCTION: 0x006A8C10
void CCCreature::JoinPartyInventory(Inventory *partyInventory)
{
    Inventory *cur = inventory.Get();
    if (cur != partyInventory)
    {
        struct FlagGuard
        {
            unsigned int saved;
            __forceinline FlagGuard()
            {
                saved = g_inventoryFlags;
                g_inventoryFlags |= 2;
            }
            __forceinline ~FlagGuard()
            {
                g_inventoryFlags = saved;
            }
        } guard;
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

// From src/Game/0x006A8D60_CCCreature_IsStillPerceived.cpp
// FUNCTION: 0x006A8D60
int CCCreature::IsStillPerceived(unsigned int id, int flag, bool, CCArea *area, CRoom *room, const Math::Vector4f *,
                                 unsigned char *stealthed)
{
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

    __declspec(align(16)) Math::Vector4f mine;
    __declspec(align(16)) Math::Vector4f theirs;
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

// From src/Game/0x006A8EE0_CCCreature_MeleeRingSpot.cpp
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
        result = meleeRings.ClaimNearest(out, attackerId, (void *)area, &creature->position, creature->PersonalSpace(),
                                         offset, claim);
        if (lifted)
        {
            creature->PlaceObstacle();
        }
    }
    return result;
}

// From src/Game/0x006A8FA0_CCCreature_ForScript_SwitchWeaponSet.cpp
// FUNCTION: 0x006A8FA0
void CCCreature::ForScript_SwitchWeaponSet(unsigned int index)
{
    Equipment *eq = *equipment.GetValueAddress();
    if (index == 0xffffffff)
    {
        index = (unsigned int)(eq->GetActiveWeaponSet() + 1) % (unsigned int)eq->GetSetCount();
    }
    unsigned int total = eq->GetSetCount();
    if (index < total)
    {
        eq->SwitchToSet(index);
        SetModelRoom();
    }
}

// From src/Game/0x006A9000_CCCreature_GetDefaultEffectFlags.cpp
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

// From src/Game/0x006A9030_CCCreature_EnsurePartyTactics.cpp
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

// From src/Game/0x006A90D0_CCCreature_HasLootableItems.cpp
// FUNCTION: 0x006A90D0
bool CCCreature::HasLootableItems()
{
    int n = inventory.Get()->money.Get()->total.Get();
    if (n > 0)
        return true;
    // 0x0069FA00 is named ItemRepository::CountItemsIf upstream but is called
    // with ecx = the Equipment and the Inventory (both ItemLocations): no class
    // between ItemLocation and ItemRepository holds it in the headers yet.
    if (reinterpret_cast<ItemRepository *>(equipment.Get())->CountItemsIf(&CCItem::IsDroppableByte) > 0)
        return true;
    int c = reinterpret_cast<ItemRepository *>(inventory.Get())->CountItemsIf(&CCItem::IsDroppableByte);
    if (c > 0)
        return true;
    return false;
}

// From src/Game/0x006A9140_CCCreature_GetDeathblowAttackAnimationId.cpp
// FUNCTION: 0x006A9140
int CCCreature::GetDeathblowAttackAnimationId()
{
    int iVar1 = 0;
    CombatTreeSetRecord record = combatData->GetCombatTreeSetRecord();
    int v = record.weaponSet;
    if (v == CCCombatData::s_weaponSetWS.styleId || v == CCCombatData::s_weaponSetOW.styleId)
    {
        iVar1 = 0x150;
    }
    else if (v == CCCombatData::s_weaponSetTW.styleId)
    {
        iVar1 = 0x151;
    }
    else if (v == CCCombatData::s_weaponSetDW.styleId)
    {
        iVar1 = 0x152;
    }
    return iVar1;
}

// From src/AI/0x006A91C0_Pathfinding_Path_GetPointCount.cpp
// FUNCTION: 0x006A91C0
int Pathfinding::Path::GetPointCount()
{
    Vector3 *f = waypoints.RawFirst();
    if (f == 0)
        return 0;
    return (int)(waypoints.RawLast() - f);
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
        CResRef resref(static_cast<const ECBase::ECString &>(s_bodyBagTemplateResRef));
        CCPlaceable *obj;
        if (bodyBagId == none)
        {
            obj = static_cast<CCPlaceable *>(area->CreateObject(10, resref, &position));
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
            obj->SetOrientation(&orientation.v);
            obj->UpdateRoom();
            obj->SetIsBodyBag(1);
            obj->ForScript_SetPlot(1);
            obj->SetObjectInteractive(1);
            obj->ForScript_SetLocName(*nameAttribute.GetValueAddress());
        }
    }
}

// From src/Game/0x006A9390_CCCreature_ForScript_InteractWithObject.cpp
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

// From src/Game/0x006A93F0_CCCreature_HandleEmptiedBodyBag.cpp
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

// From src/Game/0x006A9430_CCCreature_StopMovement.cpp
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

// From src/Game/0x006A9460_CCCreature_RemoveVisualEffects.cpp
// FUNCTION: 0x006A9460
void CCCreature::RemoveVisualEffects()
{
    SetSelectionVfx(0, 0);
    CCObject::RemoveVisualEffects();
}

// From src/Game/0x006A9480_CCCreature_UpdateMapIconPosition.cpp
// FUNCTION: 0x006A9480
void *CCCreature::UpdateMapIconPosition(float dt)
{
    if (dt >= 0.0f)
    {
        Math::Vector4f pos;
        pos.x = position.x;
        pos.y = position.y;
        pos.z = 0.0f;
        Math::Vector4f diff;
        *(__m128 *)&diff = _mm_sub_ps(*(__m128 *)&mapIconPosition, *(__m128 *)&pos);
        float zero = 0.0f;
        float dist = sqrtf(diff.x * diff.x + diff.y * diff.y + zero * zero);
        if (dist > 10.0f)
        {
            *(__m128 *)&mapIconPosition = *(__m128 *)&pos;
            return &mapIconPosition;
        }
        float speed = 10.0f;
        if (!g_clientExoApp->pausedFlag.Get())
        {
            speed = (dist / 10.0f) * 5.0f + 5.0f;
        }
        float t2 = ((((((speed * dt) / dist) > 0.0f) ? ((speed * dt) / dist) : 0.0f) < 1.0f)
                        ? ((((speed * dt) / dist) > 0.0f) ? ((speed * dt) / dist) : 0.0f)
                        : 1.0f);
        float *r = Vector3::Lerp((float *)&diff, (float *)&mapIconPosition, (float *)&pos, t2);
        *(__m128 *)&mapIconPosition = *(__m128 *)r;
        return &mapIconPosition;
    }
    _ReadWriteBarrier();
    return &position;
}

// FUNCTION: 0x006A95D0
int MovementController::GetPathPointCount()
{
    ECBase::ECDynArray<Pathfinding::Waypoint> *w = &path->path->waypoints;
    if (w->RawFirst() == 0)
    {
        return 0;
    }
    return ((int)w->RawLast() - (int)w->RawFirst()) / 12;
}

// FUNCTION: 0x006A9600
int CCItem::GetReservationCount()
{
    unsigned int *p = reservations.RawFirst();
    if (p == 0)
        return 0;
    return (int)(reservations.RawLast() - p);
}

// From src/Game/0x006A9640_SubActionProgress_SubActionProgress.cpp
// FUNCTION: 0x006A9640
SubActionProgress::SubActionProgress() : progress(0.0f)
{
    interrupted = 0;
    subActionType = 0;
    ((ClampedUnitFloat *)this)->SetValue(0.0f);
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
    RegisterMember(this, L"AbilityID", &a58);
    RegisterMember(this, L"RemainingPercent", &a68);
    RegisterMember(this, L"RemainingTime", &a78);
    RegisterMember(this, L"IsConsideredHostile", &a88);
}

// From src/GUI/0x006A9C60_EffectGUIInfo_EffectGUIInfo.cpp
// FUNCTION: 0x006A9C60
EffectGUIInfo::~EffectGUIInfo()
{
}

// From src/Online/0x006A9D20_ClassRank_ClassRank.cpp
// FUNCTION: 0x006A9D20
ClassRank::ClassRank() : classId(0u), rank(0u)
{
    AddNamedMember(L"ClassID", &classId);
    AddNamedMember(L"Rank", &rank);
}

// From src/Online/0x006A9EA0_ClassRank_ClassRank.cpp
// FUNCTION: 0x006A9EA0 ClassRank::~ClassRank
// From src/GUI/0x006A9F10_PortraitProperties_PortraitProperties.cpp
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

// From src/GUI/0x006AA050_PortraitProperties_PortraitProperties.cpp
// FUNCTION: 0x006AA050 PortraitProperties::~PortraitProperties
// From src/Game/0x006AA0B0_CCCreature_RegisterHandler_AcquireItemMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<CCCreature, AcquireItemMessage, &CCCreature::HandleMessage>
    AcquireItemMessageHandler;

template <> inline AcquireItemMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCCreature::HandleMessage_AcquireItemMessage);
}

// FUNCTION: 0x006AA0B0
void CCCreature::RegisterHandler_AcquireItemMessage()
{
    AcquireItemMessageHandler *h = (AcquireItemMessageHandler *)::operator new(0x10);
    if (h != 0)
    {
        new (h) AcquireItemMessageHandler();
    }
    else
    {
        h = 0;
    }
    if ((AcquireItemMessage::GetType::s_guard & 1) == 0)
    {
        AcquireItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AcquireItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &AcquireItemMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<CCCreature, AcquireAllItemsMessage, &CCCreature::HandleMessage>
    AcquireAllItemsMessageHandler;

template <> inline AcquireAllItemsMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCCreature::HandleMessage_AcquireAllItemsMessage);
}

// FUNCTION: 0x006AA130
void CCCreature::RegisterHandler_AcquireAllItemsMessage()
{
    AcquireAllItemsMessageHandler *handler = new AcquireAllItemsMessageHandler();
    if ((AcquireAllItemsMessage::GetType::s_guard & 1) == 0)
    {
        AcquireAllItemsMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AcquireAllItemsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(StaticClassInfo(), &AcquireAllItemsMessage::s_classInfo,
                                                        handler);
}

typedef Messages::Private::MemberFunctionMessageHandler<CCCreature, DropItemMessage, &CCCreature::HandleMessage>
    DropItemMessageHandler;

template <> inline DropItemMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCCreature::HandleMessage_DropItemMessage);
}

// FUNCTION: 0x006AA1B0
void CCCreature::RegisterHandler_DropItemMessage()
{
    DropItemMessageHandler *handler = new DropItemMessageHandler();
    if ((DropItemMessage::GetType::s_guard & 1) == 0)
    {
        DropItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DropItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(StaticClassInfo(), &DropItemMessage::s_classInfo, handler);
}

typedef Messages::Private::MemberFunctionMessageHandler<CCCreature, DisplayFloatyMessage, &CCCreature::HandleMessage>
    DisplayFloatyMessageHandler;

template <> inline DisplayFloatyMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCCreature::HandleMessage_DisplayFloatyMessage);
}

// FUNCTION: 0x006AA230
void CCCreature::RegisterHandler_DisplayFloatyMessage()
{
    DisplayFloatyMessageHandler *handler = new DisplayFloatyMessageHandler();
    if ((DisplayFloatyMessage::GetType::s_guard & 1) == 0)
    {
        DisplayFloatyMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DisplayFloatyMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(StaticClassInfo(), &DisplayFloatyMessage::s_classInfo, handler);
}

// From src/Game/0x006AA2B0_CCCreature_RegisterHandler_SetQuickslotMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<CCCreature, SetQuickslotMessage, &CCCreature::HandleMessage>
    QuickslotHandler;

template <> inline QuickslotHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCCreature::HandleMessage_SetQuickslotMessage);
}

// FUNCTION: 0x006AA2B0
void CCCreature::RegisterHandler_SetQuickslotMessage()
{
    QuickslotHandler *h = (QuickslotHandler *)::operator new(0x10);
    if (h != 0)
    {
        new (h) QuickslotHandler();
    }
    else
    {
        h = 0;
    }
    if ((SetQuickslotMessage::GetType::s_guard & 1) == 0)
    {
        SetQuickslotMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetQuickslotMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    MessageRegistry *reg = (MessageRegistry *)this;
    reg->Register(StaticClassInfo(), &SetQuickslotMessage::s_classInfo, h);
}

// FUNCTION: 0x006AA440
bool CCCreature::PlaceInPartyFormation(CCCreature *controlled, float *arg)
{
    if (InPartyByte())
    {
        if (!IsControlled())
        {
            unsigned int a = controlled->CGameObject_data.Get();
            unsigned int b = CGameObject_data.Get();
            int slot = GetParty()->GetFollowerSlot(b, a);
            unsigned int c = controlled->CGameObject_data.Get();
            PartyFollow::SlotLocation(c, &controlled->position.x, &controlled->orientation.x, slot, this, GetArea(),
                                      arg, 1);
            return true;
        }
    }
    return false;
}

// From src/Game/0x006AA4D0_CCCreature_UpdateSoundEmitters.cpp
// FUNCTION: 0x006AA4D0
void CCCreature::UpdateSoundEmitters(float elapsed)
{
    float local_b4;
    __declspec(align(16)) Math::Vector4f local;
    __declspec(align(16)) Math::Vector4f buf;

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
            if (static_cast<SEffectsHolder *>(this)->GetAnimation() != 0)
            {
                *(__m128 *)&local = *(__m128 *)((AnimBaseWield *)static_cast<SEffectsHolder *>(this)->GetAnimation())
                                         ->GetPosition(&buf.x);
                CCArea *area = GetArea();
                if (area != 0)
                {
                    UpdateSurfaceRow(g_clientExoApp, area, local, surfaceSoundRow);
                    UpdateVegetationSound(&local.x);
                }
            }
        }
    }

    local_b4 = 0.9f;
    if (appearance != 0)
    {
        local_b4 = (float)(GetHeight(false) * 0.5);
    }
    local.z = (volatile float &)local.z + local_b4;
    soundEmitter.SetPosition(local);

    __declspec(align(16)) Math::Vector4f local2;
    local2.x = local.x;
    local2.y = local.y;
    local2.z = local.z;
    AnimBaseWield *wield = (AnimBaseWield *)static_cast<SEffectsHolder *>(this)->GetAnimation();
    if (wield != 0 && (wield->flags & 2) != 0)
    {
        Graphics::IBaseObject *w = wield->GetWeapon(3);
        if (w != 0)
        {
            Math::Vector4f *pw = new (&buf) Math::Vector4f(w->GetPlace());
            local2.NormalizedW(&pw->x);
        }
    }
    soundEmitter2.SetPosition(local2);

    local_b4 = updateTimer - elapsed;
    updateTimer = local_b4;
    if (local_b4 < 0.0f)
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

// From src/Game/0x006AA7E0_CCCreature_Play.cpp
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

// From src/Game/0x006AA890_CCCreature_SetVisible.cpp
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

// From src/Game/0x006AA8F0_CCCreature_FadeOutFinishedAnimation.cpp
// FUNCTION: 0x006AA8F0
bool CCCreature::FadeOutFinishedAnimation(void *event)
{
    if (((AnimationEvent *)event)->GetAnimationId() == 0x6d)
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

// From src/Game/0x006AA940_CCCreature_PlayMovementSoundInstance.cpp
// FUNCTION: 0x006AA940
inline __declspec(noinline) bool CCCreature::PlayMovementSoundInstance(SoundEventInstance *inst, void *name, void **out)
{
    if (inst == 0)
        return false;
    inst->occludable = 1;
    if (IsControlled())
        inst->occludable = 0;
    bool stopped = inst->Stop(0);
    ECBase::ECString path;
    if (!stopped || !inst->GetEventPath(&path) || (path != (ECBase::ECString *)name))
        stopped = inst->Resolve(*static_cast<const ECBase::ECString *>(name), false, false, 0);
    if (stopped)
    {
        {
            inst->SetParameter(&const_cast<ECBase::ECString &>(static_cast<const ECBase::ECString &>(L"walk/run")),
                               walkRunBlend, false);
        }
        if (inst->Start(0, true))
        {
            *out = inst->GetEvent();
            return true;
        }
    }
    return false;
}

// From src/Game/0x006AAAA0_CCCreature_BuildFootDownSoundKey.cpp
// FUNCTION: 0x006AAAA0
bool CCCreature::BuildFootDownSoundKey(void *event, void *key)
{
    if (!Audio::ShouldPlayMovementSound(this) ||
        (IsControlled() && appearance->GetAppearanceType() == 0xc && walkRunBlend > 0.0f))
    {
        return false;
    }
    int st = movementController.state;
    soundMovementState = (unsigned char)st;
    int found = 0;
    wchar_t *text = (wchar_t *)static_cast<AnimEvent *>(event)->value;
    ECBase::ECString s(text);
    if (s.Find(L"|Scuff", 0) != -1)
        found = 1;
    int *k = (int *)key;
    k[0] = 5;
    unsigned int row = GetSurfaceSoundRow();
    k[1] = row;
    char *materialEnd = (char *)this + field950;
    k[2] = materialEnd - (char *)this;
    k[3] = found;
    return true;
}

// From src/Game/0x006AABB0_CCCreature_OnDeathblowAttackEvent.cpp
// FUNCTION: 0x006AABB0
bool CCCreature::OnDeathblowAttackEvent(void *event)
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

// From src/Game/0x006AAC00_CCCreature_OnEquipAnimationEvent.cpp
// FUNCTION: 0x006AAC00
bool CCCreature::OnEquipAnimationEvent(void *event)
{
    HandleEquipAnimationEvent(*(unsigned int *)event);
    return true;
}

// From src/Game/0x006AAC20_CCCreature_OnDecapitateEvent.cpp
// FUNCTION: 0x006AAC20
bool CCCreature::OnDecapitateEvent(void *event)
{
    appearance->decapitated = 1;
    CAppearance *ap = appearance;
    AnimBase *model = GetAnimation();
    CAppearance::UpdateHeadPartVisibility(ap, model);
    return true;
}

// From src/Game/0x006AAC50_CCCreature_UpdateSelectionRing.cpp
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
    volatile int value = zero;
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

// From src/Game/0x006AAE00_CCCreature_SetCursorTargeted.cpp
// FUNCTION: 0x006AAE00
void CCCreature::SetCursorTargeted(bool targeted)
{
    cursorTargeted = targeted;
    UpdateSelectionRing(0);
}

// From src/Game/0x006AAE20_CCCreature_PlayMissEvadeReaction.cpp
// FUNCTION: 0x006AAE20
bool CCCreature::PlayMissEvadeReaction(void *event, void *handRecord)
{
    CCCreature *self = this;
    if (event == 0 || handRecord == 0 || *(int *)handRecord == 0)
        return false;
    if (*(int *)handRecord == 3)
    {
        CCCreature *c = g_clientExoApp->GetCreatureById(((unsigned int *)handRecord)[1]);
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
                    int mainType = *(int *)c->GetMainHandAttackRecord();
                    int offType = *(int *)c->GetOffHandAttackRecord();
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
                __declspec(align(16)) Math::Vector4f d;
                *(__m128 *)&d = _mm_sub_ps(position.v, c->position.v);
                __declspec(align(16)) Math::Vector4f n;
                Vector3::Normalized((Vector3 *)&n, (Vector3 *)&d);
                float angle = Vector3::AngleBetween((const Vector3 *)&c->orientation, (const Vector3 *)&n);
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
void CCCreature::OnAttackImpactReactionEvent(void *event)
{
    bool useMain = true;
    if (event != 0)
    {
        ECBase::ECString name(static_cast<AnimEvent *>(event)->value);
        if (name.Find(L"Left", 0) != -1)
            useMain = false;
    }
    void *handRecord;
    if (useMain)
        handRecord = GetMainHandAttackRecord();
    else
        handRecord = GetOffHandAttackRecord();
    PlayMissEvadeReaction(event, handRecord);
}

// From src/Game/0x006AB100_CCCreature_HasLootableBodyBag.cpp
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
        _ReadWriteBarrier();
        return false;
    }
    if (!bag->GetAction(0))
    {
        _ReadWriteBarrier();
        return false;
    }
    if (!HasLootableItems())
    {
        ItemLocation *inventory = bag->inventory.Get();
        if (inventory->ItemLocation::GetItemCount() == 0)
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
        ECBase::ECDynArray<Math::VectorUA4f> *arr = static_cast<ECBase::ECDynArray<Math::VectorUA4f> *>(
            static_cast<Graphics::MaterialObjectInstance *>(node->GetMaterialInstance())
                ->GetVector4ArrayParameter(&s_tattooParametersParamName));
        if (arr != 0 && arr->RawFirst() != 0)
        {
            int n = ((char *)arr->RawLast() - (char *)arr->RawFirst()) >> 4;
            if ((unsigned)n > 1)
            {
                static_cast<Math::VectorUA4f *>(arr->At(1))->Math::VectorUA4f::VectorUA4f(&tintBlock->Colour(3));
            }
            if ((unsigned)n > 2)
            {
                static_cast<Math::VectorUA4f *>(arr->At(2))->Math::VectorUA4f::VectorUA4f(&tintBlock->Colour(4));
            }
            if ((unsigned)n > 3)
            {
                static_cast<Math::VectorUA4f *>(arr->At(3))->Math::VectorUA4f::VectorUA4f(&tintBlock->Colour(5));
            }
            if ((unsigned)n > 4)
            {
                static_cast<Math::VectorUA4f *>(arr->At(4))->Math::VectorUA4f::VectorUA4f(&tintBlock->Colour(2));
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
            VectorUA4fAt(dst, 0)->w = w;
        }
        if (n > 1)
        {
            float w = tintBlock->Colour(1).w;
            VectorUA4fAt(dst, 1)->w = w;
        }
        if (n > 8)
        {
            Math::VectorUA4f &target = *VectorUA4fAt(dst, 8);
            target.Math::VectorUA4f::VectorUA4f(&tintBlock->Colour(2));
        }
        if (n > 9)
        {
            Math::VectorUA4f &target = *VectorUA4fAt(dst, 9);
            target.Math::VectorUA4f::VectorUA4f(&tintBlock->Colour(6));
        }
    }
}

// From src/Game/0x006AB380_CCCreature_HandleMessage_SwitchWeaponSetMessage.cpp
// FUNCTION: 0x006AB380
bool CCCreature::HandleMessage_SwitchWeaponSetMessage(void *message)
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
bool CCCreature::HandleMessage_SwitchWeaponSetNowMessage(int unused)
{
    SwitchWeaponSetMessage msg;
    return HandleMessage_SwitchWeaponSetMessage(&msg);
}

// From src/Game/0x006AB440_CCCreature_GetOrCreateSubActionProgress.cpp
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
        if (7 < props->size() && CreaturePropAt(props, 7) != 0)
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
        if (7 < props->size() && CreaturePropAt(props, 7) != 0)
            value = (*props->GetProperty(ScriptConst::PROPERTY_DEPLETABLE_HEALTH))->GetTotal();
        else
            value = 0.0f;
        return (int)value;
    }
    return 0;
}

// From src/Game/0x006AB5B0_CCCreature_SetMaxHealth.cpp
// FUNCTION: 0x006AB5B0
void CCCreature::SetMaxHealth(int value)
{
    if (stats.Get() != 0)
    {
        float fv = (float)value;
        CreatureProperties *props = &(*stats.GetValueAddress())->properties;
        if (props->size() > 7 && CreaturePropAt(props, 7) != 0)
        {
            CreatureProperty **pp = props->GetProperty(ScriptConst::PROPERTY_DEPLETABLE_HEALTH);
            CreatureProperty *o = *pp;
            o->SetCurrent(fv);
        }
        props->dirty = 1;
    }
}

// From src/Game/0x006AB620_CCCreature_UpdateThreatTable.cpp
// FUNCTION: 0x006AB620
void CCCreature::UpdateThreatTable()
{
    if (combatData->combatState != 0)
    {
        float factor = CreatureProperties_GetFloat(&stats.Get()->properties, 0x28);
        float t = (float)((float)(unsigned int)objectTimer->deltaMilliseconds * 0.0010000000474974513);
        float amount = t * factor;
        combatData->threatTable.UpdateAndSort(amount, (const Vec4 *)&position);
    }
}

// From src/Game/0x006AB6E0_CCCreature_UpdateIdleTwitch.cpp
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
        if (!GetParty()->FindMemberWithinRange2D(&position.x, 2500.0f, &memberId))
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
            QueueNewCommand(ScriptConst::COMMAND_TYPE_PLAY_ANIMATION, (int)commandData, 0, 0, 0, 0, 0);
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
            QueueNewCommand(ScriptConst::COMMAND_TYPE_PLAY_ANIMATION, (int)twitch, 0, 0, 0, 0, 0);

            LookAt *look = GetLookAt();
            if (look)
                look->Disable();
        }
    }
    ResetTwitchCountdown(0);
}

// From src/Game/0x006AB900_CCCreature_ResetPooledCreature.cpp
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

// From src/Game/0x006ABA40_CCCreature_EnterCombat.cpp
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
                QueueNewCommand(0x27, (int)arr, 0, 0, 0, 0, 0);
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
            QueueNewCommand(ScriptConst::COMMAND_TYPE_PLAY_ANIMATION, (int)arr, 1, 1, 0, -1, 1);
            return;
        }
    }
    SetCombatTrees(1);
}

// From src/Game/0x006ABBF0_CCCreature_LeaveCombat.cpp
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
                QueueNewCommand(0x27, (int)arr, 0, 0, 0, 0, 0);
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
            QueueNewCommand(ScriptConst::COMMAND_TYPE_PLAY_ANIMATION, (int)arr, 1, 1, 0, -1, 1);
            return;
        }
    }
    SetCombatTrees(0);
}

// From src/Game/0x006ABDC0_CCCreature_Load.cpp
// FUNCTION: 0x006ABDC0
int CCCreature::Load(CResGFF *templateReader, unsigned int *arg2, Gff4::BlockRef *saveStruct, int flag)
{
    bool savedAllowed = modelBuildAllowed;
    modelBuildAllowed = false;
    ResRef templateRes;
    int result = 0;
    loading = saveStruct->block != 0;
    int success;
    if (saveStruct->block != 0)
    {
        struct Guard
        {
            unsigned int saved;
            __forceinline Guard() : saved(g_inventoryFlags)
            {
                g_inventoryFlags |= 2;
            }
            __forceinline ~Guard()
            {
                g_inventoryFlags = saved;
            }
        } guard;
        void *defaultString = 0;
        ((CResRef *)&templateRes)
            ->CopyLowered(
                CResRef(saveStruct->GetStringById(3, *reinterpret_cast<const ECBase::ECString *>(&defaultString))));
        result = 1;
        if (LoadTemplate(&templateRes, true, 0) == 0 || LoadFromStruct(saveStruct) == 0)
            result = 0;
    }
    else if (templateReader != 0)
    {
        ((CResRef *)&templateRes)
            ->CopyLowered(reinterpret_cast<const CResRef &>(
                templateReader->ReadFieldCResRef(arg2, "TemplateResRef", &success, CResRef(""))));
        if (success == 1 && ((CResRef *)&templateRes)->IsNotEqualNoCase("") != 0)
        {
            result = LoadTemplate(&templateRes, false, 0);
            if (result != 0)
            {
                if (CResRef(*(CResRef *)&templateReader->ref68).IsNotEqual(&templateRes) != 0)
                    result = ReadFields(templateReader, arg2, 2);
            }
        }
    }
    ResRef dialogRes = templateReader->ReadFieldCResRef(arg2, "DialogResRef", &success, CResRef(""));
    CResRef &dialog = reinterpret_cast<CResRef &>(dialogRes);
    if (success != 0)
    {
        ((CResRef *)&resRef)->CopyLowered(dialog);
        dialogNotEmpty = dialog.IsNotEmpty() != 0;
    }
    modelBuildAllowed = savedAllowed;
    loading = 0;
    if (result != 0)
        OnCreated(flag);
    LoadEquipmentLayout();
    return result;
}

// From src/Game/0x006AC0A0_CCCreature_PushAside.cpp
// FUNCTION: 0x006AC0A0
bool CCCreature::PushAside(CCCreature *other, Vector3 *dir)
{
    if (other == 0)
        return false;
    if (!other->CanBePushedAside())
        return false;

    __declspec(align(16)) Math::Vector4f diff, n2, target, n3;
    {
        __declspec(align(16)) Math::Vector4f n1;
        __m128 dirv = *(__m128 *)dir;
        _ReadWriteBarrier();
        *(__m128 *)&diff = _mm_sub_ps(other->position.v, dirv);
        Vector3::Normalized((Vector3 *)&n1, (Vector3 *)&diff);
        *(__m128 *)&diff = _mm_sub_ps(other->position.v, position.v);
        Vector3::Normalized((Vector3 *)&n2, (Vector3 *)&diff);
        *(__m128 *)&n2 = _mm_add_ps(*(__m128 *)&n1, *(__m128 *)&n2);
    }
    double ps1 = PersonalSpace();
    float radius = (float)(other->PersonalSpace() + ps1);
    Vector3 *nn = Vector3::Normalized((Vector3 *)&n3, (Vector3 *)&n2);
    __declspec(align(16)) Math::Vector4f prod;
    prod.x = nn->x * radius;
    prod.y = nn->y * radius;
    prod.z = nn->z * radius;
    diff.x = 0.0f;
    diff.y = 0.0f;
    diff.z = 0.0f;
    *(__m128 *)&target = _mm_add_ps(*(__m128 *)&prod, *(__m128 *)dir);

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

// From src/Game/0x006AC230_CCCreature_IsPerceivingHostiles.cpp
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

// From src/Game/0x006AC2A0_CCCreature_CreateMeleeRings.cpp
// FUNCTION: 0x006AC2A0
void CCCreature::CreateMeleeRings()
{
    static float s_meleeRingOffsetLimit = 0.5f;
    static const unsigned int s_ringTableIds[9] = {125, 126, 127, 128, 129, 130, 131, 132, 133};
    CCCreature *volatile self = this;
    unsigned int i;
    MeleeRings *rings = &meleeRings;
    rings->DestroyRings();
    unsigned int appearanceType = appearance->appearanceType;
    float lo;
    float fc = PersonalSpace();
    float f10 = 0.0f;
    float f14 = 0.0f;
    float f18 = 0.0f;
    union {
        unsigned char byte;
        bool flag;
    } b19;
    b19.byte = 0;
    g_rules->GetFloat(2, appearanceType, 0x6b668b36, &f10);
    g_rules->GetFloat(2, appearanceType, 0x126d9f8a, &f14);
    g_rules->GetFloat(2, appearanceType, 0xed58b0c9, &f18);
    g_rules->GetBool(2, appearanceType, 0x7acd13ee, &b19.byte);

    lo = -s_meleeRingOffsetLimit;
    double old = f18;
    if (lo < old)
        f18 = old;
    else
        f18 = lo;
    f18 = f18 < s_meleeRingOffsetLimit ? (lo < old ? old : lo) : s_meleeRingOffsetLimit;
    f18 = (volatile float &)f18 * 0.6000000238418579; // 0x00B0F500 CCCreature::s_bodyRadiusScale
    i = 0;

    MeleeRing *r = rings->At(0);
    r->radius = fc + 1.2000000476837158;
    r->countIndex = 0;
    r->BuildPlaces();
    r->SetDisabledArc(f10, f14);
    r->offset = f18;
    r->updateAlways = b19.flag;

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
            t->GetBoolByRowId(appearanceType, 0x7acd13ee, &b19.byte);
            r = rings->At(i + 1);
            r->radius = fc + 1.2000000476837158;
            r->countIndex = 0;
            r->BuildPlaces();
            r->SetDisabledArc(f10, f14);
            r->updateAlways = b19.flag;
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
                Vector4f centre, secondCorner, firstCorner, normalized;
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
                        place->nearOnly = !world->TriangleClear(triangleArea, &centre.x, &low, &high);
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
                    high.v = static_cast<Vector4f *>(
                                 meleeRings.At(index)->PlaceMiddle(&firstCorner, &RingElement(places, i)->lowCorner))
                                 ->v;
                    int heightArea = areaId;
                    high.z = world->GetCellHeight(heightArea, &high);
                    secondCorner.v = _mm_sub_ps(high.v, centre.v);
                    low.v = Vector3::Normalized(&geometry.normalized, &secondCorner)->v;
                    if (fabsf(Vector3::Elevation(reinterpret_cast<const Vector3 *>(&low))) > 60.0)
                        RingElement(places, i)->nearOnly = true;
                }
            }
        }
        // The triangle endpoints have gone out of use. Perception reuses both vector slots.
        typedef char PerceptionFits[sizeof(PerceivedBody) <= sizeof(RingEndpoints) ? 1 : -1];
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

// From src/Game/0x006ACA10_CCCreature_UpdateCanLevelUp.cpp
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
    if ((bool)canLevelUp.Get() != flag)
    {
        unsigned int id = CGameObject_data.Get();
        if (g_clientExoApp->GetParty()->IsInParty(id) != 0)
        {
            unsigned int id2 = CGameObject_data.Get();
            CCParty *party = g_clientExoApp->GetParty();
            party->notifications.SetLevelUp(id2, *reinterpret_cast<Alert *const *>(&flag));
        }
        else
        {
            unsigned int id2 = CGameObject_data.Get();
            CCParty *party = g_clientExoApp->GetParty();
            party->notifications.SetLevelUp(id2, 0);
        }
        canLevelUp.Set(flag);
    }
}

// From src/Game/0x006ACBC0_CCCreature_CanLevelUp.cpp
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
    bool canLevel;
    if (!scratch.hasUnspentPoints && !scratch.hasUnlockableSpec)
    {
        canLevel = false;
    }
    else
    {
        canLevel = true;
    }
    return canLevel;
}

// From src/Game/0x006ACEB0_CCCreature_MeetsItemRequirement.cpp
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
        result = !(GetParty() != 0 && GetParty()->IsInPartyPool(CGameObject_data.Get())) || (total < 1e-6f) ||
                 (local <= total);
    }
    return result;
}

// Defined out of line in src/Core/ECDynArray.cpp (0x005E06A0).
template <> void *ECBase::ECDynArray<SmartData::Attribute<int> >::At(unsigned int);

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
                table->GetStringByRowId(static_cast<SmartData::Attribute<int> *>(props->At(propertyIndex))->Get(),
                                        0x75784cde, &script);
                unsigned int id = CGameObject_data.Get();
                CScriptEvent *ev = new CScriptEvent();
                ev->type = ScriptConst::EVENT_TYPE_ITEM_ONTEST_USABLE;
                ev->creator = id;
                ev->SetObject(0, obj->CGameObject_data.Get());
                ev->SetObject(1, id);
                ev->SetInteger(0, static_cast<SmartData::Attribute<int> *>(props->At(propertyIndex))->Get());
                DeliverNamedEvent(this, ev, script.c_str());
                return itemConditionResult == 1;
            }
        }
    }
    return false;
}

// From src/Game/0x006AD130_CCCreature_ForScript_Engine_SetImmortal.cpp
// FUNCTION: 0x006AD130
void CCCreature::ForScript_Engine_SetImmortal(int value)
{
    immortal = value;
    float f = value ? 1.0f : 0.0f;
    CreatureProperties *props = &stats.Get()->properties;
    if (props->size() > 7)
    {
        if (CreaturePropAt(props, 7) != 0)
        {
            CreatureProperty **h = props->GetProperty(ScriptConst::PROPERTY_DEPLETABLE_HEALTH);
            (*h)->SetMinimumCurrent(f);
        }
    }
    props->dirty = 1;
}

// From src/Game/0x006AD1A0_CCCreature_ForScript_SetPlot.cpp
// FUNCTION: 0x006AD1A0
void CCCreature::ForScript_SetPlot(unsigned char p)
{
    plot = p;
    int value = p;
    CreatureProperties *props = &stats.Get()->properties;
    if (props->size() > 7)
    {
        if (CreaturePropAt(props, 7) != 0)
        {
            CreatureProperty **h = props->GetProperty(ScriptConst::PROPERTY_DEPLETABLE_HEALTH);
            (*h)->SetRegenerationParameter(2, value);
        }
    }
}

// From src/Game/0x006AD200_CCCreature_CanGlow.cpp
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
        if (EffectGuiAt(list, i)->a58.Get() == id)
            return EffectGuiAt(list, i);
    }
    return 0;
}

// From src/Resources/0x006AD530_Gff4_BlockRef_GetUInt16.cpp
// FUNCTION: 0x006AD400 ECBase::ECList<Command *>::GetPrev

// FUNCTION: 0x006AD480 DefaultSet<int>::Begin
template const int &DefaultSet<int>::Begin(Iterator &);

// FUNCTION: 0x006AD4D0 DefaultSet<unsigned int>::Next
template const unsigned int &DefaultSet<unsigned int>::Next(Iterator &);

// FUNCTION: 0x006AD530
unsigned short Gff4::BlockRef::GetUInt16(int fieldId, short *defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        return block->ReadUInt16Checked(blockOffset + GetFieldOffset(field),
                                        Gff4::TypeWord(static_cast<int>(field->typeWord)));
    }
    return *defaultValue;
}

// From
// src/Game/0x006AD5F0_CCCreature_RegisterHandler_SwitchWeaponSetMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<CCCreature, SwitchWeaponSetMessage, &CCCreature::HandleMessage>
    SwitchWeaponSetHandler;

template <> inline SwitchWeaponSetHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCCreature::HandleMessage_SwitchWeaponSetMessage);
}

// FUNCTION: 0x006AD5F0
void CCCreature::RegisterHandler_SwitchWeaponSetMessage()
{
    SwitchWeaponSetHandler *h;
    void *mem = ::operator new(0x10);
    if (mem != 0)
    {
        h = new (mem) SwitchWeaponSetHandler();
    }
    else
    {
        h = 0;
    }
    if ((SwitchWeaponSetMessage::GetType::s_guard & 1) == 0)
    {
        SwitchWeaponSetMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SwitchWeaponSetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &SwitchWeaponSetMessage::s_classInfo, h);
}

// From
// src/Game/0x006AD670_CCCreature_RegisterHandler_SwitchWeaponSetNowMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<CCCreature, SwitchWeaponSetNowMessage,
                                                        &CCCreature::HandleMessage>
    SwitchWeaponSetNowHandler;

template <> inline SwitchWeaponSetNowHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCCreature::HandleMessage_SwitchWeaponSetNowMessage);
}

// FUNCTION: 0x006AD670
void CCCreature::RegisterHandler_SwitchWeaponSetNowMessage()
{
    SwitchWeaponSetNowHandler *h = (SwitchWeaponSetNowHandler *)::operator new(0x10);
    if (h != 0)
    {
        new (h) SwitchWeaponSetNowHandler();
    }
    else
    {
        h = 0;
    }
    if ((SwitchWeaponSetNowMessage::GetType::s_guard & 1) == 0)
    {
        SwitchWeaponSetNowMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SwitchWeaponSetNowMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    MessageRegistry *reg = (MessageRegistry *)this;
    reg->Register(StaticClassInfo(), &SwitchWeaponSetNowMessage::s_classInfo, h);
}

// From src/Game/0x006AD8F0_CCCreature_UpdateMovementSoundState.cpp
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

// From src/Game/0x006AD9A0_CCCreature_GetMoveToLocationTarget.cpp
// FUNCTION: 0x006AD9A0
bool CCCreature::GetMoveToLocationTarget(Math::Vector4f *targetOut)
{
    ECStack<Command *> *st = static_cast<ECStack<Command *> *>(static_cast<ECBase::ECList<Command *> *>(&commandQueue));
    Command *cmd;
    if (!commandQueue.empty())
    {
        ECStack<Command *>::Cursor pr;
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

// From src/Game/0x006ADA50_CCCreature_ApplySavedPortraitSettings.cpp
// FUNCTION: 0x006ADA50
void CCCreature::ApplySavedPortraitSettings()
{
    volatile int pad0;
    volatile int pad1;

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
                    *(int *)&v = 0;
                    v = local.GetFloat(0x3FCC, v);
                    (*portraitProperties.GetValueAddress())->f58 = v;
                }
            }
            if (local.HasField(0x3FCD))
            {
                if (!local.IsFieldUnset(0x3FCD))
                {
                    *(int *)&v = 0;
                    v = local.GetFloat(0x3FCD, v);
                    (*portraitProperties.GetValueAddress())->f5c = v;
                }
            }
            if (local.HasField(0x3FD0))
            {
                if (!local.IsFieldUnset(0x3FD0))
                {
                    *(int *)&v = 0;
                    v = local.GetFloat(0x3FD0, v);
                    (*portraitProperties.GetValueAddress())->f60 = v;
                }
            }
            if (local.HasField(0x3FD1))
            {
                if (!local.IsFieldUnset(0x3FD1))
                {
                    *(int *)&v = 0;
                    v = local.GetFloat(0x3FD1, v);
                    (*portraitProperties.GetValueAddress())->f64 = v;
                }
            }
            if (local.HasField(0x3FD2))
            {
                if (!local.IsFieldUnset(0x3FD2))
                {
                    *(int *)&v = 0;
                    v = local.GetFloat(0x3FD2, v);
                    (*portraitProperties.GetValueAddress())->f68 = v;
                }
            }
            if (local.HasField(0x3FCE))
            {
                if (!local.IsFieldUnset(0x3FCE))
                {
                    *(int *)&v = 0;
                    v = local.GetFloat(0x3FCE, v);
                    (*portraitProperties.GetValueAddress())->portraitTint.Set(v);
                }
            }
            if (local.HasField(0x3FCF))
            {
                if (!local.IsFieldUnset(0x3FCF))
                {
                    *(int *)&v = 0;
                    v = local.GetFloat(0x3FCF, v);
                    (*portraitProperties.GetValueAddress())->expressionTime = v;
                }
            }
        }
    }
}

// From src/Game/0x006ADCF0_CCCreature_SteerDrive.cpp
// FUNCTION: 0x006ADCF0
void CCCreature::SteerDrive(float heading, float a, float b, unsigned int flag)
{
    float d = Angle::Wrap(Vector3::ToAngle(*(Vector3 *)&orientation), 0.0f, 360.0f) - heading;
    if (fabsf(d) > 90.0f)
    {
        g_clientExoApp->GetParty()->FlipFormationSide();
    }
    CurrentActionQueue *p = currentActionQueue;
    int *node = (int *)p->command;
    if (node != 0 && ((char *)node)[2] == '!')
    {
        Core::ListQueue<SubAction *> *list = &p->subActions;
        ECBase::ECList<SubAction *>::Cursor pr;
        int *cur = *(int **)list->GetFirst(&pr);
        CDataArrays *arr;
        if (pr.second != true)
            return;
        for (;;)
        {
            if (cur != 0 && *cur == 0x10)
            {
                arr = (CDataArrays *)cur[7];
                if (arr != 0)
                    break;
            }
            cur = *(int **)list->GetNext_0xC(&pr);
            if (pr.second != true)
                return;
        }
        arr->SetFloat(0, heading);
        arr->SetFloat(1, a);
        arr->SetFloat(2, b);
        arr->SetFlag(1, static_cast<unsigned char>(flag));
        arr->SetFlag(2, 1);
        return;
    }
    union {
        int i;
        bool b;
    } flagVal;
    flagVal.i = flag;
    QueueDriveCommand(heading, a, b, flagVal.b);
}

// From src/Game/0x006ADE40_CCCreature_TurnToAngle.cpp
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

// From src/Game/0x006ADF70_CCCreature_MoveToLocation.cpp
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

// From src/Game/0x006AE0A0_CCCreature_SetCombatState.cpp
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

// From src/Game/0x006AE100_CCCreature_UpdateTriggerSet.cpp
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

// From src/Game/0x006AE2B0_CCCreature_IsInsideTriggerOrAOE.cpp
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

// From src/Game/0x006AE360_CCItem_HasReservation.cpp
// FUNCTION: 0x006AE360
bool CCItem::HasReservation(unsigned int creatureId)
{
    return reservations.VectorContains(creatureId);
}

// From src/Game/0x006AE450_MinimizedAbilityHeaderList_IndexOf.cpp
// FUNCTION: 0x006AE450
int MinimizedAbilityHeaderList::IndexOf(AbilityHeader *entry)
{
    std::vector<AbilityHeader>::iterator it = std::find(begin(), end(), *entry);
    if (it == end())
        return -1;
    return it - begin();
}

// From src/Game/0x006AE550_CCCreature_RefreshCommandDisplayStrings.cpp
// FUNCTION: 0x006AE550
void CCCreature::RefreshCommandDisplayStrings()
{
    Command *cmd = (Command *)GetCurrentCommand();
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

// From src/Game/0x006AE780_CCCreature_UpdatePartyAreaSlot.cpp
// FUNCTION: 0x006AE780
void CCCreature::UpdatePartyAreaSlot()
{
    CCParty *party = g_clientExoApp->GetParty();
    bool inParty = g_clientExoApp->GetParty()->IsInParty(CGameObject_data.Get()) == 1;
    bool selected = inParty && party->IsSelected(CGameObject_data.Get());
    struct Locals
    {
        Math::Vector4f pos;
        Vector3 zero;
    };
    __declspec(align(16)) Locals loc;
    Math::Vector4f &pos = loc.pos;
    Vector3 &zero = loc.zero;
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
        if (Vector3::NotEquals((const Vector3 *)&areaSlotPosition, (const Vector3 *)&pos))
        {
            ReleaseAreaSlot();
            zero.x = 0.0f;
            zero.y = 0.0f;
            zero.z = 0.0f;
            ReserveAreaSlot(&pos, zero);
            goto store;
        }
        if (pooledVfxHandle != -1)
        {
            goto store;
        }
    }
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    ReserveAreaSlot(&pos, zero);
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

static inline ChunkRecord8 **ChunkPoolRecordAt(ECBase::ECDynArray<ChunkRecord8 *> &records, unsigned int i)
{
    if (i < records.InlineSize())
        return &records.CheckedAt(i);
    return &ECBase::ECDynArray<ChunkRecord8 *>::s_default;
}

// FUNCTION: 0x006AEC30
template <> void ChunkPool<ChunkRecord8>::Release(ChunkRecord8 **value)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = records.IndexOf(*value);
    if (idx == (unsigned int)-1)
        return;
    if (idx >= usedCount)
        return;
    --usedCount;
    *ChunkPoolRecordAt(records, idx) = *ChunkPoolRecordAt(records, usedCount);
    *ChunkPoolRecordAt(records, usedCount) = *value;
    *value = 0;
}

// FUNCTION: 0x006AED50 SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x006AEDD0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCreatureAttribute *> >::GetMemberName(
    ECBase::ECDynArray<CCreatureAttribute *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006AEE50 SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006AEE70 SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x006AEEA0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCreatureAttribute *> >::GetValue()
{
    CCreatureAttribute **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// FUNCTION: 0x006AEEE0 SmartData::Attribute<ECBase::ECDynArray<ClassRank *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x006AEF60
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ClassRank *> >::GetMemberName(
    ECBase::ECDynArray<ClassRank *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006AEFE0 SmartData::Attribute<ECBase::ECDynArray<ClassRank *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006AF000 SmartData::Attribute<ECBase::ECDynArray<ClassRank *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x006AF030
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ClassRank *> >::GetValue()
{
    ClassRank **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// FUNCTION: 0x006AF0A0 SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x006AF120
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<EffectGUIInfo *> >::GetMemberName(
    ECBase::ECDynArray<EffectGUIInfo *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006AF1A0 SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006AF1C0 SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x006AF1F0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo *> >::GetValue()
{
    EffectGUIInfo **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

namespace SmartData
{
template <> bool PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCreatureAttribute *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
template <> bool PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ClassRank *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
template <> bool PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
} // namespace SmartData

// FUNCTION: 0x006AF390
template <> void ChunkPool<ChunkRecord8>::ReleaseAll()
{
    unsigned int i = 0;
    if (usedCount > 0)
    {
        do
        {
            Release(ChunkPoolRecordAt(records, i));
            ++i;
        } while (i < usedCount);
    }
    usedCount = 0;
}

// 0x007572D0 CCItem::ReadFields left standalone: address library misnames
// 0x00756510 as std::vector::ReserveIfLarger.

// 0x00758340 CCItem::LoadFromStruct left standalone: address library misnames
// 0x00756510 as std::vector::ReserveIfLarger.

struct ItemInventoryFlagsGuard
{
    unsigned int saved;
    __forceinline ItemInventoryFlagsGuard(unsigned int flags) : saved(g_inventoryFlags)
    {
        g_inventoryFlags |= flags;
    }
    __forceinline ~ItemInventoryFlagsGuard()
    {
        g_inventoryFlags = saved;
    }
};

// From src/Game/0x006AF430_CCCreature_RaiseAbilityImpact.cpp
#pragma inline_depth(0)
#pragma auto_inline(off)

// FUNCTION: 0x006AF430
void CCCreature::RaiseAbilityImpact(CScriptEvent *param_1)
{
    CastRecord *rec = GetCastRecord();
    bool bVar6 = false;
    if (param_1 != 0)
    {
        int iVar3 = reinterpret_cast<AnimationEvent *>(param_1)->GetAnimationId();
        AnimBase *anim = GetAnimation();
        bVar6 = iVar3 != anim->currentAnimId;
    }
    if (rec->ability != 0 && !bVar6)
    {
        FormPackage::WaitLoadedForAbility(rec->ability);
        CScriptEvent *ev = new CScriptEvent();
        void *pvVar5 = (void *)CGameObject_data.Get();
        ev->type = ScriptConst::EVENT_TYPE_ABILITY_CAST_IMPACT;
        ev->creator = (unsigned int)pvVar5;
        ev->SetObject(0, (unsigned int)pvVar5);
        reinterpret_cast<Abilities *>(this)->SetItemObjectForAbility(ev, rec->ability, rec->itemId, 1);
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

#pragma auto_inline(on)
#pragma inline_depth()

// From src/Game/0x006AF630_CCCreature_CanEquipItemInSlot.cpp
// FUNCTION: 0x006AF630
bool CCCreature::CanEquipItemInSlot(CCItem *item, int slot, unsigned char *reason)
{
    unsigned char result;
    if (slot != 0xff)
    {
        if (((1u << slot) & item->GetEquippableSlots()) != 0)
        {
            bool bl = false;
            Equipment *eq = equipment.Get();
            CCItem *s = static_cast<CCItem *>(eq->slots.ItemIn(slot));
            if (s != 0 && s->irremovable.Get())
                bl = true;
            bool fail = false;
            if (item->IsTwoHanded())
            {
                eq = equipment.Get();
                s = static_cast<CCItem *>(eq->slots.ItemIn(1));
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

// FUNCTION: 0x006AF790
template <> inline __declspec(noinline) ChunkPool<ChunkRecord8>::~ChunkPool()
{
    ReleaseAll();
    for (unsigned int i = 0; i < chunks.size(); ++i)
    {
        ::operator delete(chunks[i]);
    }
}

// FUNCTION: 0x006AFA40
unsigned char CCCreature::RaiseProjectileLaunched(void *eventRecord)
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

// From src/Game/0x006AFB90_CCCreature_OnManaStaminaChanged.cpp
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

// From src/Game/0x006AFCF0_CCCreature_SendPerceptionAppear.cpp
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

// From src/Game/0x006AFF00_MinimizedAbilityHeaderList_Remove.cpp
// FUNCTION: 0x006AFF00
void MinimizedAbilityHeaderList::Remove(const AbilityHeader &value)
{
    erase(std::remove(begin(), end(), value), end());
}

// FUNCTION: 0x006AFFE0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006B0060 SmartData::IndexedMemberLookup<ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >::GetMemberName
// FUNCTION: 0x006B00E0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006B0100 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x006B0170
template <>
void *SmartData::ArrayMemberIteratorImpl<
    ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> > >::GetValue()
{
    return (void *)&(*container)[index];
}

// FUNCTION: 0x006B01A0
template <>
inline __declspec(noinline) bool SmartData::ArrayMemberIteratorImpl<
    ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> > >::IsValid()
{
    return index >= 0 && index < (int)container->size();
}

namespace SmartData
{
template <> bool ArrayMemberIteratorImpl<ECBase::ECDynArray<Attribute<short, NoMemberLookup> > >::IsValid()
{
    return index >= 0 && index < (int)container->size();
}
} // namespace SmartData

// From
// src/Game/0x006B0980_CCCreature_HandleMessage_ShowAbilityHeaderMessage.cpp
// FUNCTION: 0x006B0240 std::operator==<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>,std::allocator<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >

// FUNCTION: 0x006B02D0 ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::operator==

// FUNCTION: 0x006B02F0 ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::operator!=

// FUNCTION: 0x006B0980
bool CCCreature::HandleMessage_ShowAbilityHeaderMessage(AbilityMessage *msg)
{
    const ShowAbilityHeaderMessage *m = reinterpret_cast<const ShowAbilityHeaderMessage *>(msg);
    if (m->abilityType == 3)
    {
        SmartData::Attribute<short> attr(m->abilityHeaderId);
        static_cast<MinimizedAbilityHeaderList *>(
            static_cast<std::vector<AbilityHeader> *>(minimizedSkillHeaders.GetValueAddress()))
            ->Remove(attr);
    }
    else
    {
        SmartData::Attribute<short> attr(m->abilityHeaderId);
        static_cast<MinimizedAbilityHeaderList *>(
            static_cast<std::vector<AbilityHeader> *>(minimizedTalentHeaders.GetValueAddress()))
            ->Remove(attr);
    }
    return true;
}

// From
// src/Game/0x006B0E90_CCCreature_RegisterHandler_ShowAbilityHeaderMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<CCCreature, ShowAbilityHeaderMessage,
                                                        &CCCreature::HandleMessage>
    ShowAbilityHeaderHandler;

template <> inline ShowAbilityHeaderHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCCreature::HandleMessage_ShowAbilityHeaderMessage);
}

// FUNCTION: 0x006B0E90
void CCCreature::RegisterHandler_ShowAbilityHeaderMessage()
{
    ShowAbilityHeaderHandler *h = (ShowAbilityHeaderHandler *)::operator new(0x10);
    if (h != 0)
    {
        new (h) ShowAbilityHeaderHandler();
    }
    else
    {
        h = 0;
    }
    if ((ShowAbilityHeaderMessage::GetType::s_guard & 1) == 0)
    {
        ShowAbilityHeaderMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowAbilityHeaderMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(CCCreature::StaticClassInfo(), &ShowAbilityHeaderMessage::s_classInfo, h);
}

// From src/Game/0x006B0F10_CCCreatureMember9A4_CCCreatureMember9A4.cpp (the
// library's CCCreatureMember9A4 is CCCreature::SoundSetData, the member at
// +0x9A4)
// FUNCTION: 0x006B0F10
CCCreature::SoundSetData::~SoundSetData()
{
}

// Keep these VC8 calls out of line, as in the sound set's hash table constructor.
typedef CCCreature::SoundSetMap SoundSetMap;

typedef std::list<SoundSetMap::value_type> SoundSetList;

typedef SoundSetMap::_Mybase::_Myvec SoundSetBucketVector;

template __declspec(noinline) void SoundSetBucketVector::_Construct_n(SoundSetBucketVector::size_type count,
                                                                      const SoundSetBucketVector::value_type &value);

// FUNCTION: 0x006B0FB0 stdext::_Hash::_Hash
template __declspec(noinline) stdext::_Hash<
    stdext::_Hmap_traits<ECBase::ECString, Resources, CCCreature::SoundSetCompare, SoundSetMap::allocator_type,
                         false> >::_Hash(const SoundSetMap::key_compare &, const SoundSetMap::allocator_type &);

// From src/Game/0x006B11D0_CCCreature_UpdateControllerExtents.cpp
// FUNCTION: 0x006B1030 ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >

// FUNCTION: 0x006B1090 ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::operator=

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
    __declspec(align(16)) Math::Vector4f tmp;

    if (((controllerRadius != -1.0f) || (controllerHeight != -1.0f)) && (physicsController != 0) &&
        (physicsController->vf08() == 0))
    {
        pc = physicsController;
        initialRadius = pc->GetRadius();
        initialHeight = pc->GetHeight();
        __declspec(align(16)) Math::Vector4f a;
        a.x = 0.0f;
        a.y = 0.0f;
        a.z = 0.0f;
        changed = true;
        __declspec(align(16)) Math::Vector4f b;
        b.x = 0.0f;
        b.y = 0.0f;
        b.z = 0.0f;
        CCArea *area = GetArea();
        if (area != 0 && area->scene != 0)
        {
            scene = static_cast<Physics::IPhysicsScene *>(area->scene->GetPhysicsScene(0));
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
                    float *p = pc->GetDebugPosition(&tmp.x);
                    *(__m128 *)&a = *(__m128 *)p;
                    *(__m128 *)&b = *(__m128 *)&a;
                    a.z += height * 0.5;
                    b.z -= height * 0.5;
                    overlaps = scene->OverlapCapsule(&b.x, &a.x, radius, 0x11024, 0, &filter);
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
                    if (d <= 1e-06f)
                        controllerRadius = -1.0f;
                }
                if (initialHeight != acceptedHeight)
                {
                    pc->SetHeight(acceptedHeight);
                    float d = fabsf(controllerHeight - acceptedHeight);
                    if (d <= 1e-06f)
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

// From src/Game/0x006B1600_CCCreature_ControllerOverlaps.cpp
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
            Physics::IPhysicsScene *scene = static_cast<Physics::IPhysicsScene *>(inst->GetPhysicsScene(0));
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
                    *(__m128 *)&a = *(__m128 *)position;
                    a.z = controllerCenterY + a.z;
                }
                else
                {
                    Math::Vector4f t;
                    *(__m128 *)&a = *(__m128 *)ctrl->GetDebugPosition(&t.x);
                }

                double half = height * 0.5;
                *(__m128 *)&b = *(__m128 *)&a;
                a.z = a.z + half;
                b.z = b.z - half;

                __pragma(inline_depth(0)) return scene->OverlapCapsule(&b.x, &a.x, radius, 0x2011134, 0, &hits);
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
            if (movementController.IsMoving() == true)
            {
                Math::Vector4f tmp;
                Vector3 *n =
                    Vector3::Normalized((Vector3 *)&tmp, (const Vector3 *)&movementController.movementDirection);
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

// From src/Game/0x006B19B0_CCCreature_ReapplyGoreThreshold.cpp

static __forceinline void SetModelGoreParameter(Graphics::MaterialObjectInstance *mo, const ECBase::ECString &name,
                                                float *value)
{
    mo->SetFloatParameter((void *)&name, value, false);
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
                if (!EquipWeaponModel(*reinterpret_cast<const unsigned int *>(&slot), app, anim,
                                      CGameObject_data.Get()))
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
                            static_cast<Graphics::MaterialObjectInstance *>(nodes[i]->GetMaterialInstance());
                        if (mo != 0)
                        {
                            float gore = app->ForScript_GetCreatureGoreLevel();
                            SetModelGoreParameter(mo, L"mml_fGoreThreshold", &gore);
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

// From src/Game/0x006B1BC0_SetModelGoreThreshold.cpp

static __forceinline void ApplyModelGoreToNodes(Graphics::IBaseObject *object, float *goreLevel, int &count)
{
    ECBase::ECDynArray<Graphics::IRenderableNode *> nodes(0);
    object->GetNodesOfKind(1, &nodes);
    count = (int)nodes.InlineSize();
    for (int i = 0; i < count; ++i)
    {
        Graphics::IRenderableNode *node = nodes[i];
        Graphics::MaterialObjectInstance *mo =
            static_cast<Graphics::MaterialObjectInstance *>(node->GetMaterialInstance());
        if (mo != 0)
            SetModelGoreParameter(mo, L"mml_fGoreThreshold", goreLevel);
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
    if (!GetArea() || !static_cast<CGameObject *>(GetArea())->AsArea())
        return;
    DestroyPhysicsController();
    if (ghost != 0)
        return;
    float height = GetControllerHeight();
    float radius = appearance->radius;
    if (IsActivePartyMember())
    {
        if (height < DAT_00B0FEE0) // 1.426
            height = DAT_00B0F280; // 1.426f
        if (radius < DAT_00B0FED8) // 0.35
            radius = DAT_00B0F284; // 0.35f
    }
    float body = (float)(radius * 0.6000000238418579);
    float slope = (float)cos(1.0471967458724976) + 1e-06f;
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
    desc.radius = 1e-06f;
    desc.height = 1e-06f;
    desc.position.z += controllerCenterY;
    CCArea *area = (CCArea *)static_cast<CGameObject *>(GetArea())->AsArea();
    Graphics::ISceneInstance *instance = area->scene;
    Physics::IPhysicsScene *scene = static_cast<Physics::IPhysicsScene *>(instance->GetPhysicsScene(0));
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

// From src/Game/0x006B2220_CCCreature_SyncPositionFromController.cpp
// FUNCTION: 0x006B2220
void CCCreature::SyncPositionFromController()
{
    if (physicsController != 0 && manualPlacement == 0)
    {
        __declspec(align(16)) Math::Vector4f p;
        physicsController->GetDebugPosition(&p.x);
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
        if (Vector3::NotEquals(reinterpret_cast<const Vector3 *>(&p), reinterpret_cast<const Vector3 *>(&position)))
        {
            SetPosition(&p, false);
        }
    }
}

// From src/Game/0x006B2320_ItemMove_operator.cpp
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

// From src/Game/0x006B23B0_ItemMove_ItemMove_constItemMove.cpp
// FUNCTION: 0x006B23B0
ItemMove::ItemMove(const ItemMove &other)
    : success(other.success), key(other.key), item(other.item), displaced(other.displaced),
      itemChanged(other.itemChanged), count(other.count), message(other.message)
{
}

static __forceinline void WriteByte(Gff4::BlockRef &block, unsigned field, unsigned char value)
{
    block.SetUInt8(field, &value);
}

// FUNCTION: 0x006B2470
void CCCreature::SaveToStruct(void *saveBlock)
{
    Gff4::BlockRef &block = *static_cast<Gff4::BlockRef *>(saveBlock);
    if (!block.block)
        return;
    CCObject::SaveToStruct(&block);
    if (block.HasField(Gff4::FieldId::SavegameObjectImportance))
        block.SetInt32(Gff4::FieldId::SavegameObjectImportance, &importance);
    {
        Gff4::Handle refHandle = block.GetReferenceField(Gff4::FieldId::SavegameCreatureStats);
        Gff4::BlockRef &reference = reinterpret_cast<Gff4::BlockRef &>(refHandle);
        if (combatantType == 0)
        {
            Gff4::BlockRef child(0, 0, 0);
            if (reference.block)
            {
                if (reference.IsReferenceNull())
                    reference.AllocateReferenced();
                *reinterpret_cast<Gff4::Handle *>(&child) = reference.ResolveReference();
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
            block.SetInt8(Gff4::FieldId::SavegamePartyMembers, &value);
        }
        if (block.HasField(Gff4::FieldId::SavegamePartyMemberSubstate))
        {
            ECBase::ECHashMap<unsigned int, FollowerInfo> &followers = GetParty()->followerStates;
            if (static_cast<unsigned char>(followers.count(CGameObject_data.Get())))
            {
                FollowerInfo *info = followers.Find(CGameObject_data.Get());
                block.SetInt32(Gff4::FieldId::SavegamePartyMemberSubstate, &info->substate);
                WriteByte(block, Gff4::FieldId::SavegamePartyMemberLocked, info->locked);
                WriteByte(block, Gff4::FieldId::SavegamePartyMemberFollow, info->followPartyLeader);
            }
            else
            {
                {
                    int zero = 0;
                    block.SetInt32(Gff4::FieldId::SavegamePartyMemberSubstate, &zero);
                }
                WriteByte(block, Gff4::FieldId::SavegamePartyMemberLocked, 0);
                WriteByte(block, Gff4::FieldId::SavegamePartyMemberFollow, 1);
            }
        }
        if (block.HasField(Gff4::FieldId::SavegameTacticsHasTable))
        {
            bool hasTactics = tactics.Get() != 0;
            unsigned char value = hasTactics;
            block.SetUInt8(Gff4::FieldId::SavegameTacticsHasTable, &value);
            if (hasTactics)
                tactics.Get()->Save(&block);
        }
        if (block.HasField(Gff4::FieldId::SavegameNonPartyMembers))
        {
            char value = static_cast<char>(follower);
            block.SetInt8(Gff4::FieldId::SavegameNonPartyMembers, &value);
        }
        {
            unsigned group = groupId;
            block.SetUInt32(Gff4::FieldId::SavegameGroupID, &group);
        }
        block.SetInt32(Gff4::FieldId::SavegameTeamID, &teamId);
        if (block.HasField(Gff4::FieldId::SavegameObjectInteractionRadius))
            block.SetFloat(Gff4::FieldId::SavegameObjectInteractionRadius, &interactionRadius);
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
                    static_cast<const Gff4::BlockRef *>(list.GetStructListElement(&temp, i));
                Gff4::BlockRef child = *src;
                unsigned value = ranks[i]->classId.Get();
                child.SetUInt32(Gff4::FieldId::SavegameCreatureClassID, &value);
                value = ranks[i]->rank.Get();
                child.SetUInt32(Gff4::FieldId::SavegameCreatureClassRank, &value);
            }
        }
        equipment.Get()->Save(&block);
        if (!state)
            inventory.Get()->Save(&block);
    }
    block.SetUInt32(Gff4::FieldId::SavegameBodybagID, &bodyBagId);
    {
        unsigned rankValue = rank.Get();
        block.SetUInt32(Gff4::FieldId::SavegameCreatureRank, &rankValue);
    }
    if (block.HasField(Gff4::FieldId::SavegameObjectTreasureGroup))
        block.SetInt32(Gff4::FieldId::SavegameObjectTreasureGroup, &treasureCategory);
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
        block.SetFloat(Gff4::FieldId::SavegamePlayerPortraitPitch, &portraitProperties.Get()->f58);
    if (block.HasField(Gff4::FieldId::SavegamePlayerPortraitYaw))
        block.SetFloat(Gff4::FieldId::SavegamePlayerPortraitYaw, &portraitProperties.Get()->f5c);
    if (block.HasField(Gff4::FieldId::SavegamePlayerPortraitDistance))
        block.SetFloat(Gff4::FieldId::SavegamePlayerPortraitDistance, &portraitProperties.Get()->f60);
    if (block.HasField(Gff4::FieldId::SavegamePlayerPortraitPositionH))
        block.SetFloat(Gff4::FieldId::SavegamePlayerPortraitPositionH, &portraitProperties.Get()->f64);
    if (block.HasField(Gff4::FieldId::SavegamePlayerPortraitPositionV))
        block.SetFloat(Gff4::FieldId::SavegamePlayerPortraitPositionV, &portraitProperties.Get()->f68);
    if (block.HasField(Gff4::FieldId::SavegamePlayerPortraitTint))
    {
        float tint = portraitProperties.Get()->portraitTint.Get();
        block.SetFloat(Gff4::FieldId::SavegamePlayerPortraitTint, &tint);
    }
    if (block.HasField(Gff4::FieldId::SavegamePlayerPortraitExpression))
        block.SetFloat(Gff4::FieldId::SavegamePlayerPortraitExpression, &portraitProperties.Get()->expressionTime);
    WriteByte(block, Gff4::FieldId::SavegameCreatureCanChangeEquipment, canChangeEquipment.Get() != 0);
    if (block.HasField(Gff4::FieldId::SavegameCreatureShowAsAllyOnMap))
    {
        char ally = showAsAllyOnMap.Get();
        block.SetInt8(Gff4::FieldId::SavegameCreatureShowAsAllyOnMap, &ally);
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
                static_cast<const Gff4::BlockRef *>(list.GetStructListElement(&temp, i));
            Gff4::BlockRef element = *src;
            unsigned int value = static_cast<unsigned short>(headers[i].Get());
            element.SetSint16(Gff4::FieldId::SavegameCreatureAbilityHeaderID, &value);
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
                static_cast<const Gff4::BlockRef *>(list.GetStructListElement(&temp, i));
            Gff4::BlockRef element = *src;
            unsigned int value = static_cast<unsigned short>(headers[i].Get());
            element.SetSint16(Gff4::FieldId::SavegameCreatureAbilityHeaderID, &value);
        }
    }
    if (block.HasField(Gff4::FieldId::SavegameCreatureHeartbeatInterval))
        block.SetFloat(Gff4::FieldId::SavegameCreatureHeartbeatInterval, &heartbeatPeriod);
    if (block.HasField(Gff4::FieldId::SavegameCreatureRoamCenter))
        block.SetVector3(Gff4::FieldId::SavegameCreatureRoamCenter, &roamCenter);
    if (block.HasField(Gff4::FieldId::SavegameCreatureRoamRadius))
        block.SetFloat(Gff4::FieldId::SavegameCreatureRoamRadius, &roamDistance);
    if (block.HasField(Gff4::FieldId::SavegameCreaturePoolName))
    {
        block.SetStringById(Gff4::FieldId::SavegameCreaturePoolName, &creaturePoolRef.GetName());
    }
    if (block.HasField(Gff4::FieldId::SavegameCreaturePoolAvailable))
        WriteByte(block, Gff4::FieldId::SavegameCreaturePoolAvailable, creaturePoolRef.GetAvailable());
    if (block.HasField(Gff4::FieldId::SavegameCreatureNoPermDeath))
    {
        unsigned char value = noPermanentDeath;
        block.SetUInt8(Gff4::FieldId::SavegameCreatureNoPermDeath, &value);
    }
    {
        const unsigned &decayField = Gff4::FieldId::SavegameCreatureTimeSinceDeath;
        if (block.HasField(decayField))
            block.SetInt32(decayField, &decayTime);
    }
}

// From src/Game/0x006B2F70_CCCreature_RefreshTriggerMembership.cpp
// FUNCTION: 0x006B2F70
int CCCreature::RefreshTriggerMembership(void *oldPos, void *newPos)
{
    CCArea *area = Area();
    if (area == 0)
    {
        return 0;
    }
    ECBase::ECDynArray<unsigned int> ids(0);
    int result = 0;
    int oldCount = 0u < (unsigned)triggerSet.InlineSize();
    int gotAreas = 0;
    if (static_cast<unsigned char>(IsActive()) && !IsDead())
    {
        gotAreas = area->GetAreasOfEffectAffecting(*static_cast<const Math::Vector4f *>(newPos), ids);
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

// From src/Game/0x006B3070_CCCreature_ReattachAreasOfEffect.cpp
// FUNCTION: 0x006B3070
int CCCreature::ReattachAreasOfEffect(const Math::Vector4f *position, unsigned int areaId)
{
    CCArea *area = g_clientExoApp->GetAreaById(areaId);
    ECBase::ECDynArray<unsigned int> local(0);
    int result = 0;
    int hasTriggers = 0 < triggerSet.size();
    if (area == 0 || !static_cast<unsigned char>(IsActive()) || IsDead())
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
                    (CCAreaOfEffectObject *)g_clientExoApp->GetAreaOfEffectObjectById(ownedAreasOfEffect[index]);
                if (obj != 0)
                {
                    obj->ReattachToOwner(area, position);
                    local.FindOrAppend(*(unsigned int *)ownedAreasOfEffect.At(index));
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
            if (static_cast<unsigned char>(IsActive()))
                PlaceObstacle();
            else
                path->LiftObstacle();
        }
    }
    return result;
}

// From src/Game/0x006B3240_CCCreature_AddPerceived.cpp
// FUNCTION: 0x006B3240
void CCCreature::AddPerceived(CCCreature *other, bool flag)
{
    if (!flag)
    {
        unsigned long id = other->CGameObject_data.Get();
        perceivedIds.Insert(&id);
    }
    SendPerceptionAppear(other, 0, 0);
    g_clientExoApp->GetParty();
    if (IsActivePartyMember() && other != 0)
    {
        other->seenByParty = 1;
    }
}

// From src/Game/0x006B32A0_CCCreature_TriggerPerception.cpp
// FUNCTION: 0x006B32A0
int CCCreature::TriggerPerception(unsigned int targetId, bool partyMember, CCArea *area, CRoom *room,
                                  const Math::Vector4f &position)
{
    if (targetId != CGameObject_data.Get())
    {
        unsigned int id = targetId;
        if (!perceivedIds.Contains(reinterpret_cast<const unsigned long *>(&targetId)))
        {
            if (CanPerceive(id, reinterpret_cast<int>(area), room, const_cast<float *>(&position.x)))
            {
                CCCreature *other = g_clientExoApp->GetCreatureById(id);
                if (other != 0)
                {
                    *reinterpret_cast<unsigned char *>(&targetId) =
                        static_cast<unsigned char>(other->IsStealthedHostileTo(CGameObject_data.Get()));
                    AddPerceived(other, *reinterpret_cast<bool *>(&targetId));
                }
                return other ? 1 : static_cast<int>(other - static_cast<CCCreature *>(0));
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

// From src/Game/0x006B3410_CCCreature_TakeItemsByTag.cpp
// FUNCTION: 0x006B3410
ItemMove CCCreature::TakeItemsByTag(void *tag, int n)
{
    ItemMove taken = (*inventory.GetValueAddress())->RemoveByTag(*static_cast<const ECBase::ECString *>(tag), n);
    if (taken.count < n)
    {
        _ReadWriteBarrier();
        ItemMove rest =
            (*equipment.GetValueAddress())->RemoveByTag(*static_cast<const ECBase::ECString *>(tag), n - taken.count);
        return rest;
    }
    return taken;
}

// From src/Game/0x006B3540_CCCreature_ForScript_RemoveItemProperty.cpp

typedef SmartData::Attribute<int> ItemProperty;

template <> __declspec(nothrow) int ECBase::ECDynArray<ItemProperty>::IndexOf(const ItemProperty &);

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
        *(bool *)&self = item->IsCurrentVfxProperty(propertyId);
        item->RemovePropertyEffects(this, index);
        item->RemoveProperty(propertyId);
        if (*(bool *)&self)
        {
            item->ApplyLastOnHitPropertyVfx(item);
        }
    }
}

// From src/Game/0x006B3620_CCCreature_SEffectsHolder_OnDeath.cpp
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

// From src/Game/0x006B3690_CCCreature_SEffectsHolder_OnRevive.cpp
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

// From src/Game/0x006B4070_CCCreature_InitMembers.cpp
// FUNCTION: 0x006B3E80 ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >

// FUNCTION: 0x006B3F00 ECBase::ECDynArray<TintBlock>::ECDynArray<TintBlock>

// FUNCTION: 0x006B3F80 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Set

// FUNCTION: 0x006B3FC0
template <> bool ChunkPool<ChunkRecord8>::Grow(unsigned int count)
{
    unsigned int n = count > 1 ? count : 1;
    char *chunk = (char *)::operator new(n * sizeof(ChunkRecord8));
    if (chunk == 0)
    {
        return false;
    }
    chunks.push_back((void *)chunk);
    unsigned int used = records.size();
    records.Resize(used + n);
    for (unsigned int i = 0; i < n; ++i, chunk = (char *)chunk + sizeof(ChunkRecord8))
    {
        records[used + i] = (ChunkRecord8 *)chunk;
    }
    return true;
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
    unkB6D = 0;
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
    field_0x948 = new SoundEventInstance;
    field_0x94C = new SoundEventInstance;
    field_0x960 = new SoundEventInstance;
    field_0x95C = new SoundEventInstance;
    soundEmitter.AttachInstance(field_0x948);
    soundEmitter.AttachInstance(field_0x94C);
    soundEmitter.AttachInstance(field_0x95C);
    soundEmitter.AttachInstance(field_0x960);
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
                        if (!unk969)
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

// From src/Game/0x006B5B30_CCCreature_ApplyAnimationTree.cpp
// FUNCTION: 0x006B5B30
void CCCreature::ApplyAnimationTree(int kind, ECBase::ECString *name, bool flag)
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
            ECBase::ECString local_2c;
            void *root = animBase->GetClipRootTreeName(clipId);
            if (root != 0)
            {
                local_2c = *static_cast<ECBase::ECString *>(root);
            }
            animBase->RemoveTree(name, 0xf);
            ECBase::ECString wStack_48(*name);
            bool cVar1 = wStack_48.EndsWithNoCase(L".anb", 4);
            if (cVar1)
            {
                wStack_48.resize(wStack_48.size() - 4);
            }
            if (local_2c == wStack_48)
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

// From src/Game/0x006B5D00_CCCreature_RemoveTemporaryAnimationTrees.cpp
// FUNCTION: 0x006B5D00
void CCCreature::RemoveTemporaryAnimationTrees()
{
    for (unsigned int index = 0; index < temporaryAnimationTrees.InlineSize(); ++index)
    {
        ApplyAnimationTree(2, &temporaryAnimationTrees[index], false);
    }
    temporaryAnimationTrees.Clear(false);
}

// From src/Game/0x006B5D90_CCCreature_SetActive.cpp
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

// From src/Game/0x006B5EF0_CCCreature_OnPositionChanged.cpp
// FUNCTION: 0x006B5EF0
void CCCreature::OnPositionChanged(void *oldPos, int flag)
{
    struct
    {
        int placed;
        int creatureId;
    } state;
    __declspec(align(16)) Math::Vector4f controllerPosition;
    Math::Vector4f targetPosition;
    if (physicsController != 0 && !manualPlacement && !snappingToGround)
    {
        physicsController->GetDebugPosition(&controllerPosition.x);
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
        *(__m128 *)&loc.position = *(__m128 *)pos;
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

// From src/Game/0x006B6120_CCCreature_ForScript_SetClassRank.cpp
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
bool CCCreature::PlayAnimationEventSound(void *animEvent)
{
    if (animEvent == 0)
        return false;
    AnimEvent *event = static_cast<AnimEvent *>(animEvent);
    unsigned int key[4] = {0};
    const unsigned id = event->type;
    SoundPlayParams params;

    switch (id)
    {
    case 0x11:
        if (!BuildMovementSoundKey(animEvent, key))
            return false;
        break;
    case 0xe:
        if (!BuildFootDownSoundKey(animEvent, key))
            return false;
        break;
    default:
        return false;
    case 0x12:
        MakeBodyfallSoundKey(key);
        break;
    case 10:
        BuildProjectileFireSoundKey(animEvent, key);
        break;
    case 9:
        BuildProjectileLoadSoundKey(animEvent, key);
        break;
    case 0x13:
        BuildSwishSoundKey(animEvent, key);
        break;
    case 3:
        BuildEquipSoundKey(animEvent, key, 1);
        break;
    case 4:
        BuildEquipSoundKey(animEvent, key, 0);
        break;
    case 5:
        BuildUnequipSoundKey(animEvent, key, 1);
        break;
    case 6:
        BuildUnequipSoundKey(animEvent, key, 0);
        break;
    case 7:
        MakeAbilityCastSoundKey(animEvent, key);
        break;
    case 1:
        BuildAttackImpactSoundKey(animEvent, key);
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
        void *handle = 0;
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
                if (inst->Resolve(*static_cast<const ECBase::ECString *>(paths.At(index)), false, false, 0))
                {
                    {
                        ECBase::ECString parameterName(L"walk/run");
                        inst->SetParameter(&parameterName, walkRunBlend, false);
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
                if (SwingIsMainHand(animEvent))
                {
                    if (now - 560u > unk944)
                    {
                        if (PlayMovementSoundInstance(field_0x94C, paths.At(index), &handle))
                            unk944 = now;
                    }
                }
                else if (now - 560u > unk940)
                {
                    if (PlayMovementSoundInstance(field_0x948, paths.At(index), &handle))
                        unk940 = now;
                }
            }
            break;
        case 0x11: {
            DWORD now = GetTickCount();
            if (now - 260u > unk964)
            {
                if (unk968)
                {
                    if (PlayMovementSoundInstance(field_0x960, paths.At(index), &handle))
                    {
                        unk964 = now;
                        unk968 = !unk968;
                    }
                }
                else
                {
                    if (PlayMovementSoundInstance(field_0x95C, paths.At(index), &handle))
                    {
                        unk964 = now;
                        unk968 = !unk968;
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

// From src/Game/0x006B6880_CCCreature_UpdateController.cpp
// FUNCTION: 0x006B6880
void CCCreature::UpdateController(float dt, const Math::Vector4f *pos)
{
    struct Vec4Pod
    {
        union {
            __m128 v;
            struct
            {
                float x, y, z, w;
            };
        };
    };
    struct Work
    {
        int reserved;
        union {
            float e;
            unsigned int flags;
        };
        float c;
        union {
            unsigned int out1c;
            float radius;
        };
        Vec4Pod diff, gv;
        union {
            double zd;
            Vec4Pod nb;
        };
        Vec4Pod tmpO;
    } work;
    static unsigned char s_noControllerMove;
    if (physicsController != 0 && s_noControllerMove == 0)
    {
        if (!physicsController->GetCollision(1))
        {
            SetPosition(pos, false);
            return;
        }
        {
            *(__m128 *)&work.diff = _mm_sub_ps(*(const __m128 *)pos, *(const __m128 *)&position);
            work.diff.z = 0.0f;
            RefreshGroundCache();
            work.gv.x = groundVector.x;
            work.gv.y = groundVector.y;
            work.gv.z = groundVector.z;
            float &c = work.c;
            work.zd = (double)work.gv.z;
            c = (float)cos(1.0471967458724976);
            c = (float)((double)c + 0.0000009999999974752427);
            if (work.zd < (double)c)
            {
                c = (float)((double)dt * 5.0 + (double)slopeSlideSpeed);
                slopeSlideSpeed = c;
                if (c > 20.0)
                    slopeSlideSpeed = 20.0f;
                if (slopeSlideSpeed > 0.01f)
                {
                    work.gv.z = 0.0f;
                    Vector3 *nr = Vector3::Normalized((Vector3 *)&work.nb, (Vector3 *)&work.gv);
                    float f = slopeSlideSpeed;
                    _mm_store_ps((float *)&work.gv, _mm_load_ps((float *)nr));
                    void *s2 =
                        Vector3::Scale3(&work.gv, (const float *)Vector3::Scale3(&work.nb, (const float *)&work.gv, dt),
                                        slopeSlideSpeed);
                    work.diff.v = _mm_add_ps(_mm_load_ps((float *)s2), work.diff.v);
                }
            }
            else
            {
                work.e = (float)(1.0 - (double)dt * 3.0);
                if ((double)work.e > (double)0.9f)
                    work.e = 0.9f;
                else if ((double)work.e < (double)0.1f)
                    work.e = 0.1f;
                slopeSlideSpeed = slopeSlideSpeed * work.e;
            }
            work.diff.z = DAT_00B0F274;
            work.flags = 0x2011134;
            physicsController->GetDebugPosition(&work.tmpO.x);
            physicsController->Move(&work.diff.x, 0x2011134, DAT_00B0F278, (unsigned char *)&work.out1c, 1.0f,
                                    &work.flags);
            if (physicsController->IsCollidingUp())
            {
                physicsController->SetPosition(&work.tmpO.x);
                physicsController->SetStepOffset(0.0f);
                physicsController->Move(&work.diff.x, 0x2011134, DAT_00B0F278, (unsigned char *)&work.out1c, 1.0f,
                                        &work.flags);
                physicsController->SetStepOffset(0.5f);
            }
            SyncPositionFromController();
            return;
        }
    }
    if (appearance != 0 && GetArea() != 0)
    {
        work.diff.x = pos->x;
        work.diff.y = pos->y;
        work.diff.z = pos->z;
        work.radius = appearance->radius;
        if (GetArea()->WalkLine(*(const Vector3 *)&position, *(const Vector3 *)&work.diff, work.radius, GetHeight(0),
                                0) == 1)
        {
            SnapToGround(&work.diff.x);
            SetPosition((const Math::Vector4f *)&work.diff, false);
        }
    }
}

// From src/Game/0x006B6BC0_CCCreature_SetLocation.cpp
// FUNCTION: 0x006B6BC0
void CCCreature::SetLocation(CCArea *area, void *position, int flag)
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
        CGameObject *o = (CGameObject *)g_clientExoApp->GetGameObjectById(*p);
        if (o != 0)
        {
            if (o->AsAreaOfEffectObject() != 0)
            {
                CCObject *effect = (CCObject *)o->AsAreaOfEffectObject();
                effect->SetLocation(area, position, 0);
            }
        }
    }
    SetupMovementPath();
    ReattachAreasOfEffect(static_cast<const Math::Vector4f *>(position), area->CGameObject_data.Get());
    int id = CGameObject_data.Get();
    if (id == g_clientExoApp->GetControlledCreatureId())
    {
        CCArea *a = Area();
        if (a != 0)
        {
            void *room = (void *)a->RoomAt(&this->position);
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

// From src/Game/0x006B6E60_CCCreature_RemoveFromArea.cpp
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
        CCObject *o = (CCObject *)g_clientExoApp->GetAreaOfEffectObjectById(ownedAreasOfEffect[i]);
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

// From src/Game/0x006B6F60_CCCreature_OnAnimEventProjectileLoad.cpp
// FUNCTION: 0x006B6F60
void CCCreature::OnAnimEventProjectileLoad()
{
    struct
    {
        unsigned short unused;
        volatile bool local42;
        unsigned char type;
    } flags;
    struct RuleValues
    {
        int local40;
        unsigned int gate;
        int local38;
        float range;
        int local30;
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
        } zz_cmd;
    } state;
    __m128 pos;
    Equipment *eq;
    CCItem *slot0;
    CCItem *__restrict slot2;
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

    state.zz_cmd.cmd = GetCurrentCommand();
    if (state.zz_cmd.cmd == 0)
        return;
    flags.type = state.zz_cmd.cmd->type;
    if (flags.type != 1 && flags.type != 0x19)
        return;
    state.range = 0.0f;
    state.local40 = 0;
    state.local30 = 0;
    state.value.baseItem = 0;
    state.local38 = 0;
    flags.local42 = 0;
    if (flags.type == 1)
    {
        eq = equipment.Get();
        slot0 = static_cast<CCItem *>(eq->slots.ItemIn(0));
        if (slot0 != 0)
            g_rules->GetFloat(6, slot0->baseItemRow, 0xfa66b18d, &state.range);
    }
    else
    {
        if (flags.type != 0x19)
            return;
        row = state.zz_cmd.cmd->data->GetInteger(0);
        state.gate = 0;
        g_rules->GetInt(1, row, 0xd97c90c5, (int *)&state.gate);
        if ((state.gate & 1) == 0)
        {
            g_rules->GetInt(1, row, 0x15032bb, &state.local40);
            g_rules->GetInt(1, row, 0xc4d9fed5, &state.local38);
            goto LAB_709f;
        }
    }
    flags.local42 = 1;
    eq = equipment.Get();
    slot2 = static_cast<CCItem *>(eq->slots.ItemIn(2));
    if (slot2 != 0)
    {
        g_rules->GetInt(6, slot2->baseItemRow, 0x15032bb, &state.local40);
        eq = equipment.Get();
        slot0 = static_cast<CCItem *>(eq->slots.ItemIn(0));
        if (slot0 != 0)
        {
            state.value.key.obj = 0;
            state.value.key.id = 0xe;
            found =
                slot0->scriptVariables.ForScript_GetLocalInt(reinterpret_cast<ScriptVariableKey *>(&state.value.key));
            if (found != 0)
                state.local40 = found;
        }

        state.value.key.obj = 0;
        state.value.key.id = 0xa;
        state.local30 =
            slot2->scriptVariables.ForScript_GetLocalInt(reinterpret_cast<ScriptVariableKey *>(&state.value.key));
        state.value.baseItem = slot2->baseItemRow;
    }
LAB_709f:
    if (state.local40 != 0)
    {
        proj = g_clientExoApp->projectileManager->NewProjectile();
        proj->casterId = CGameObject_data.Get();
        proj->casterHook = state.local38;
        _ReadWriteBarrier();
        int projectileLocal = state.local30;
        proj->holdOffset = state.range;
        proj->fromAbility = (flags.type == 0x19);
        _ReadWriteBarrier();
        int projectileRow = state.local40;
        unsigned int projectileBase = state.value.baseItem;
        proj->projectileRow = projectileRow;
        bool projectileFlag = flags.local42;
        _ReadWriteBarrier();
        proj->attachedVfxRow = projectileLocal;
        Command *command = state.zz_cmd.cmd;
        _ReadWriteBarrier();
        proj->ammoBaseItem = (int)projectileBase;
        proj->usesAmmunition = projectileFlag;
        _ReadWriteBarrier();

        objId = command->data->GetObject(0);
        CCObject *target = g_clientExoApp->GetObjectById(objId);
        CDataArrays *commandData = state.zz_cmd.cmd->data;
        state.value.target = target;
        v = commandData->GetVector(0);
        pos.m128_f32[0] = v->x;
        pos.m128_f32[1] = v->y;
        pos.m128_f32[2] = v->z;
        if (state.value.target != 0 &&
            !static_cast<unsigned char>(static_cast<SEffectsHolder *>(state.value.target)->IsActive()))
        {
            pos = _mm_load_ps(&state.value.target->position.x);
            objId = 0xffffffff;
        }
        proj->targetId = objId;
        proj->destination.v = pos;

        if (flags.type == 1)
        {
            ar = proj->records.Get(0);
            mh = static_cast<AttackRecord *>(GetMainHandAttackRecord());
            ar->result = mh->result;
            ar->targetId = mh->targetId;
            ar->effectId = mh->effectId;
            mh2 = static_cast<AttackRecord *>(GetMainHandAttackRecord());
            mh2->targetId = -1;
            mh2->effectId = -1;
            mh2->result = 0;
            eq = equipment.Get();
            state.zz_cmd.item = static_cast<CCItem *>(eq->slots.ItemIn(2));
            if (state.zz_cmd.item != 0)
                state.zz_cmd.item->BuildOnHitEvents(&proj->onHitEvents, reinterpret_cast<unsigned int *>(ar),
                                                    CGameObject_data.Get());
        }
        else if (flags.type == 0x19)
        {
            cr = proj->records.GetCastRecord();
            cr->operator=(*GetCastRecord());
            GetCastRecord()->Reset();
        }

        state.zz_cmd.id = proj->CGameObject_data.Get();
        std::list<unsigned int> *queue = GetProjectileQueue();
        queue->push_back(state.zz_cmd.id);
        la = GetLookAt();
        la->shotFollowEyes = 0;
        la->shotFollowHead = 0;
        la->shotFollowBody = 1;
        GetLookAt()->shotLoaded = 1;
        pm = g_clientExoApp->projectileManager;
        area = GetArea();
        pm->AddProjectile(proj, area);
    }
    else if (flags.type == 0x19)
        RaiseAbilityImpact(0);
}

// FUNCTION: 0x006B7330
void CCCreature::AppendModelObjects(std::vector<GraphicsStructures::Object *> *outVector)
{
    AnimBaseWield *anim = (AnimBaseWield *)GetAnimation();
    if (anim != 0)
    {
        GraphicsStructures::Object *model;
        if (anim->flags & 4)
        {
            model = reinterpret_cast<GraphicsStructures::Object *>(anim->modelLods->currentModel);
            if (model != 0)
            {
                outVector->push_back(model);
            }
            int slot = 3;
            int count = 2;
            do
            {
                GraphicsStructures::Object *weapon =
                    reinterpret_cast<GraphicsStructures::Object *>(anim->GetWeapon(slot));
                if (weapon != 0)
                {
                    outVector->push_back(weapon);
                }
                slot = slot + 1;
                count = count - 1;
            } while (count != 0);
            return;
        }
        model = reinterpret_cast<GraphicsStructures::Object *>(anim->modelLods->currentModel);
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
                    (ECBase::ECDynArray<Math::VectorUA4f> *)((Graphics::MaterialObjectInstance *)
                                                                 node->GetMaterialInstance())
                        ->GetVector4ArrayParameter(&CCCreature::s_tintMaskColoursParamName);
                if (value != 0)
                {
                    CopyTintBlockToTintMaskColors(value, tintBlock);
                }
                else
                {
                    ECBase::ECDynArray<Math::VectorUA4f> *defVal =
                        (ECBase::ECDynArray<Math::VectorUA4f> *)((Graphics::MaterialObjectInstance *)
                                                                     node->GetMaterialInstance())
                            ->GetMaterialObject()
                            ->Get()
                            ->FindVector4ArrayParameter(&CCCreature::s_tintMaskColoursParamName);
                    if (defVal != 0)
                    {
                        ECBase::ECDynArray<Math::VectorUA4f> tmp(0);
                        tmp = *defVal;
                        CopyTintBlockToTintMaskColors(&tmp, tintBlock);
                        ((Graphics::MaterialObjectInstance *)node->GetMaterialInstance())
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
    SnapToGround(&p.x);
    CCObject::SetPosition(&p, false);
}

// FUNCTION: 0x006B7590
bool CCCreature::HandleMessage_PlaySoundSetEntryMessage(PlaySoundSetEntryMessage *msg)
{
    PlaySoundSet(msg->soundSetId, 1.0f, 0);
    return true;
}

// FUNCTION: 0x006B75B0
bool CCCreature::HandleMessage_HideAbilityHeaderMessage(int msg)
{
    const HideAbilityHeaderMessage *m = reinterpret_cast<const HideAbilityHeaderMessage *>(msg);
    if (m->abilityType == 3)
    {
        SmartData::Attribute<short> attr(*reinterpret_cast<const short *>(&m->abilityHeaderId));
        ECBase::ECDynArray<SmartData::Attribute<short> > *list = minimizedSkillHeaders.GetValueAddress();
        if (static_cast<MinimizedAbilityHeaderList *>(static_cast<std::vector<AbilityHeader> *>(list))
                ->IndexOf(&attr) == -1)
            list->push_back(attr);
    }
    else
    {
        SmartData::Attribute<short> attr(*reinterpret_cast<const short *>(&m->abilityHeaderId));
        ECBase::ECDynArray<SmartData::Attribute<short> > *list = minimizedTalentHeaders.GetValueAddress();
        if (static_cast<MinimizedAbilityHeaderList *>(static_cast<std::vector<AbilityHeader> *>(list))
                ->IndexOf(&attr) == -1)
            list->push_back(attr);
    }
    return true;
}

// SAMEUNIT: 0x007612E0 (canonical body in src/Game/ItemLocation.cpp). With the lookup's body
// visible VC8 shares one stack slot between both keys (frame 0x8C).
inline __declspec(noinline) ItemLocationKey ItemLocation::FindItemLocationOrInvalid(CCItem *item)
{
    struct
    {
        unsigned int tag;
        unsigned int key[sizeof(ItemLocationKey) / sizeof(unsigned int)]; // filled by the lookup, not constructed
    } buf;
    ItemLocationKey *src;
    buf.tag = 0;
    if (item != 0)
    {
        src = FindItemLocation(reinterpret_cast<ItemLocationKey *>(buf.key), item);
    }
    else
    {
        src = &s_invalidLocation;
    }
    return *src;
}

// FUNCTION: 0x006B7690
ItemMove CCCreature::Unequip(CCItem *item)
{
    InventoryFlagScope guard(0x42);

    unsigned int slot = 0xFF;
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
                ItemLocationKey primary(0, 0, ItemLocationKeySlotSet(0, weaponSet));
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
                        if (g_clientExoApp->GetModule()->field_0x498 != 0)
                        {
                            TutorialControl *tutorial = g_clientExoApp->GetModule()->field_0x498;
                            tutorial->SendEvent(0x42E, reinterpret_cast<CScriptEvent *>(slot));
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
        ECBase::ECString a;
        unsigned short id = static_cast<CCItem *>(item)->baseItemRow;
        g_rules->GetString(6, id, 0x8bf8fc78, &a);
        if (a.size() != 0)
        {
            ApplyAnimationTree(kind, &a, false);
        }
        ECBase::ECString b;
        unsigned short id2 = static_cast<CCItem *>(item)->baseItemRow;
        g_rules->GetString(6, id2, 0x543cc507, &b);
        int flags = 0;
        unsigned short id3 = static_cast<CCItem *>(item)->baseItemRow;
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

// From src/Save/0x006B7A30_SaveSchema_AddCreatureCommonFields.cpp
// FUNCTION: 0x006B7A30
void __cdecl SaveSchema::AddCreatureCommonFields(Gff4::Template *builder, Gff4::RootedFile *file)
{
    CCObject::SaveSchema_IdTagPosition(builder, (int)file);
    CCObject::SaveSchema_TemplateResRef(builder, (int)file);
    CCObject::SaveSchema_Orientation(builder, (int)file);
    CCObject::SaveSchema_Active(builder, (int)file);
    CCObject::SaveSchema_Immortal(builder, (int)file);
    CCObject::SaveSchema_Plot(builder, (int)file);
    CCObject::SaveSchema_IsPlotGiver(builder, (int)file);
    SaveSchema::AddObjectEventScriptField(builder, file);
    AddCommandListAndActionQueueFields(builder, file);
    CCObject::SaveSchema_ScriptVarTable(builder, reinterpret_cast<int>(file));
    CCObject::SaveSchema_EffectList(builder, file);
    SaveSchema::AddObjectLoopingAnimationField(builder, file);
    CCObject::SaveSchema_InteractionRadius(builder, (int)file);
    AddField(builder, 0x3f87, 5);
    AddField(builder, 0x4043, 4);
    AddField(builder, 0x40d8, 4);
    AddField(builder, 0x40e4, 4);
    AddField(builder, 0x3f7e, 5);
    AddField(builder, 0x4045, 5);
    AddField(builder, 0x4046, 0);
    AddField(builder, 0x4053, 0);
    AddField(builder, 0x4056, 0);
    AddField(builder, 0x405a, 0);
    AddField(builder, 0x4049, 0);
    AddField(builder, 0x404c, 0);
    AddField(builder, 0x404b, 0);
    AddField(builder, 0x404a, 0);
    AddField(builder, 0x404f, 0);
    AddField(builder, 0x3f97, 1);
    AddField(builder, 0x4055, 1);
    Equipment::SaveSchema(builder, reinterpret_cast<int>(file));
    Inventory::SaveSchema(builder, file);
    Gff4::Template t(0x31525343);
    AddField(&t, 0x4051, 4);
    AddField(&t, 0x4052, 4);
    int r = file->AddTemplate(&t);
    AddField(builder, 0x4050, r | 0xc0000000);
    AddField(builder, 0x405b, 8);
}

// FUNCTION: 0x006B7CF0
void __cdecl SaveSchema::AddPartyCreatureFields(Gff4::Template *builder, Gff4::RootedFile *file)
{
    AddCreatureCommonFields(builder, file);
    AddObjectNameField(builder, file);
    AddField(builder, 0x3f4b, 1);
    AddField(builder, 0x3f98, 5);
    AddField(builder, 0x3f99, 0);
    AddField(builder, 0x3f9a, 0);
    unsigned int v = CCCreatureStats::BuildCPS1Template(file);
    AddField(builder, 0x3f51, v | 0x60000000);
    AddField(builder, 0x4048, 1);
    AddField(builder, 0x41b5, 0);
    PartyTactics::DefineSaveStructs(builder, file);
    Gff4::Template local(0x31414d43);
    AddField(&local, 0x4059, 3);
    unsigned int r = file->AddTemplate(&local);
    AddField(builder, 0x4057, r | 0xc0000000);
    AddField(builder, 0x4058, r | 0xc0000000);
}

// From src/Save/0x006B7E70_SaveSchema_AddCRE1Fields.cpp
// FUNCTION: 0x006B7E70
void __cdecl SaveSchema::AddCRE1Fields(Gff4::Template *builder, Gff4::RootedFile *file)
{
    SaveSchema::AddCreatureCommonFields(builder, file);
    unsigned int v = CCCreatureStats::SaveSchema(file);
    AddField(builder, 0x3f51, v | 0x60000000);
    v = SaveGame::MakeAppearanceCreatureTemplate(file);
    AddField(builder, 0x3fc0, v | 0x40000000);
    AddField(builder, 0x405d, 10);
    AddField(builder, 0x405c, 8);
    AddField(builder, 0x405e, 0xe);
    AddField(builder, 0x405f, 0);
    AddField(builder, 0x4060, 0);
    AddField(builder, 0x4061, 5);
}

// From src/Save/0x006B7F50_SaveSchema_MakeCRE1Template.cpp
// FUNCTION: 0x006B7F50
unsigned int __cdecl SaveSchema::MakeCRE1Template(void *writer)
{
    Gff4::Template t(0x31455243);
    Gff4::RootedFile *file = static_cast<Gff4::RootedFile *>(writer);
    AddCRE1Fields(&t, file);
    return file->AddTemplate(&t);
}

// FUNCTION: 0x006B7FE0
void __cdecl SaveSchema::AddCRL1Fields(Gff4::Template *builder, Gff4::RootedFile *file)
{
    AddPartyCreatureFields(builder, file);
    unsigned int t = SaveGame::MakeAppearancePoolTemplate(file);
    AddField(builder, 0x3fc0, t | 0x40000000);
}

// From src/Save/0x006B8020_SaveSchema_MakeCRL1Template.cpp
// FUNCTION: 0x006B8020
unsigned int __cdecl SaveSchema::MakeCRL1Template(void *writer)
{
    Gff4::Template t(0x314c5243);
    Gff4::RootedFile *file = static_cast<Gff4::RootedFile *>(writer);
    SaveSchema::AddCRL1Fields(&t, file);
    return file->AddTemplate(&t);
}

// From src/Save/0x006B80B0_SaveSchema_AddCRP1Fields.cpp
// FUNCTION: 0x006B80B0
void __cdecl SaveSchema::AddCRP1Fields(Gff4::Template *builder, Gff4::RootedFile *file)
{
    SaveSchema::AddPartyCreatureFields(builder, file);
    unsigned int v = SaveGame::MakeAppearanceHeroTemplate(file);
    AddField(builder, 0x3fc0, v | 0x40000000);
    AddField(builder, 0x4236, 0x80000000);
    AddField(builder, 0x4237, 0xe);
    AddField(builder, 0x4238, 0xe);
    AddField(builder, 0x3fcc, 8);
    AddField(builder, 0x3fcd, 8);
    AddField(builder, 0x3fd0, 8);
    AddField(builder, 0x3fd1, 8);
    AddField(builder, 0x3fd2, 8);
    AddField(builder, 0x3fce, 8);
    AddField(builder, 0x3fcf, 8);
}

// From src/Save/0x006B81C0_SaveSchema_MakeCRP1Template.cpp
// FUNCTION: 0x006B81C0
unsigned int __cdecl SaveSchema::MakeCRP1Template(void *writer)
{
    Gff4::Template t(0x31505243);
    Gff4::RootedFile *file = static_cast<Gff4::RootedFile *>(writer);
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

__forceinline Math::Sphere::Sphere(const void *centerPosition, const void *radiusValue)
{
    const float *xyz = static_cast<const float *>(centerPosition);
    center.x = xyz[0];
    center.y = xyz[1];
    center.z = xyz[2];
    radius = *static_cast<const float *>(radiusValue);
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

    Math::Sphere sphere(&position, &range);

    std::vector<CreatureTreeEntry> *results = area->SpatialQuerySphere(reinterpret_cast<int>(&room->masks), &sphere);
    unsigned count = results->size();
    query.entries = results->size() ? &*results->begin() : 0;
    struct
    {
        __declspec(align(16)) Vector3 to, from;
    } sight;
    Vector3 &to = sight.to;
    Vector3 &from = sight.from;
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
        bool tracked, visible;
        volatile bool &sightTest = visible;
        volatile bool &trackingTest = tracked;
        sightTest = true;
        trackingTest = false;
        if (survival)
        {
            __declspec(align(16)) Math::Vector4f delta;
            delta.v = _mm_sub_ps(other->position.v, position.v);
            float distance = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
            sightTest = true;
            if (!(distance <= tracking.normalRangeSquared))
                sightTest = false;
            if (CanTrack(other, tracking.party))
                trackingTest = true;
            else
                trackingTest = false;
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
                tracking.party->survivalSet.Insert(&otherId);
        }
    }
}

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
    struct
    {
        unsigned char passResult;
        unsigned char encounteredStealth;
        bool skipEvent;
        unsigned char stealthed;
    } flags;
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
    flags.encounteredStealth = 0;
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
        if (!CheckStillPerceived(this, id, partyMember, area, curRoom, &flags.stealthed))
        {
            flags.skipEvent = false;
            CCCreature *other = g_clientExoApp->GetCreatureById(id);
            if (other)
            {
                if (!other->IsActivePartyMember() && (combatantType == ScriptConst::CREATURE_TYPE_NON_COMBATANT ||
                                                      other->combatantType == ScriptConst::CREATURE_TYPE_NON_COMBATANT))
                {
                    flags.skipEvent = true;
                }
                else
                {
                    flags.skipEvent = false;
                }
            }
            if (eventEnabled == 1 && !flags.skipEvent)
            {
                CScriptEvent *ev = new CScriptEvent();
                ev->type = ScriptConst::EVENT_TYPE_PERCEPTION_DISAPPEAR;
                ev->target = id;
                ev->SetObject(0, id);
                ev->SetFlag(0, IsHostileTo(id));
                aiMaster->AddEventDeltaTime(0, 0, myId, myId, 10, ev);
            }
            meleeRings.ClearBody(id);
            if (flags.stealthed)
            {
                ResetStealthCheckCountdown(id, true);
            }
            flags.encounteredStealth |= flags.stealthed;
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
        FindPerceptionNewcomers(area, curRoom, partyMember, &flags.stealthed);
        flags.encounteredStealth |= flags.stealthed;
    }
    flags.passResult = flags.encounteredStealth;
    if (!flags.passResult)
    {
        stealthCheckCountdown = 0;
    }
}

// From src/Game/0x006B8D20_CCCreature_ForScript_ClearPerceptionList.cpp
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
    CCItem *item = equip->slots.ItemIn(0);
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
void CCCreature::SEffectsHolder_OnSyncEffectRemoved(void *effect)
{
    CDataArrays *arrays = &static_cast<CGameEffect *>(effect)->engineParams;
    if (arrays->GetFlag(1) == 1)
    {
        unsigned int creatorId = static_cast<CGameEffect *>(effect)->creatorId;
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
    SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup> *attr =
        &effectList;
    ECBase::ECDynArray<EffectGUIInfo *> *list = attr->GetValueAddress();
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
    attr->NotifyObservers();
}

// FUNCTION: 0x006B9620
void CCCreature::MoveLootToBag(CCPlaceable *bag)
{
    SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> *equipmentAttribute = &equipment;
    unsigned int weaponSet = 0;
    unsigned int count = (unsigned int)equipmentAttribute->Get()->GetSetCount();
    if (count > 0)
    {
        do
        {
            DestroyMadeAmmo(weaponSet);
            weaponSet = weaponSet + 1;
            count = (unsigned int)equipmentAttribute->Get()->GetSetCount();
        } while (weaponSet < count);
    }

    SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup> *inventoryAttribute = &inventory;
    {
        ItemIteratorHandle it1((ItemLocation *)inventoryAttribute->Get());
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
        ItemIteratorHandle it2((ItemLocation *)equipment.Get());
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
    int total = inventoryAttribute->Get()->money.Get()->total.Get();
    if (total > 0)
    {
        if (CCItem::CreateItemsFromTemplate(&CResRef(L"gen_im_copper.uti"), &g_emptyString, total, &vec))
        {
            bag->MoveItemListIn(&vec);
            inventoryAttribute->Get()->money.Get()->Subtract(total);
        }
    }
}

// From src/Game/0x006B98E0_CCCreature_DecayCorpse.cpp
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

// From src/Game/0x006B9970_CCCreature_SwitchModalAbilityOff.cpp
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
CCCreature::SoundSetData::SoundSetData(Resources unused) : map(), name(), res(unused)
{
}

// FUNCTION: 0x006B9BC0
bool CCCreature::SoundSetData::InsertName(const ECBase::ECString &name, const void *handle)
{
    return map.insert(reinterpret_cast<const SoundSetMap::value_type &>(StringHandlePair(name, handle))).second;
}

// From src/Game/0x006B9CB0_CCCreature_LockedQueue_LockedQueue.cpp
// FUNCTION: 0x006B9C40 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >

// FUNCTION: 0x006B9CB0
CCCreature::LockedQueue::LockedQueue(unsigned int capacity) : ChunkPool<ChunkRecord8>(capacity)
{
}

typedef Messages::Private::MemberFunctionMessageHandler<CCCreature, PlaySoundSetEntryMessage,
                                                        &CCCreature::HandleMessage>
    PlaySoundSetEntryMessageHandler;

template <> inline PlaySoundSetEntryMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCCreature::HandleMessage_PlaySoundSetEntryMessage);
}

// FUNCTION: 0x006B9D40 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// FUNCTION: 0x006B9DD0
void CCCreature::RegisterHandler_PlaySoundSetEntryMessage()
{
    PlaySoundSetEntryMessageHandler *handler = new PlaySoundSetEntryMessageHandler();
    if ((PlaySoundSetEntryMessage::GetType::s_guard & 1) == 0)
    {
        PlaySoundSetEntryMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PlaySoundSetEntryMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(StaticClassInfo(), &PlaySoundSetEntryMessage::s_classInfo,
                                                        handler);
}

typedef Messages::Private::MemberFunctionMessageHandler<CCCreature, HideAbilityHeaderMessage,
                                                        &CCCreature::HandleMessage>
    HideAbilityHeaderMessageHandler;

template <> inline HideAbilityHeaderMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCCreature::HandleMessage_HideAbilityHeaderMessage);
}

// FUNCTION: 0x006B9E50
void CCCreature::RegisterHandler_HideAbilityHeaderMessage()
{
    HideAbilityHeaderMessageHandler *handler = new HideAbilityHeaderMessageHandler();
    if ((HideAbilityHeaderMessage::GetType::s_guard & 1) == 0)
    {
        HideAbilityHeaderMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        HideAbilityHeaderMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(StaticClassInfo(), &HideAbilityHeaderMessage::s_classInfo,
                                                        handler);
}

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
      field_0x7FC(0), lockedQueue(32), field_0x850(0), unk940(0), unk944(0), walkRunBlend(0.0f), soundMovementState(3),
      unk964(0), unk968(true), unk969(false), soundSetData(Resources()), vel9F0(0.0f, 0.0f, 0.0f),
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

// From src/Game/0x006BA840_CCCreature_ShouldShowInteractiveEffect.cpp
// FUNCTION: 0x006BA840
inline bool CCCreature::ShouldShowInteractiveEffect()
{
    return HasLootableItems() && IsDead() == 1 && interactive != 0;
}

// From src/Game/0x006BA870_CCCreature_EndManualPlacement.cpp
// FUNCTION: 0x006BA870
void CCCreature::EndManualPlacement()
{
    if (manualPlacement != 0)
    {
        manualPlacement = 0;
        SnapToGround(false);
    }
}

// From src/Game/0x006BA890_CCCreature_CCCreature_Clone.cpp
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
    if (field_0x948)
    {
        delete field_0x948;
        field_0x948 = 0;
    }
    if (field_0x94C)
    {
        delete field_0x94C;
        field_0x94C = 0;
    }
    if (field_0x95C)
    {
        delete field_0x95C;
        field_0x95C = 0;
    }
    if (field_0x960)
    {
        delete field_0x960;
        field_0x960 = 0;
    }
    RemoveNamedMember(this, L"ActionProgress");
    if (interactionFloaty)
    {
        FloatyLayer::Get()->RemoveFloaty(interactionFloaty);
        interactionFloaty = 0;
    }
    FormPackage::ReleaseForCreatureTemplate(this);
}

// From src/Game/0x006BB890_CCCreature_UpdateMovement.cpp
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
            MovementUpdate u;
            u.area = 0;
            u.target = 0;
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
                    CameraRig *camera = (CameraRig *)g_clientExoApp->GetCamera();
                    if (camera && !camera->trailing && !camera->IsTrailCountdownRunning())
                        camera->trailCountdown = 0.5f;
                }
                if (!IsRootMotionClipHeld())
                {
                    UpdateController(dt, &u.position);
                    SetOrientation(&u.direction.v);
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
                        float targetYaw = Vector3::ToAngle(reinterpret_cast<const Vector3 &>(u.direction));
                        float targetPitch = Vector3::Elevation(reinterpret_cast<const Vector3 *>(&u.direction));
                        Quaternion rotation = Quaternion::FromYawPitchRoll(targetYaw - yaw, targetPitch - pitch, 0.0f);
                        root->AddRotation(reinterpret_cast<const Math::Vector4f *>(&rotation));
                    }
                }
            }
            else if (IsControlled())
            {
                CameraRig *camera = (CameraRig *)g_clientExoApp->GetCamera();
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

// SAMEUNIT 0x00451990: Vector3::Magnitude's body (as in src/Core/Vector3.cpp),
// visible here as a COMDAT.
inline __declspec(noinline) float Vector3::Magnitude(const Vector3 &v)
{
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

// FUNCTION: 0x006BBB70
void CCCreature::MoveTo(float dt, Math::Vector4f *requested, RootMotion *rootMotion)
{
    Math::Vector4f current(position.x, position.y, position.z);
    if (!Vector3::NotEquals(reinterpret_cast<const Vector3 *>(&current), reinterpret_cast<const Vector3 *>(requested)))
        return;

    MovementController &controller = movementController;
    if (!controller.driven && controller.state != 0 && controller.GetPathPointCount() > 0)
    {
        Math::Vector4f direction;
        Math::Vector4f currentDelta;
        direction.v = _mm_sub_ps(rootMotion->position.v, requested->v);
        currentDelta.v = _mm_sub_ps(rootMotion->position.v, current.v);
        float advance = Vector3::Magnitude(reinterpret_cast<const Vector3 &>(direction)) -
                        Vector3::Magnitude(reinterpret_cast<const Vector3 &>(currentDelta));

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
            st->SetQuickbarLocked((unsigned char)((flags >> 8) & 1));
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
            m.fn = (void *)&EffectMatcher::TypeIs;
            m.arg = 0x3f1;
            m.flag = 0;
            matchers.push_back(m);
            ECBase::ECDynArray<void *> outVec(0);
            if (GetEffectList() != 0)
            {
                GetEffectList()->CollectEffectsMatchingPattern(&outVec, &matchers);
            }
            if ((outVec.Count()) == 1)
            {
                unsigned int id = CGameObject_data.Get();
                void **slot = static_cast<void **>(outVec.At(0));
                if ((unsigned int)((CDataArrays *)*slot)->GetObject(0) == id)
                {
                    isSummonedCreature.Set(false);
                    summonedCreatureId.Set(((CDataArrays *)*static_cast<void **>(outVec.At(0)))->GetObject(1));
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
void CCCreature::RemoveItemGhostEffect(void *item)
{
    CCItem *self = static_cast<CCItem *>(item);
    EffectMatcherVector matchers(0);
    EffectMatcher m;
    m.fn = (void *)&EffectMatcher::DurationTypeIs;
    m.arg = 4;
    m.flag = 0;
    matchers.push_back(m);
    m.fn = (void *)&EffectMatcher::AbilityIs;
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
bool CCCreature::HandleMessage_UnequipItemMessage(const UnequipItemMessage &msg)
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
    matcher.fn = (void *)&EffectMatcher::DurationTypeIs;
    matcher.arg = 4;
    matcher.flag = 0;
    matchers.push_back(matcher);
    matcher.fn = (void *)&EffectMatcher::AbilityIs;
    matcher.arg = 0x186eb;
    matcher.flag = 0;
    matchers.push_back(matcher);
    CCItem *c = static_cast<CCItem *>(item);
    c->immediate = 1;
    c->RemoveMatchingEffects(&matchers, true);
    c->immediate = 0;
}

// FUNCTION: 0x006BC340
void CCCreature::ClearHandItemStealth(void *item)
{
    RemoveItemStealthEffect(item);
    static_cast<CCItem *>(item)->ApplyLastOnHitPropertyVfx(static_cast<CCItem *>(item));
}

// FUNCTION: 0x006BC360
void CCCreature::ApplyHandItemStealth(void *item)
{
    static volatile int s_stealthCrustVfxId = 90284;
    RemoveItemStealthEffect(item);
    static_cast<CCItem *>(item)->RemovePropertyVfx(static_cast<CCItem *>(item));
    CGameEffect *effect = new CGameEffect(4);
    if (effect != 0)
    {
        static_cast<volatile int &>(effect->durationType) = 4;
        effect->SetInteger(0, s_stealthCrustVfxId);
        effect->abilityId = 0x186eb;
        CGameEffect::SetCreatorFromObjectId(effect, static_cast<CCItem *>(item)->CGameObject_data.Get());
        static_cast<CCItem *>(item)->AddEffect(effect);
    }
}

// From src/Game/0x006BC420_CCCreature_RefreshHandItemStealth.cpp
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
    if ((unsigned int)count > (unsigned int)limit)
        SetDecayDelay(0);

    decayTime = decayTime + dtMs;
    int t = decayTime;
    if (t < g_timeBeforeDecay)
    {
        int delta = g_timeBeforeDecay - t;
        int remain = delta & ((delta < 0) - 1);
        // VC8 uses the incoming argument slot for the x87 integer load and the
        // rounded fade value.
        static_cast<volatile int &>(dtMs) = remain;
        if ((int)remain < s_corpseFadeMs)
        {
            *(float *)&dtMs = (float)dtMs / (float)s_corpseFadeMs;
            SetFade(*(float *)&dtMs, true);
            if ((int)remain <= s_corpseDecayStepMs && !corpseDecayStarted)
                DecayCorpse(false);
            dtMs = CGameObject_data.Get();
            s_pendingCorpseIds.RemoveValue((unsigned int &)dtMs);
            return;
        }
        dtMs = CGameObject_data.Get();
        s_pendingCorpseIds.FindOrAppend((unsigned int &)dtMs);
        return;
    }
    SetFade(0.0f, false);
    DecayCorpse(true);
    if (creaturePoolRef.ptr != 0)
        SetActive(false);
    dtMs = CGameObject_data.Get();
    s_pendingCorpseIds.RemoveValue((unsigned int &)dtMs);
}

// FUNCTION: 0x006BC7F0
unsigned char CCCreature::Equip(CCItem *item, int slot, int weaponSet)
{
    CCItem *localItem = item;
    InventoryFlagScope guard(0x52);

    if (item->GetBaseItemType() == 7 && !item->defaultAmmo.Get())
    {
        DestroyMadeAmmo(weaponSet);
        ItemLocationKey primaryKey(0, 0, ItemLocationKeySlotSet(0, weaponSet));
        CCItem *primary = equipment.Get()->GetItemAt(primaryKey);
        ItemLocationKey secondaryKey(0, 0, ItemLocationKeySlotSet(1, weaponSet));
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
            __pragma(inline_depth()) InventoryFlagScope displacedFlags(0x10);
            SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup> &holder = inventory.Get()->backpack;
            move.MoveItemsTo(holder.Get());
        }
        if (localItem->GetBaseItemType() == 3 || localItem->GetBaseItemType() == 2 || localItem->GetBaseItemType() == 5)
        {
            ItemLocationKey ammoKey(0, 0, ItemLocationKeySlotSet(2, weaponSet));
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
                    if (g_clientExoApp->GetModule()->field_0x498 != 0)
                    {
                        TutorialControl *field_0x498 = g_clientExoApp->GetModule()->field_0x498;
                        field_0x498->SendEvent(0x42f, reinterpret_cast<CScriptEvent *>(move.key.slot));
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

// From src/Game/0x006BCC30_CCCreature_LoadEquipItemList.cpp
// FUNCTION: 0x006BCC30
void CCCreature::LoadEquipItemList(CResGFF *gff, unsigned int *gffStruct, bool replaceInventory)
{
    CCCreature *self = this;
    if (self->loading == 0)
    {
        char list[20];
        if (gff->GetList(list, (unsigned int *)gffStruct, "Equip_ItemList") == 1)
        {
            unsigned int count = gff->GetListCount(list);
            unsigned int i = 0;
            if (i < count)
            {
                do
                {
                    unsigned int structHandle;
                    gff->GetListElement(&structHandle, list, i);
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
                (*inventory.GetValueAddress())->LoadItemsFromTemplate(gff, (int)gffStruct);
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
        m.fn = (void *)EffectMatcher::TypeIs;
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

typedef Messages::Private::MemberFunctionMessageHandler<CCCreature, UnequipItemMessage, &CCCreature::HandleMessage>
    UnequipItemMessageHandler;

template <> inline UnequipItemMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCCreature::HandleMessage_UnequipItemMessage);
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
void CCCreature::ForScript_SetSoundSet(void *nameArg, int flag)
{
    ECBase::ECString *name = static_cast<ECBase::ECString *>(nameArg);
    if (soundSetName == *name)
    {
        return;
    }
    if (!soundSetName.empty())
    {
        SoundManager::Get()->UnloadProject(&soundSetName, 0);
    }
    soundSetName = *name;
    if (static_cast<unsigned char>(flag))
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
                unk969 = true;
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
                                soundSetData.InsertName(fxe, &res);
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

// FUNCTION: 0x006BD420
void CCCreature::RegisterHandler_UnequipItemMessage()
{
    UnequipItemMessageHandler *handler = new UnequipItemMessageHandler();
    if ((UnequipItemMessage::GetType::s_guard & 1) == 0)
    {
        UnequipItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        UnequipItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(StaticClassInfo(), &UnequipItemMessage::s_classInfo, handler);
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
        SetShownInRoom(room != 0 && static_cast<CRoom *volatile &>(room)->GetDarknessLevel() < DAT_00B58750);
    }
    unsigned count = meleeRings.rings.InlineSize();
    for (unsigned int i = 0; i < (unsigned int)count; ++i)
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
    MorphRef morph(*static_cast<MorphRef *>(appearance->GetHeadMorph(true)));
    ECBase::ECDynArray<ECString> &names = morph.Get()->tintFileNames;
    TintBlock blocks[12];
    for (unsigned i = 0; i < 12; ++i)
    {
        if (i < names.size() && !names[i].empty())
        {
            ECString name(names[i]);
            name.append(L".tnt");
            reinterpret_cast<TintFile *>(appearance)->Load(&blocks[i], &name);
        }
    }

    TintBlock::CopySkinColor(appearance, &blocks[1], &blocks[0]);
    TintBlock::CopySkinColor(appearance, &blocks[2], &blocks[0]);
    TintBlock::CopySkinColor(appearance, &blocks[3], &blocks[0]);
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
    ApplyTint(model, part, blocks[1]);
    ApplyFacialHairColor(appearance, model, &part, &blocks[10]);
    ApplyTattooTintParameters(model, &part, &blocks[6]);
    appearance->HeadPartName(&part, 1);
    ApplyTint(model, part, blocks[2]);
    appearance->tintBlock.operator=(blocks[2]);
    appearance->field0x128 = true;
    appearance->HeadPartName(&part, 2);
    ApplyTint(model, part, blocks[3]);
    ApplyFacialHairColor(appearance, model, &part, &blocks[11]);
    appearance->HeadPartName(&part, 3);
    ApplyTint(model, part, blocks[3]);
    appearance->HeadPartName(&part, 5);
    ApplyTint(model, part, blocks[3]);
    appearance->HeadPartName(&part, 4);
    ApplyTint(model, part, blocks[0]);
    CopyNeckTintToBody(appearance, model, &blocks[0]);
}

// From src/Game/0x006BDC70_CCCreature_BuildModel.cpp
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
            anim->SetFacingFromDirection((Vector3 *)&orientation, false);
            UpdateRoom();
            SetModelFlag0x80(1);
            pos.v = position.v;
            dir.v = orientation.v;
        }
        if ((unsigned char)input->GetModelKind(0) != 1 && CAppearance::IsCombatHumanoid(input->GetAppearanceType()))
        {
            anim->modelActivatedCallback = 0;
            anim->modelActivatedCallbackArg = 0;
            rebuild |= ReapplyGoreThreshold(input);
            unsigned int id = CGameObject_data.Get();
            anim->modelActivatedCallback = OnModelLoadedCallback;
            anim->modelActivatedCallbackArg = id;
        }
        if (rebuild == 1)
        {
            if (input->loaded == 1 && !preserve)
            {
                SetPosition(&pos, false);
                SetOrientation(&dir.v);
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
                unsigned int count = equipment.Get()->ItemLocation::GetItemCount();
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
                MovementUpdate info;
                info.area = 0;
                info.target = 0;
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
bool CCCreature::HandleMessage_EquipItemMessage(const EquipItemMessage &msg)
{
    CCItem *item = (CCItem *)g_clientExoApp->GetItemById(msg.itemId);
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
bool CCCreature::HandleMessage_SetSoundSetMessage(const SetSoundSetMessage &msg)
{
    ForScript_SetSoundSet(&const_cast<ECBase::ECString &>(msg.name), 0);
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
                    if (party && party->FindMemberWithinRange2D(&position.x, s_partyRangeSquared, &id))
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
int CCCreature::LoadFromStruct(void *saveStruct)
{
    Gff4::BlockRef *block = static_cast<Gff4::BlockRef *>(saveStruct);
    if (block->block)
    {
        SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
        const unsigned char loadingNow = proxy->importingHero;
        _ReadWriteBarrier();
        if (!loadingNow && !proxy->importingAppearanceOnly)
            spawnEventSent = 1;
        else
            spawnEventSent = 0;
        CCObject::LoadFromStruct(block);
        importance = -1;
        if (block->HasField(0x3f87) && !block->IsFieldUnset(0x3f87))
            importance = block->GetRawDword(0x3f87, reinterpret_cast<unsigned int *>(&importance));
        unsigned savedValue;
        if (block->HasField(0x3f4b))
        {
            unsigned char def = 0;
            unsigned char state = block->GetUInt8(0x3f4b, &def);
            if (state == 1 || state == 7)
                active = 1;
            if (state && g_clientExoApp->GetParty())
            {
                unsigned id = CGameObject_data.Get();
                g_clientExoApp->GetParty()->SetFollowerState(id, static_cast<signed char>(state));
                playerId = GetPlayer(g_clientExoApp)->GetPlayerId();
            }
        }
        if (block->HasField(0x3f97))
        {
            unsigned char def = 0;
            if (block->GetUInt8(0x3f97, &def) && g_clientExoApp->GetParty())
            {
                unsigned id = CGameObject_data.Get();
                g_clientExoApp->GetParty()->ForScript_AddNonPartyFollower(id);
            }
        }
        {
            if (combatantType == 0)
            {
                Gff4::Handle ref = block->GetReferenceField(0x3f51);
                Gff4::BlockRef data(0, 0, 0);
                if (ref.block)
                    data = *reinterpret_cast<const Gff4::BlockRef *>(
                        &reinterpret_cast<Gff4::BlockRef &>(ref).ResolveReference());
                else
                    data = block->GetStructField(0x3f51);
                if (data.block && stats.Get())
                    (*stats.GetValueAddress())->LoadFromStruct(&data);
                UpdateCanLevelUp();
            }
            if (HasTopDeathEffect(false) && GetHealth() > 0)
                SetCurrentHealth(0, 1);
            if (block->HasField(0x3f98))
            {
                savedValue = 0;
                unsigned id = CGameObject_data.Get();
                GetParty()->ForScript_SetFollowerSubState(id, block->GetRawDword(0x3f98, &savedValue));
                unsigned char def8 = 0;
                id = CGameObject_data.Get();
                GetParty()->ForScript_SetFollowerLocked(id, block->GetUInt8(0x3f99, &def8) != 0);
                def8 = 1;
                id = CGameObject_data.Get();
                GetParty()->ForScript_SetFollowPartyLeader(id, block->GetUInt8(0x3f9a, &def8) != 0);
            }
            if (block->HasField(0x41b5))
            {
                unsigned char def = 0;
                bool enabled = block->GetUInt8(0x41b5, &def) != 0;
                _ReadWriteBarrier();
                if (enabled)
                {
                    EnsurePartyTactics();
                    if (tactics.Get())
                        tactics.Get()->Load(block);
                }
            }
            {
                unsigned char def = (unsigned char)stealthMode;
                SetStealthEnabled(block->GetUInt8(0x4046, &def));
            }
            {
                unsigned def = groupId;
                ForScript_SetGroupId(block->GetRawDword(0x4043, &def));
            }
            {
                unsigned char def = isPlotGiver;
                SetPlotGiver(block->GetUInt8(0x4047, &def) != 0);
            }
            {
                unsigned char def = (unsigned char)ghost;
                ghost = block->GetUInt8(0x4053, &def);
            }
            if (block->HasField(0x4056))
            {
                unsigned char def = 0;
                isStatue = block->GetUInt8(0x4056, &def) != 0;
            }
            if (block->HasField(0x405a))
            {
                unsigned char def = 0;
                equippedItemsScaled = block->GetUInt8(0x405a, &def) != 0;
            }
            {
                unsigned char def = (unsigned char)trackable;
                trackable = block->GetUInt8(0x4049, &def);
            }
            if (block->HasField(0x404c))
            {
                unsigned char def = (unsigned char)GetRacialType();
                SetRacialType(block->GetUInt8(0x404c, &def));
            }
            if (block->HasField(0x404b))
            {
                unsigned char def = interactive;
                SetObjectInteractive(block->GetUInt8(0x404b, &def) != 0);
            }
            {
                unsigned char def = controllable;
                ForScript_SetControllable(block->GetUInt8(0x404a, &def) != 0);
            }
            if (block->HasField(0x4050))
            {
                Gff4::BlockRef list;
                block->GetStructListField(&list, 0x4050);
                if (list.block)
                {
                    unsigned count = list.GetListCount();
                    unsigned i = 0;
                    if (count > 0)
                    {
                        unsigned defClass = 0;
                        unsigned &defRank = savedValue;
                        defRank = 0;
                        do
                        {
                            const Gff4::BlockRef *__restrict element =
                                static_cast<const Gff4::BlockRef *>(list.GetStructListElement(&Gff4::BlockRef(), i));
                            Gff4::BlockRef data = *element;
                            unsigned classId = data.GetRawDword(0x4051, &defClass);
                            unsigned classRank = data.GetRawDword(0x4052, &defRank);
                            ForScript_SetClassRank(classId, classRank);
                            ++i;
                        } while (i < count);
                    }
                }
            }
            equipment.Get()->Load(block);
            inventory.Get()->Load(block);
            bodyBagId = block->GetRawDword(0x40d8, &bodyBagId);
            {
                unsigned def = rank.Get();
                unsigned value = block->GetRawDword(0x40e4, &def);
                rank.Set(value);
            }
            if (block->HasField(0x3f7e))
                treasureCategory = block->GetRawDword(0x3f7e, reinterpret_cast<unsigned int *>(&treasureCategory));
            if (block->HasField(0x3fc0))
            {
                Gff4::BlockRef list = block->GetStructField(0x3fc0);
                appearance->LoadFromStruct(&list);
            }
        }
        if (block->HasField(0x4238))
            soundSetName_988 = block->GetStringById(0x4238, soundSetName);
        if (block->HasField(0x4237))
        {
            ECBase::ECString name = block->GetStringById(0x4237, soundSetName);
            ForScript_SetSoundSet(&name, 0);
        }
        if (block->HasField(0x3fcc))
        {
            float value = ReadPortraitFloat(*block, 0x3fcc);
            (*portraitProperties.GetValueAddress())->f58 = value;
        }
        if (block->HasField(0x3fcd))
        {
            float value = ReadPortraitFloat(*block, 0x3fcd);
            (*portraitProperties.GetValueAddress())->f5c = value;
        }
        if (block->HasField(0x3fd0))
        {
            float value = ReadPortraitFloat(*block, 0x3fd0);
            (*portraitProperties.GetValueAddress())->f60 = value;
        }
        if (block->HasField(0x3fd1))
        {
            float value = ReadPortraitFloat(*block, 0x3fd1);
            (*portraitProperties.GetValueAddress())->f64 = value;
        }
        if (block->HasField(0x3fd2))
        {
            float value = ReadPortraitFloat(*block, 0x3fd2);
            (*portraitProperties.GetValueAddress())->f68 = value;
        }
        if (block->HasField(0x3fce))
        {
            union {
                unsigned bits;
                float value;
            } def;
            def.bits = 0;
            (*portraitProperties.GetValueAddress())->portraitTint.Set(block->GetFloat(0x3fce, def.value));
        }
        if (block->HasField(0x3fcf))
        {
            float value = ReadPortraitFloat(*block, 0x3fcf);
            (*portraitProperties.GetValueAddress())->expressionTime = value;
        }
        {
            unsigned char def = canChangeEquipment.Get();
            canChangeEquipment.Set(block->GetUInt8(0x404f, &def) != 0);
        }
        if (block->HasField(0x4055))
        {
            unsigned char def = showAsAllyOnMap.Get();
            bool value = block->GetUInt8(0x4055, &def) != 0;
            showAsAllyOnMap.Set(value);
        }
        if (block->HasField(0x4057))
        {
            Gff4::BlockRef list;
            block->GetStructListField(&list, 0x4057);
            if (list.block)
            {
                unsigned &count = savedValue;
                count = list.GetListCount();
                unsigned i = 0;
                if (count > 0)
                {
                    short def = 0;
                    ECBase::ECDynArray<SmartData::Attribute<short> > *headers = minimizedSkillHeaders.GetValueAddress();
                    do
                    {
                        const Gff4::BlockRef *__restrict element =
                            static_cast<const Gff4::BlockRef *>(list.GetStructListElement(&Gff4::BlockRef(), i));
                        Gff4::BlockRef data = *element;
                        short value = data.GetUInt16(0x4059, &def);
                        {
                            SmartData::Attribute<short> header(value);
                            headers->push_back(header);
                        }
                        ++i;
                    } while (i < count);
                }
            }
        }
        if (block->HasField(0x4058))
        {
            Gff4::BlockRef list;
            block->GetStructListField(&list, 0x4058);
            if (list.block)
            {
                unsigned &count = savedValue;
                count = list.GetListCount();
                unsigned i = 0;
                if (count > 0)
                {
                    short def = 0;
                    ECBase::ECDynArray<SmartData::Attribute<short> > *headers =
                        minimizedTalentHeaders.GetValueAddress();
                    do
                    {
                        const Gff4::BlockRef *__restrict element =
                            static_cast<const Gff4::BlockRef *>(list.GetStructListElement(&Gff4::BlockRef(), i));
                        Gff4::BlockRef data = *element;
                        short value = data.GetUInt16(0x4059, &def);
                        {
                            SmartData::Attribute<short> header(value);
                            headers->push_back(header);
                        }
                        ++i;
                    } while (i < count);
                }
            }
        }
        proxy = g_clientExoApp->saveLoadProxy;
        if (!proxy->importingHero && !proxy->importingAppearanceOnly && block->HasField(0x405b))
            heartbeatPeriod = block->GetFloat(0x405b, heartbeatPeriod);
        if (block->HasField(0x405d) && !block->IsFieldUnset(0x405d))
        {
            Math::Vector4f def;
            def.x = roamCenter.x;
            def.y = roamCenter.y;
            def.z = roamCenter.z;
            roamCenter.v = static_cast<Math::Vector4f *>(block->ReadVector3ById(&Math::Vector4f(), 0x405d, &def))->v;
        }
        if (block->HasField(0x405c) && !block->IsFieldUnset(0x405c))
        {
            float def = roamDistance;
            roamDistance = block->GetFloat(0x405c, def);
        }
        if (block->HasField(0x405e) && !block->IsFieldUnset(0x405e))
        {
            void *const def = 0;
            ECBase::ECString name = block->GetStringById(0x405e, *reinterpret_cast<const ECBase::ECString *>(&def));
            if (!name.empty())
            {
                creaturePoolRef.Ensure(name);
                if (block->HasField(0x405f))
                {
                    unsigned def = 0;
                    creaturePoolRef.SetAvailable(block->GetUInt8(0x405f, (unsigned char *)&def) != 0);
                }
            }
        }
        if (block->HasField(0x4060) && !block->IsFieldUnset(0x4060))
        {
            unsigned def = 0;
            noPermanentDeath = block->GetUInt8(0x4060, (unsigned char *)&def);
        }
        if (block->HasField(0x4061) && !block->IsFieldUnset(0x4061))
        {
            unsigned int def = 0;
            decayTime = block->GetRawDword(0x4061, &def);
        }
        return 1;
    }
    spawnEventSent = 0;
    return 0;
}

// From src/Game/0x006BF710_CCCreature_ApplySpawnDead.cpp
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
        {
            int key[2] = {0, 4};
            result = vars->ForScript_GetLocalInt((const ScriptVariableKey *)key);
        }
        switch (result)
        {
        case -1: {
            immediate = 1;
            RemoveDeathEffects();
            EffectMatcherVector filter(&EffectMatcher::TypeIs, 0x415, false);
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

// From src/Game/0x006BF8A0_CCCreature_GetKillerDeathAnimation.cpp
// Keep the typed matcher vector destructors out of line in this translation unit.
template __declspec(noinline) __declspec(nothrow) std::vector<EffectMatcher>::~vector();

template __declspec(noinline) __declspec(nothrow) std::vector<CGameEffect *>::~vector();

struct KillerDeathMatcher : EffectMatcher
{
    int padding;
    ~KillerDeathMatcher()
    {
        _ReadWriteBarrier();
    }
};

struct KillerDeathMatchers
{
    int storage[sizeof(EffectMatcherVector) / sizeof(int)];
    EffectMatcherVector *get()
    {
        return (EffectMatcherVector *)storage;
    }
    __forceinline KillerDeathMatchers(unsigned int n)
    {
        get()->EffectMatcherVector::EffectMatcherVector(n);
    }
    __forceinline KillerDeathMatchers(void *fn, int type, bool flag)
    {
        this->KillerDeathMatchers::KillerDeathMatchers(0);
        KillerDeathMatcher m;
        m.fn = fn;
        m.arg = type;
        m.flag = flag;
        get()->push_back(m);
    }
    ~KillerDeathMatchers()
    {
        static_cast<std::vector<EffectMatcher> *>(get())->~vector();
    }
};

// FUNCTION: 0x006BF8A0
int CCCreature::GetKillerDeathAnimation()
{
    int result = 0;
    ECBase::ECDynArray<CGameEffect *> list(0);
    {
        KillerDeathMatchers matchers((void *)&EffectMatcher::TypeIs, 7, false);
        CollectEffects(&list, matchers.get(), true);
    }
    if (list.RawFirst() != 0)
    {
        int n = (int)(list.RawLast() - list.RawFirst());
        if (n != 0)
        {
            CGameEffect **p = ((unsigned int)n > 0) ? list.RawFirst() : &ECBase::ECDynArray<CGameEffect *>::s_default;
            unsigned id = ((unsigned int *)*p)[0x40 / 4];
            CClientExoApp *app = g_clientExoApp;
            CCCreature *creature = app->GetCreatureById(id);
            if (creature != 0)
            {
                CombatTreeSetRecord record = creature->combatData->GetCombatTreeSetRecord();
                int w = record.weaponSet;
                if (w == CCCombatData::s_weaponSetWS.styleId || w == CCCombatData::s_weaponSetOW.styleId)
                {
                    result = 0x16c;
                }
                else if (w == CCCombatData::s_weaponSetTW.styleId)
                {
                    result = 0x16d;
                }
                else if (w == CCCombatData::s_weaponSetDW.styleId)
                {
                    result = 0x16e;
                }
            }
        }
    }
    return result;
}

// From src/Core/0x006BF9F0_ECBase_ECString_AssignInt.cpp
// FUNCTION: 0x006BF9F0
void __cdecl ECBase::ECString::AssignInt(int value, ECString *out)
{
    std::wstringstream stream;
    stream << (unsigned __int64)(__int64)value;
    out->Assign(stream.str().c_str());
}

// The value getter is the shared out-of-line 0x0053CC40; its body in this unit
// shapes GetText's register use.
template <>
inline __declspec(noinline) GUI::DragData *SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup>::Get()
    const throw()
{
    return this->value;
}

// From src/Data/0x006BFB00_SmartData_Attribute_GetText.cpp
// FUNCTION: 0x006BFB00
template <> ECBase::ECString SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup>::GetText()
{
    ECBase::ECString result;
    ECBase::ECString::AssignInt(reinterpret_cast<int>(Get()), &result);
    return result;
}

typedef Messages::Private::MemberFunctionMessageHandler<CCCreature, EquipItemMessage, &CCCreature::HandleMessage>
    EquipItemMessageHandler;

template <> inline EquipItemMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCCreature::HandleMessage_EquipItemMessage);
}

// FUNCTION: 0x006BFB80
void CCCreature::RegisterHandler_EquipItemMessage()
{
    EquipItemMessageHandler *handler = new EquipItemMessageHandler();
    if ((EquipItemMessage::GetType::s_guard & 1) == 0)
    {
        EquipItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        EquipItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(StaticClassInfo(), &EquipItemMessage::s_classInfo, handler);
}

typedef Messages::Private::MemberFunctionMessageHandler<CCCreature, SetSoundSetMessage, &CCCreature::HandleMessage>
    SetSoundSetMessageHandler;

template <> inline SetSoundSetMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCCreature::HandleMessage_SetSoundSetMessage);
}

// FUNCTION: 0x006BFC00
void CCCreature::RegisterHandler_SetSoundSetMessage()
{
    SetSoundSetMessageHandler *handler = new SetSoundSetMessageHandler();
    if ((SetSoundSetMessage::GetType::s_guard & 1) == 0)
    {
        SetSoundSetMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetSoundSetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(StaticClassInfo(), &SetSoundSetMessage::s_classInfo, handler);
}

// From src/Game/0x006BFC80_CCCreature_OnAnimEventDeathblowDieMerge.cpp
// FUNCTION: 0x006BFC80
bool CCCreature::OnAnimEventDeathblowDieMerge(void *animEvent)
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

static __forceinline void SetEmptyHeraldry(AnimBase *sink, const ECBase::ECString &name)
{
    sink->SetHeraldryMap(0, const_cast<ECBase::ECString *>(&name));
}

// FUNCTION: 0x006BFCD0
bool __cdecl CAppearance::SetupHeadParts(void *appearance, AnimBase *sink)
{
    CAppearance *a = (CAppearance *)appearance;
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
        sink->ApplyMaterialOverrides(&parts);
        SetEmptyHeraldry(sink, L"");
        ECBase::ECString mask = a->GetBodyTintMaskFile();
        if (!sink->SetTintMask(&mesh, &mask) || !sink->AddModelByName(&mesh, &body))
            return false;
        break;
    }
    case 4: {
        sink->ApplyMaterialOverrides(&parts);
        SetEmptyHeraldry(sink, L"");
        ECBase::ECString mask = a->GetBodyTintMaskFile();
        if (mask.size() > 0)
        {
            sink->SetTintMask(&mesh, &mask);
            sink->AddModelByName(&mesh, &body);
        }
        Multithreading::SynchSafePointer<GraphicsStructures::Morph> morph(
            *static_cast<Multithreading::SynchSafePointer<GraphicsStructures::Morph> *>(a->GetHeadMorph(true)));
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
            a->tintBlock.operator=(eye);
            a->field0x128 = 1;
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
        sink->ApplyMaterialOverrides(&parts);
        SetEmptyHeraldry(sink, L"");
        Multithreading::SynchSafePointer<GraphicsStructures::Morph> morph(
            *static_cast<Multithreading::SynchSafePointer<GraphicsStructures::Morph> *>(a->GetHeadMorph(true)));
        if (!morph.target)
        {
            ECBase::ECString part;
            a->HeadPartName(&part, 0);
            sink->AddModelByName(&part, &body);
            a->HeadPartName(&part, 1);
            sink->AddModelByName(&part, &eye);
            a->tintBlock.operator=(eye);
            a->field0x128 = 1;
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
            anim->SetFacingFromDirection((Vector3 *)&orientation, false);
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
        if (GetModelLodLevel() < 2 && appearance != 0 && appearance->field0x128 != 0)
        {
            ECBase::ECString headPart;
            appearance->HeadPartName(&headPart, 1);
            AnimBase *anim2 = GetAnimation();
            if (anim2 != 0)
            {
                anim2->AddModelByName(&headPart, &appearance->tintBlock);
            }
        }
        syncAlign.RefreshWithPartner();
        handItemStealthDirty = 1;
    }
    ApplyFade(true);
}

// From src/Game/0x006C06F0_CCCreature_ReadFields.cpp
// FUNCTION: 0x006C06F0
int CCCreature::ReadFields(CResGFF *gff, unsigned int *structHandle, unsigned int flagsIn)
{
    int success;
    unsigned int flags = flagsIn;
    CCObject::ReadFields(gff, structHandle, flags);
    importance = gff->ReadFieldINT(structHandle, "Importance", &success, importance);
    appearance->ReadFields(gff, structHandle, (void *)flags);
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
    if (gff->GetFieldType(structHandle, (unsigned int)"SoundSet", -1) == 0xb)
    {
        ResRef ref = gff->ReadFieldCResRef(structHandle, "SoundSet", &success, CResRef(""));
        if (success != 0)
        {
            if (((CResRef *)&ref)->IsNotEmpty())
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
    unsigned char ct = static_cast<unsigned char>(charType);
    SetIsPlayerCharacter(gff->ReadFieldBYTE(structHandle, "CharType", &success, ct));
    unsigned char selectable = static_cast<unsigned char>(interactive);
    unsigned char sel = gff->ReadFieldBYTE(structHandle, "IsSelectable", &success, selectable);
    SetObjectInteractive(sel != 0);
    SetPlotGiver(gff->ReadFieldBYTE(structHandle, "IsPlotGiver", &success, isPlotGiver) != 0);
    trackable = gff->ReadFieldINT(structHandle, "Trackable", &success, trackable);
    unsigned char wd = static_cast<unsigned char>(combatData->templateWeaponsDrawn);
    combatData->templateWeaponsDrawn = gff->ReadFieldBYTE(structHandle, "WeaponsDrawn", &success, wd) != 0;
    int sm = gff->ReadFieldBYTE(structHandle, "StealthMode", &success, (unsigned char)stealthMode);
    SetStealthEnabled(sm);
    stealthRadius = gff->ReadFieldFLOAT(structHandle, "StealthRadius", &success, stealthRadius);
    LoadEquipItemList(gff, structHandle, true);
    int dialogSuccess = 0;
    ResRef dlgRes = gff->ReadFieldCResRef(structHandle, "DialogResRef", &dialogSuccess, (const CResRef &)resRef);
    if (dialogSuccess != 0)
    {
        ((CResRef &)resRef).CopyLowered((const CResRef &)dlgRes);
        dialogNotEmpty = ((CResRef &)resRef).IsNotEmpty() != 0;
    }
    if (flags == 2)
    {
        ApplySpawnDead();
        ChooseAmbientIdle();
    }
    return 1;
}

// FUNCTION: 0x006C0BF0
bool CCCreature::OnAnimationEvent(void *animationEvent, bool skip)
{
    AnimEvent *event = static_cast<AnimEvent *>(animationEvent);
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
            RaiseAbilityImpact(static_cast<CScriptEvent *>(animationEvent));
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

// From src/Game/0x006C0DE0_BuildAppearanceModel.cpp
// FUNCTION: 0x006C0DE0
bool BuildAppearanceModel(CAppearance *appearance, AnimBase *anim, bool mode, unsigned id)
{
    appearance->field0x128 = 0;
    if (g_clientExoApp && g_clientExoApp->saveGame && g_clientExoApp->GetCreatureById(id) &&
        g_clientExoApp->GetCreatureById(id)->charType == 1 &&
        !static_cast<Multithreading::SynchSafePointer<void> *>(appearance->GetHeadMorph(true))->target)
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
                    Multithreading::SynchSafePointer<void> morph(builder.TakeMorph());
                    if (morph.target)
                        appearance->morphRef = morph;
                }
                delete[] data;
            }
        }
    }
    ECBase::ECDynArray<ECBase::ECString> names(0);
    ECBase::ECString name;
    int modeArg = *reinterpret_cast<const int *>(&mode);
    switch (appearance->GetModelKind(0))
    {
    case 1:
    case 2:
        name = appearance->PartModelName(255, 0, true);
        if (!name.size())
            return false;
        names.push_back(name);
        if (!AnimBase::LoadAppearanceModels(anim, &names, id, modeArg, appearance))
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
        if (!AnimBase::LoadAppearanceModels(anim, &names, id, modeArg, appearance))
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
            if (!AnimBase::LoadAppearanceModels(anim, &names, id, modeArg, appearance))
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

// FUNCTION: 0x006C1310
void CCCreature::RegisterMessageHandlers()
{
    CCCreature *self = (CCCreature *)MessageRegistry::Get();
    self->RegisterHandler_AcquireItemMessage();
    self = (CCCreature *)MessageRegistry::Get();
    self->RegisterHandler_AcquireAllItemsMessage();
    self = (CCCreature *)MessageRegistry::Get();
    self->RegisterHandler_DropItemMessage();
    self = (CCCreature *)MessageRegistry::Get();
    self->RegisterHandler_EquipItemMessage();
    self = (CCCreature *)MessageRegistry::Get();
    self->RegisterHandler_UnequipItemMessage();
    self = (CCCreature *)MessageRegistry::Get();
    self->RegisterHandler_SwitchWeaponSetMessage();
    self = (CCCreature *)MessageRegistry::Get();
    self->RegisterHandler_SwitchWeaponSetNowMessage();
    self = (CCCreature *)MessageRegistry::Get();
    self->RegisterHandler_DisplayFloatyMessage();
    self = (CCCreature *)MessageRegistry::Get();
    self->RegisterHandler_SetQuickslotMessage();
    self = (CCCreature *)MessageRegistry::Get();
    self->RegisterHandler_SetSoundSetMessage();
    self = (CCCreature *)MessageRegistry::Get();
    self->RegisterHandler_PlaySoundSetEntryMessage();
    self = (CCCreature *)MessageRegistry::Get();
    self->RegisterHandler_HideAbilityHeaderMessage();
    self = (CCCreature *)MessageRegistry::Get();
    self->RegisterHandler_ShowAbilityHeaderMessage();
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

// From src/Game/0x006C13E0_CCCreature_RegisterClass.cpp
// FUNCTION: 0x006C13E0
void CCCreature::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        CCCreature::RegisterMessageHandlers();
    }
}

bool BuildAppearanceModel(CAppearance *appearance, AnimBase *anim, bool mode, unsigned id); // 0x006C0DE0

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
            unsigned int row = ((CAppearance *volatile &)requested)->appearanceType;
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
        return BuildModel((CAppearance *volatile &)requested, changed, rebuild, flag);
    return true;
}

// From src/Game/0x006C16E0_CCCreature_OnItemEquipped.cpp
// FUNCTION: 0x006C16E0
void CCCreature::OnItemEquipped(CCItem *item, int slot)
{
    if (!item)
        return;
    if (item->IsTwoHanded())
    {
        Equipment *eq = equipment.Get();
        CCItem *other = eq->slots.ItemIn(1);
        if (other)
            Unequip(other);
    }
    if (slot == ScriptConst::INVENTORY_SLOT_OFFHAND)
    {
        Equipment *eq = equipment.Get();
        CCItem *other = eq->slots.ItemIn(0);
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
        static_cast<SEffectsHolder *>(item)->ApplyAllEffects(false);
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

// From src/Game/0x006C19F0_CCCreature_OnItemUnequipped.cpp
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
        static_cast<SEffectsHolder *>(item)->RemoveAllEffects();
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

// From src/Game/0x006C1BF0_CCCreature_RebuildAppearanceFromEquipment.cpp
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
int CCCreature::LoadAppearance(int a, int b, int c, int d)
{
    union {
        int i;
        bool flag;
    } fb, fc, fd;
    fb.i = b;
    fc.i = c;
    fd.i = d;
    SetAppearance(reinterpret_cast<CAppearance *>(a), fb.flag, fc.flag, fd.flag);
    return 1;
}

// From src/Game/0x006C1E30_CCCreature_ForScript_LoadItemsFromTemplate.cpp
static __forceinline void *LoadItemsResourceAddress(const CResRef &resource)
{
    return const_cast<CResRef *>(&resource);
}

// FUNCTION: 0x006C1E30
void CCCreature::ForScript_LoadItemsFromTemplate(void *resref, bool param_2)
{
    CExoGFF *gff = new CExoGFF(LoadItemsResourceAddress(*static_cast<const ECBase::ECString *>(resref)), 0x7eb);
    int loaded = *(volatile int *)&gff->loaded;
    if (loaded != 0)
    {
        bool saved = modelBuildAllowed;
        modelBuildAllowed = false;
        ECBase::ECDynArray<CCItem *> v(0);
        equipment.Get()->AppendItemsTo(&v);
        for (unsigned int i = 0; i < v.Count(); ++i)
        {
            CCItem **p = &v.ElementAt(i);
            _ReadBarrier();
            (*p)->ForScript_DestroyObject(0);
        }
        int inv = *(volatile int *)&param_2;
        if ((unsigned char)inv)
        {
            ECBase::ECDynArray<CCItem *> w(0);
            inventory.Get()->AppendItemsTo(&w);
            for (unsigned int i = 0; i < w.Count(); ++i)
            {
                CCItem **p = &w.ElementAt(i);
                _ReadBarrier();
                (*p)->ForScript_DestroyObject(0);
            }
        }
        unsigned int root;
        gff->GetRootStruct(&root);
        LoadEquipItemList(gff, &root, *(bool *)&inv);
        *(volatile bool *)&modelBuildAllowed = saved;
        CAppearance *app = *(CAppearance *volatile *)&appearance;
        SetAppearance(app, false, false, true);
    }
    delete gff;
}

// From src/Game/0x006C2010_CCCreature_OnCreated.cpp
// FUNCTION: 0x006C2010
void CCCreature::OnCreated(int gffStruct)
{
    if (&scriptVariables != 0)
    {
        struct
        {
            int a, b;
        } key;
        key.a = 0;
        key.b = 0xb;
        bool hasLocal = scriptVariables.ForScript_GetLocalInt((const ScriptVariableKey *)&key) != 0;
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
    LoadAppearance((int)ap, (int)gffStruct, 0, 1);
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
    if (flag != isPlotGiver)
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

extern const float DAT_00B0F268 = 1.0f;
const float CCCreature::s_wieldBodyOverlayWeight = 0.05f;
extern const float g_defaultCreatureHeight = 1.75f;
const float CCCreature::s_partyRangeSquared = 2500.0f;
