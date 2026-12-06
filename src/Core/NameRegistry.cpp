// The original translation unit of the object 0x00A32240..0x00A32B50 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"

#define NOMINMAX

#include "VC8StringOperations.h"
#include "NameRegistry.h"

// Only the destructor needs the complete block and its Bucket array.
struct NameRegistry::Block
{
    Bucket items[0x1000];
    Block *next;
    ~Block()
    {
    }
};

namespace ECMemory
{
void __cdecl Free(void *p);

}

void __stdcall __ehvec_dtor(void *ptr, unsigned int size, int count, void(__thiscall *dtor)(void *));

#include "WeaponSetRecord.h"
#include "CombatTreeSetRecord.h"
#include "CCCombatData.h"
#include "CClientExoApp.h"
#include "CCItem.h"
#include "CCObject.h"
#include "CGameEffect.h"
#include "Equipment.h"
#include "StringPairEntry.h"
#include "ThreatEntry.h"
#include "ECBase/ECDynArrayOps.h"
#include "ECBase/ECStringHashParams.h"
#include "Gff4/FieldIds.h"
#include "Math/Vector3f.h"
#include "EffectVectorStorage.h"
#include "Graphics/IRenderableNode.h"
#include "CCCreature.h"
#include "CCreatureAttribute.h"
#include "GdaTables.h"
#include "FloatyLayer.h"
#include "ECBase/ECString.h"
#include "Physics/PhysicsControllerCapsule.h"
#include "Physics/SCtrlCapsuleDesc.h"
#include "Physics/IPhysicsController.h"
#include "GameModeController.h"
#include "ScriptVariableKey.h"
#include "Math/Float4.h"
#include "CDataArrays.h"
#include "CItem.h"
#include "CAppearance.h"
#include "SEffectsHolder.h"
#include "CCCreatureStats.h"
#include "SmartData/Attribute.h"
#include "AnimBase.h"
#include "CResRef.h"
#include "CSCommandHandler.h"
#include "OnlineFeatures.h"
#include "CNetLayer.h"
#include "Messages/ClassInfo.h"
#include "CastRecord.h"
#include "VfxManager.h"
#include "PartyTactics.h"
#include "Graphics/IAnimatableNode.h"
#include "TwoDimArrayCache.h"
#include "SetQuickslotMessage.h"
#include "SwitchWeaponSetMessage.h"
#include "SwitchWeaponSetNowMessage.h"
#include "GameMode.h"
#include "CommandParameterBlock.h"
#include "SaveGame.h"
#include "PortraitProperties.h"
#include "Angle.h"
#include "Notifications.h"
#include "Abilities.h"
#include "FormPackage.h"
#include "AnimationEvent.h"
#include "ShowAbilityHeaderMessage.h"
#include "MinimizedAbilityHeaderList.h"
#include "Physics/PhysicsScene.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/MaterialObjectInstance.h"
#include "ECResMan/TypeList.h"
#include "PlayerSteering.h"
#include "ClassRank.h"
#include "CProjectile.h"
#include "CProjectileManager.h"
#include "ExploredAreaMap.h"
#include "Eclipse/IGraphicsInternal.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "Conversation.h"
#include "EclipseGame.h"
#include "CCPlaceable.h"
#include "AttackRecordList.h"
#include "CCArea.h"
#include "SlotItemLocation.h"
#include "ScriptVariableTable.h"
#include "CRules.h"
#include "ResRef.h"
#include "CExoGFF.h"
#include "GameModeDialog.h"
#include "MovementPath.h"
#include "GroupHostility.h"
#include "ObjectTimer.h"
#include "Clock.h"
#include "CameraRig.h"
#include "AIMaster.h"
#include "CScriptEvent.h"
#include <math.h>
#include "Inventory.h"
#include "CCParty.h"
#include <xmmintrin.h>
#include "Quaternion.h"
#include "Graphics/IBaseObject.h"
#include "MeleeRings.h"
#include "AppearanceCache.h"
#include "Location.h"
#include "Pathfinding/World.h"
#include "MovementAnimController.h"
#include "Backpack.h"
#include "AnimBaseWield.h"
#include "ItemMove.h"
#include "CTlkTable.h"
#include "Math/Vector4f.h"
#include "Math/Matrix4x4f.h"
#include "Physics/PhysicsActor.h"
#include "DisplayFloatyMessage.h"
#include "CClientOptions.h"
#include "MeleeRing.h"
#include "ItemRepository.h"
#include "Money.h"
#include "ItemLocation.h"
#include "dao_vc8_intrin.h"
#include "SubActionProgress.h"
#include "CreatureProperties.h"
#include "CreatureProperty.h"
#include <stdlib.h>
#include "ECStack.h"
#include "Command.h"
#include <utility>
#include "CurrentActionQueue.h"
#include "SubAction.h"
#include <dao_x87.h>
#include "Math/Vector3.h"
#include "CCAreaOfEffectObject.h"
#include "CAmbientDialogManager.h"
#include "AnimModelLods.h"
#include "GraphicsStructures/Object.h"
#include "Physics/ISimulatable.h"
#include "Physics/PhysicsObject.h"
#include "Physics/RigidBodyPrototype.h"
#include <windows.h>
#include "InputModes.h"
#include "EffectsHolder.h"
#include "SoundManager.h"
#include "AttackRecord.h"
#include "Graphics/IAnimatable.h"
#include "GraphicsStructures/ObjectNode.h"
#include <string.h>
#include "AcquireAllItemsMessage.h"
#include "ItemPossessor.h"
#include "GUI/InvokeCallbackMessage.h"
#include "LoadVFXTask.h"
#include "CWalkHitInfo.h"
#include "MessageRegistry.h"
#include "AcquireItemMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SoundEmitter.h"
#include "Combat.h"
#include "CSSubActionHandler.h"
#include "C2DASource.h"
#include "ItemIteratorHandle.h"
#include "ItemIteratorImpl.h"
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
#include "EffectGUIInfo.h"
#include "EffectMatcherVector.h"
#include "EffectList.h"
#include "HideAbilityHeaderMessage.h"
#include "TintBlock.h"
#include "Graphics/MaterialObject.h"
#include "StringHandlePair.h"
#include "LodManager.h"
#include "VisualEffectParams.h"
#include "TutorialControl.h"
#include "Game/ScriptConstants.h"
#include "LookAt.h"
#include "PortraitRenderer.h"
#include "SaveLoadProxy.h"
#include "GraphicsStructures/MorphBuilderXML.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Gff4/BlockRef.h"
#include "CCPlayer.h"
#include "SubActions.h"
#include "CRoom.h"
#include "SoundEventInstance.h"
#include "Math/Sphere.h"
#include "Journal.h"

template __declspec(noinline) void std::vector<int>::push_back(const int &);

template __declspec(noinline) std::list<void *>::size_type std::list<void *>::size() const;

extern CClientExoApp *g_clientExoApp;

int __cdecl rand();

__forceinline void UpdateSurfaceRow(CClientExoApp *app, CCArea *area, Math::Vector4f &local, unsigned char &surfaceRow)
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

static const volatile float roomVisibilityThreshold = 0.7f;

EffectGUIInfo *FindInListByAttribute0x58(int id, ECBase::ECDynArray<EffectGUIInfo *> *list);

extern int g_timeBeforeDecay;

extern CRules *g_rules;

class CCCreatureStats;

class CCParty;

extern AppearanceCache g_appearanceCache;

extern ECBase::ECString g_emptyString;

bool AttachWeaponPart(AnimBaseWield *param_1, CAppearance *param_2, unsigned char param_3,
                      unsigned char param_4); // 0x006A1350 (no header yet)

extern CTlkTable *g_tlkTable;

extern const bool DAT_00AF1111;

extern const bool DAT_00AF1110;

extern CClientOptions *g_ClientOptions;

class ItemLocation;

extern CRules *g_rules; // 0x00C1D090 (no header declares it)

class CCItem;

class CCCreature;

class CreatureProperties;

template __declspec(noinline) std::pair<std::list<Command *>::iterator, bool>::pair();

template __declspec(noinline) std::pair<std::list<SubAction *>::iterator, bool>::pair();

template __declspec(noinline) void std::_Tree<
    std::_Tset_traits<int, std::less<int>, std::allocator<int>, true> >::clear();

// The input mode names are the caller's temporaries (no /GS buffer cookie, as
// the original): inline helpers taking them by const reference (AGENTS.md's
// string rules).
__forceinline void PushInputMode(const ECBase::ECString &name)
{
    static_cast<InputModes *>(InputModes::Get())->Push(&name);
}

__forceinline void PopInputMode(const ECBase::ECString &name)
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

extern unsigned int g_inventoryFlags;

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

__forceinline unsigned int CreatureOwnerId(CCCreature *c)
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

__forceinline int GetLocal(ScriptVariableTable *sb)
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
struct ScopedVisualEffectParams
{
    VisualEffectParams value;
    __forceinline ScopedVisualEffectParams()
    {
        value.tint = 0;
        value.scale = 1.0f;
    }
    __forceinline ~ScopedVisualEffectParams()
    {
        value.ReleaseTint();
    }
};

} // namespace

__forceinline float TiltAbs(float v)
{
    return fabsf(v);
}

template __declspec(noinline) bool std::vector<CCItem *>::empty() const;

#include "NameRegistry/Bucket.h"
#include "NameRegistry/EntryBC.h"
#include "Resources.h"
#include "NameRegistry/Node.h"
#include "INetLayer.h"

// Called out of line in the exe (dev/compiler_tips.md, "Template members called out of line").
template __declspec(noinline) void std::vector<void *>::_Tidy();

// From src/Core/0x00A32240_NameRegistry_Entry44_Entry44.cpp
// FUNCTION: 0x00A32240
NameRegistry::Entry44::~Entry44()
{
}

// From src/Core/0x00A322A0_NameRegistry_Entry40_Entry40.cpp
// FUNCTION: 0x00A322A0 NameRegistry::Entry40::~Entry40

// From src/Core/0x00A32300_NameRegistry_HashName.cpp
// FUNCTION: 0x00A32300
unsigned NameRegistry::HashName(unsigned short *name)
{
    unsigned *table = hashTable;
    if (table != 0 && name != 0)
    {
        unsigned h = 0;
        unsigned len = (unsigned)wcslen((const wchar_t *)name);
        unsigned i = 0;
        if (len != 0)
        {
            do
            {
                h = (table[name[i]] ^ h) + 0x200 + i;
                ++i;
            } while (i < len);
        }
        return h;
    }
    return 0;
}

// From src/Core/0x00A32360_NameRegistry_Bucket_Bucket.cpp
// FUNCTION: 0x00A32360
NameRegistry::Bucket::~Bucket()
{
    NameRegistry::Bucket *self = this;
    NameRegistryString *p = self->text4;
    if (p != 0)
    {
        p->~ECString();
        ::operator delete(p);
        self->text4 = 0;
    }
}

// From src/Core/0x00A323E0_NameRegistry_EntryBC_EntryBC.cpp
// FUNCTION: 0x00A323E0
NameRegistry::EntryBC::~EntryBC()
{
    if (p8c)
        delete p8c;
    if (p90)
        delete[] p90;
    if (p94)
        delete p94;
    if (p98)
        delete p98;
    if (p9c)
        delete p9c;
    if (pa0)
        delete[] pa0;
    if (pa4)
        delete pa4;
    if (pa8)
        delete pa8;
}

// FUNCTION: 0x00A32510
NameRegistry::Node::~Node()
{
    Resources *r = res;
    if (r != 0)
    {
        r->Release();
        ::operator delete(r);
    }
}

// From src/Core/0x00A32580_NameRegistry_HashName.cpp
// FUNCTION: 0x00A32580
unsigned NameRegistry::HashName(NameRegistryString *name)
{
    unsigned *t = this->table;
    if (t == 0)
    {
        return 0;
    }
    unsigned h = 0;
    unsigned n = name->size();
    const unsigned short *s = (const unsigned short *)name->c_str();
    for (unsigned i = 0; i < n; ++i)
    {
        h = (t[s[i]] ^ h) + 0x200 + i;
    }
    return h;
}

// From src/Core/0x00A325D0_NameRegistry_RemoveEntry.cpp
// FUNCTION: 0x00A325D0
int NameRegistry::RemoveEntry(int kind, int index)
{
    unsigned hash = 0;
    if (kind == 1)
    {
        hash = HashName((NameRegistryString *)&items[index]);
    }
    else if (kind == 2)
    {
        hash = HashName((unsigned short *)slots[index].name.c_str());
    }
    else if (kind == 3)
    {
        hash = HashName(&names[index]);
    }

    unsigned slot = hash & 0x3fff;
    unsigned last = (slot - 1) & 0x3fff;
    for (; ((*(unsigned *)((int)ptrFF4 + slot * 12) != hash || *(int *)((int)ptrFF4 + slot * 12 + 4) != kind) ||
            *(int *)((int)ptrFF4 + slot * 12 + 8) != index) &&
           slot != last;
         slot = (slot + 1) & 0x3fff)
    {
    }

    int off = slot * 12;
    if (*(int *)((int)ptrFF4 + off + 4) == kind && *(int *)((int)ptrFF4 + off + 8) == index &&
        *(unsigned *)((int)ptrFF4 + off) == hash)
    {
        *(int *)((int)ptrFF4 + off) = 0;
        *(int *)((int)ptrFF4 + off + 4) = 0;
        *(int *)((int)ptrFF4 + off + 8) = 0;
    }
    return 0;
}

// From src/Core/0x00A326D0_NameRegistry_FreeTables.cpp
// FUNCTION: 0x00A326D0
void NameRegistry::FreeTables()
{
    if (p1400 != 0)
    {
        operator delete(p1400);
    }
    if (p1428 != 0)
    {
        delete[] (EntryBC *)p1428;
    }
    if (p1480 != 0)
    {
        delete[] (Entry44 *)p1480;
    }
    for (int i = 0x2e; i >= 0; --i)
    {
        RemoveEntry(2, i);
    }
    if (p4 != 0)
    {
        delete[] (Slot *)p4;
    }
    if (p14a8 != 0)
    {
        delete[] (Slot *)p14a8;
        p14a8 = 0;
    }
    if (p14ac != 0)
    {
        delete[] (Entry40 *)p14ac;
        p14ac = 0;
    }
    if (p151c != 0)
    {
        delete[] (NameRegistryString *)p151c;
        p151c = 0;
    }
    if (p1518 != 0)
    {
        operator delete(p1518);
        p1518 = 0;
    }
    if (p18 != 0)
    {

        for (int i = 0; i < 0x100; ++i)
        {
            if (((NameRegistryString **)p18)[i] != 0)
            {
                NameRegistryString *e = ((NameRegistryString **)p18)[i];
                if (e != 0)
                {
                    delete e;
                }
                ((NameRegistryString **)p18)[i] = 0;
            }
        }
        operator delete(p18);
        p18 = 0;
        for (int i = 0; i < 0x10; ++i)
        {
            Node *n = arr143c[i];
            if (n != 0)
            {
                delete n;
            }
            arr143c[i] = 0;
        }
    }
}

// From src/Core/0x00A328A0_NameRegistry_NameRegistry.cpp
// FUNCTION: 0x00A328A0
NameRegistry::~NameRegistry()
{
    FreeTables();
    if (ptrFF4 != 0)
    {
        ECMemory::Free(ptrFF4);
        ptrFF4 = 0;
    }
    if (ptrFF0 != 0)
    {
        ECMemory::Free(ptrFF0);
        ptrFF0 = 0;
    }
    if (ptr9dc8 != 0)
    {
        ECMemory::Free(ptr9dc8);
        ptr9dc8 = 0;
    }
    Block *p = blocks;
    while (p != 0)
    {
        Block *cur = p;
        p = cur->next;
        cur->~Block();
        ECMemory::Free(cur);
    }
}

// From src/Network/0x00A32B20_INetLayer_INetLayer.cpp
// FUNCTION: 0x00A32B20
inline INetLayer::~INetLayer()
{
}

#pragma inline_depth(0)
void dao_emit_INetLayer_dtor(INetLayer *p)
{
    p->INetLayer::~INetLayer();
}
#pragma inline_depth()
