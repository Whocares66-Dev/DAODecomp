#include "CCCreature.h"
#include "CCreatureAttribute.h"
#include "GdaTables.h"
#include "CCObject.h"
#include "FloatyLayer.h"
#include "ECBase/ECString.h"
#include "Physics/PhysicsControllerCapsule.h"
#include "CDataArrays.h"
#include "CItem.h" // verified class header (tools/adopt.py)
#include "CAppearance.h"
#include "SEffectsHolder.h" // verified class header (tools/adopt.py)
#include "CCCreatureStats.h"
#include "SmartData/Attribute.h"
#include "AnimBase.h"
#include "Conversation.h"
#include "EclipseGame.h"
#include "CCPlaceable.h"
#include "CClientExoApp.h"
#include "Equipment.h"
#include "CCItem.h"
#include "AttackRecordList.h" // verified class header (tools/adopt.py)
#include "CCArea.h"
#include "SlotItemLocation.h"
#include "ScriptVariableTable.h"
#include "CRules.h" // verified class header (tools/adopt.py)
#include "ResRef.h"
#include "CExoGFF.h"
#include "GameModeController.h"
#include "GameModeDialog.h"
#include "MovementPath.h"
#include "GroupHostility.h"
#include "ObjectTimer.h"
#include "AIMaster.h"
#include "CScriptEvent.h"
#include <math.h>
#include "Inventory.h"
#include "CCParty.h"
#include "Stub.h"
#include <xmmintrin.h>
#include "Quaternion.h" // verified class header (tools/adopt.py)
#include "MovementPath.h" // verified class header (tools/adopt.py)
#include "Graphics/IBaseObject.h"
#include "MeleeRings.h"
#include "AppearanceCache.h"
#include "Location.h"
#include "Pathfinding/World.h" // verified class header (tools/adopt.py)
#include "MovementAnimController.h"
#include "Backpack.h"
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "AnimBaseWield.h"
#include "CRules.h"
#include "CCCombatData.h"
#include "ItemMove.h"
#include "CTlkTable.h" // verified class header (tools/adopt.py)
#include "Math/Vector4f.h"
#include "Math/Matrix4x4f.h"
#include "Physics/PhysicsActor.h"
#include "DisplayFloatyMessage.h" // verified class header (tools/adopt.py)
#include "CClientOptions.h"
#include "MeleeRing.h" // verified class header (tools/adopt.py)
#include "ItemRepository.h"
#include "Money.h"
#include "ItemLocation.h"
#include "dao_vc8_intrin.h"
#include "SubActionProgress.h" // verified class header (tools/adopt.py)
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
#include <windows.h>
#include "InputModes.h" // verified class header (tools/adopt.py)
#include "EffectsHolder.h" // verified class header (tools/adopt.py)
#include "SoundManager.h"
#include "AttackRecord.h" // verified class header (tools/adopt.py)
#include "Graphics/IAnimatable.h"
#include "GraphicsStructures/ObjectNode.h"
#include <string.h>
#include "AcquireAllItemsMessage.h"
#include "ItemPossessor.h"
#include "GUI/InvokeCallbackMessage.h"
#include "LoadVFXTask.h"
#include "CWalkHitInfo.h"
#include "Quaternion.h"
#include "SEffectsHolder.h"
#include "MessageRegistry.h"
#include "AcquireItemMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Pathfinding/World.h" // verified class header (tools/adopt.py)
#include "SoundEmitter.h"

namespace std
{
template <> basic_string<wchar_t>::basic_string();
template <> basic_string<wchar_t>::~basic_string();
}

extern CClientExoApp* g_clientExoApp;

int __cdecl rand();

__forceinline void UpdateSurfaceRow(CClientExoApp* app, CCArea* area, Math::Vector4f& local, unsigned char& surfaceRow)
{
    __declspec(align(16)) struct Location {
        Math::Vector4f pos;
        float x, y, z;
        int unk;
        int area;
    } location;
    Pathfinding::World* world = app->pathfindingWorld;
    location.x = 0;
    location.y = 0;
    location.z = 0;
    location.area = area->CGameObject_data.Get();
    *(__m128*)&location.pos = *(__m128*)&local;
    unsigned char cell = 0;
    if (world->GetCellData(&location, &cell, 0)) {
        surfaceRow = cell;
    }
}

inline Messages::Private::MessageHandler::MessageHandler() { }

extern int g_timeBeforeDecay;
extern CClientExoApp* g_clientExoApp;
extern CRules* g_rules;
class CCCreatureStats;
class CCParty;
extern AppearanceCache g_appearanceCache;
extern ECBase::ECString g_emptyString;
bool AttachWeaponPart(AnimBaseWield* param_1, CAppearance* param_2, unsigned char param_3,
    unsigned char param_4); // 0x006A1350 (no header yet)
extern CTlkTable* g_tlkTable;
extern bool DAT_00AF1111;
extern bool DAT_00AF1110;
extern CClientOptions* g_ClientOptions;
extern AppearanceCache g_appearanceCache; // 0x00C0CB78
extern float DAT_00AE2E00;
class ItemLocation;
extern CRules* g_rules; // 0x00C1D090 (no header declares it)
class CCItem;
class CCCreature;
class CreatureProperties;
template <> std::pair<std::list<Command*>::iterator, bool>::pair();
template <> std::pair<std::list<SubAction*>::iterator, bool>::pair();
template <> std::list<Command*>::reference std::list<Command*>::front();
template <> void std::_Tree<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false> >::clear();

// Retain stack protection for the original string local.
struct SwingEventText : ECBase::ECString {
    wchar_t protection[0];
    __forceinline SwingEventText(const wchar_t* text)
        : ECBase::ECString(text)
    {
    }
    __forceinline ~SwingEventText() { }
};

class CCCreature;

class LookAt
{
public:
    LookAt(CCCreature* creature);
    int pad0[0x170 / 4];
};

class PortraitRenderer
{
public:
    unsigned char Render(int a, int b, int c);
};

// Avoid the Windows SDK's conflicting declarations of the VC8 intrinsics.
#define _interlockedbittestandset dao_windows_bittestandset
#define _interlockedbittestandreset dao_windows_bittestandreset
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
// Supply the wide-pointer constructor missing from the companion string declaration.

// The input mode names are the caller's temporaries (no /GS buffer cookie, as the original): inline helpers
// taking them by const reference (AGENTS.md's string rules).
__forceinline void PushInputMode(const ECBase::ECString& name)
{
    static_cast<InputModes*>(InputModes::Get())->Push(&name);
}
__forceinline void PopInputMode(const ECBase::ECString& name)
{
    static_cast<InputModes*>(InputModes::Get())->Pop(name);
}

// Own the verified string layout using the game's out-of-line lifetime routines.
class StringTemporary
{
    wchar_t storage[sizeof(std::wstring) / sizeof(wchar_t)];
    StringTemporary* FUN_004C0D90();
    void FUN_004C2AB0(const StringTemporary&);
    StringTemporary* FUN_004C4140(const char*);
    void FUN_004C0DB0();

public:
    __forceinline StringTemporary() { FUN_004C0D90(); }
    __forceinline void operator=(const StringTemporary& value) { FUN_004C2AB0(value); }
    __forceinline unsigned size() const { return ((const std::wstring*)this)->size(); }
    __forceinline StringTemporary(const char* text) { FUN_004C4140(text); }
    __forceinline ~StringTemporary() { FUN_004C0DB0(); }
    __forceinline operator const ECBase::ECString&() const { return *(const ECBase::ECString*)this; }
};
class NarrowString_FUN_004C4140 : public StringTemporary
{
public:
    explicit NarrowString_FUN_004C4140(const char*);
};
// Trim returns the same verified string layout; retain the game's out-of-line cleanup.
typedef StringTemporary (ECBase::ECString::*TrimWithGameLifetime)(void*);

class SoundName;
class SoundPlayParams;

extern CRules* g_rules;
extern wchar_t DAT_00ADEE0C;

class AttackTarget
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void* vf9();
};

extern float g_defaultCreatureHeight;

// The node name is the caller's temporary, built before the lookup's receiver.
static __forceinline GraphicsStructures::ObjectNode* FindNodeNamed(
    Graphics::IAnimatable* animatable, const ECBase::ECString& name)
{
    return animatable->FindNodeByName(&name);
}

extern float g_defaultCreatureHeight;

// Each bone name is the caller's temporary (no /GS buffer cookie).
static __forceinline GraphicsStructures::ObjectNode* FindBoneNamed(
    Graphics::IAnimatable* skeleton, const ECBase::ECString& name)
{
    return skeleton->FindNodeByName(&name);
}

namespace Messages
{
bool Send(const GUI::InvokeCallbackMessage&, void*);
}
extern CClientExoApp* g_clientExoApp;
extern unsigned int g_inventoryFlags;
class InventoryFlagsGuard
{
public:
    unsigned int old;
    __forceinline InventoryFlagsGuard()
        : old(g_inventoryFlags)
    {
        g_inventoryFlags |= 0x424;
    }
    __forceinline ~InventoryFlagsGuard() { g_inventoryFlags = old; }
};

class InventoryAttribute
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void Set(Inventory* value);
};

__forceinline unsigned int CreatureOwnerId(CCCreature* c)
{
    return ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                SmartData::ObserverNotification>*)((char*)c + 4))
        ->Get();
}

class CCParty;

class CCPlayer
{
public:
    char pad0[0x58];
    CCParty* party;
};

extern unsigned int g_inventoryFlags;

struct InventoryFlagGuard {
    unsigned int saved;
    InventoryFlagGuard() { g_inventoryFlags = (saved = g_inventoryFlags) | 2; }
    ~InventoryFlagGuard() { g_inventoryFlags = saved; }
};

extern unsigned int g_inventoryFlags;

class InventoryFlagScope
{
public:
    unsigned int saved;
    InventoryFlagScope(unsigned int bits)
    {
        saved = g_inventoryFlags;
        g_inventoryFlags = g_inventoryFlags | bits;
    }
    ~InventoryFlagScope() { g_inventoryFlags = saved; }
};

extern CClientExoApp* g_clientExoApp;

class CreaturePool;

struct LocalIntKey {
    int a;
    int b;
};

__forceinline int GetLocal(ScriptVariableTable* sb)
{
    LocalIntKey key = { 0, 4 };
    return sb->ForScript_GetLocalInt((const ScriptVariableKey*)&key);
}

namespace SubActions
{
bool WithinBand(const Math::Vector4f* a, const Math::Vector4f* b, float p3,
    float p4); // 0x007A3090 (no header yet; the caller tests al)
}

extern CClientExoApp* g_clientExoApp;

// The callers' code shows the optimizer saw Get's body (out of line in the exe: 0x0053CC40 / 0x00838210, return the
// value at +0xC); declared without one the register allocation differs.
namespace SmartData
{
template <class T, template <class> class L, template <class> class S, class N>
__declspec(noinline) T Attribute<T, L, S, N>::Get()
{
    return this->value;
}
}

int __cdecl rand();

namespace Audio
{
unsigned char __cdecl ShouldPlayMovementSound(CCCreature* creature); // 0x007C4A80 (no header yet)
}

extern CRules* g_rules;

namespace Lod
{
unsigned char __cdecl IsModelLevelAtMost2(void* object); // 0x007C4990 (no header yet)
}

// VfxManager::Place's parameter block (no header yet; its destructor is 0x007E9840, unnamed upstream)
class FxParams
{
public:
    int type;
    unsigned int objectId;
    float scale;
    int zero;
    FxParams()
    {
        zero = 0;
        scale = 1.0f;
    }
    ~FxParams() { ((Stub*)this)->FreeBuffer_0xC(); }
};

// VfxManager::Place's parameter block (no header yet; its destructor is 0x007E9840, unnamed upstream)
class VfxParams
{
public:
    int type;
    unsigned int objectId;
    float scale;
    int zero;
    VfxParams()
        : scale(1.0f)
        , zero(0)
    {
    }
    ~VfxParams() { ((Stub*)this)->FreeBuffer_0xC(); }
};

// inline here, as in the exe (out of line copy 0x0069F740 for the callers that call it)
inline Math::CollisionOutputParameter::~CollisionOutputParameter() { }

__forceinline float TiltAbs(float v)
{
    return fabsf(v);
}

// CRoom.h cannot be included next to <vector>: IAreaLayout.h declares its own std::vector.
class CRoom
{
public:
    bool SeesRoom(CRoom* otherRoom); // 0x00A285D0
};

// Keep the wide-string constructor out of line at this call site.
#pragma push_macro("__forceinline")
#define __forceinline __declspec(noinline)
#pragma pop_macro("__forceinline")

class SoundEventInstance
{
public:
    char pad0[0xBD];
    unsigned char occludable; // 0xBD
    bool Stop(unsigned char immediate);
    bool GetEventPath(ECBase::ECString* outName);
    bool Resolve(void* name, bool loadProject, bool precache, int mode);
    bool SetParameter(void* name, float value, int arg);
    bool Start(int startArg, bool cutsceneScale);
    void* GetEvent();
};

struct EventPathStorage {
    __declspec(align(4)) char bytes[sizeof(ECBase::ECString)];
};
__forceinline void* operator new(size_t, EventPathStorage& storage) throw()
{
    return &storage;
}
struct EventPath {
    EventPathStorage storage;
    ECBase::ECString& value() { return *reinterpret_cast<ECBase::ECString*>(&storage); }
    __forceinline EventPath() { new (storage) ECBase::ECString; }
    __forceinline ~EventPath() { value().~ECString(); }
};

// Keep this stack storage separate from the GS-buffer path storage above:
// VC8 then places the parameter below the path, as in the original function.
struct MovementParameterStorage {
    int words[sizeof(ECBase::ECString) / sizeof(int)];
};
__forceinline void* operator new(size_t, MovementParameterStorage& storage) throw()
{
    return &storage;
}
struct MovementParameter {
    MovementParameterStorage storage;
    ECBase::ECString& value() { return *reinterpret_cast<ECBase::ECString*>(&storage); }
    __forceinline explicit MovementParameter(const wchar_t* s) { new (storage) ECBase::ECString(s); }
    __forceinline ~MovementParameter() { value().~ECString(); }
};

// Supply missing method and static declarations at the final field without changing layout.

extern int g_timeBeforeDecay;
extern int DAT_00C35530;
extern int DAT_00C35534;

class CreaturePool;

// From src/Game/0x00630460_CCCreature_GetLevel.cpp

// FUNCTION: 0x00630460
int CCCreature::GetLevel()
{
    return static_cast<int>((*attributes.GetValueAddress())[15]->total.Get());
}

// From src/Game/0x00696060_CCCreature_SkipToStateLoop.cpp
// FUNCTION: 0x00696060
int CCCreature::SkipToStateLoop(int from, int to)
{
    int s1 = GdaTables::GetAnimState(from);
    int s2 = GdaTables::GetAnimState(to);
    if (s1 == s2 && s1 != 0 && IsAnimationLooping(to) == 0) {
        int i = 0;
        do {
            to = GdaTables::GetAnimTransitionTo(to);
            if (IsAnimationLooping(to) != 0) {
                return to;
            }
            i = i + 1;
        } while (i < 5);
    }
    return to;
}

// From src/Game/0x0069E480_CCCreature_SetIsPlayerCharacter.cpp
// FUNCTION: 0x0069E480
void CCCreature::SetIsPlayerCharacter(unsigned char isPlayerCharacter)
{
    charType = isPlayerCharacter;
}

// From src/Game/0x0069E4C0_CCCreature_RemoveFloaty.cpp
// FUNCTION: 0x0069E4C0
void CCCreature::RemoveFloaty()
{
    if (offscreenIndicatorFloaty != 0) {
        FloatyLayer::Get()->RemoveFloaty(offscreenIndicatorFloaty);
        offscreenIndicatorFloaty = 0;
    }
}

// From src/Game/0x0069E520_CCCreature_DestroyStatsFloaty.cpp
// FUNCTION: 0x0069E520
void CCCreature::DestroyStatsFloaty()
{
    if (statsFloaty != 0) {
        FloatyLayer::Get()->RemoveFloaty(statsFloaty);
        statsFloaty = 0;
    }
}

// From src/Game/0x0069E5B0_CCCreature_OnAttachPointEvent.cpp
// FUNCTION: 0x0069E5B0
bool CCCreature::OnAttachPointEvent(void* event)
{
    static int s_syncAlignAttachPointEnabled;
    if (syncAlign.partnerId != -1 && s_syncAlignAttachPointEnabled != 0) {
        bool flag = *(int*)event == 0x25;
        const wchar_t* str = *(const wchar_t**)((char*)event + 0x1c);
        ECBase::ECString s(str);
        float f = ((ECBase::ECString*)&s)->WideToFloat();
        float zero = 0.0f;
        if (f > zero) {
            syncAlign.AttachRecord(flag);
        }
        syncAlign.SetRate(f);
    }
    return true;
}

// From src/Game/0x0069E7B0_CCCreature_GetHandWeaponSoundMaterial.cpp
// FUNCTION: 0x0069E7B0
unsigned int CCCreature::GetHandWeaponSoundMaterial(void* event, unsigned char* hand)
{
    unsigned char isMain;
    if (hand != 0) {
        isMain = *hand;
    } else {
        isMain = SwingIsMainHand(event);
    }
    if (isMain != 0) {
        return mainHandSoundMaterial;
    }
    return offHandSoundMaterial;
}

// From src/Game/0x0069E8E0_CCCreature_BuildProjectileLoadSoundKey.cpp
// FUNCTION: 0x0069E8E0
bool CCCreature::BuildProjectileLoadSoundKey(void* event, void* key)
{
    unsigned int* k = (unsigned int*)key;
    k[0] = 3;
    k[1] = 0x5ff7e447;
    k[2] = GetHandWeaponSoundMaterial(event, 0);
    return true;
}

// From src/Game/0x0069E910_CCCreature_BuildProjectileFireSoundKey.cpp
// FUNCTION: 0x0069E910
bool CCCreature::BuildProjectileFireSoundKey(void* event, void* key)
{
    unsigned int* k = (unsigned int*)key;
    k[0] = 3;
    k[1] = 0x85e1df32;
    k[2] = GetHandWeaponSoundMaterial(event, 0);
    return true;
}

// From src/Game/0x0069E940_CCCreature_BuildSwishSoundKey.cpp
// FUNCTION: 0x0069E940
bool CCCreature::BuildSwishSoundKey(void* event, unsigned int* key)
{
    key[0] = 3;
    key[1] = 0xa3347e2b;
    key[2] = GetHandWeaponSoundMaterial(event, (unsigned char*)0);
    return true;
}

// From src/Game/0x0069E970_CCCreature_BuildEquipSoundKey.cpp
// FUNCTION: 0x0069E970
bool CCCreature::BuildEquipSoundKey(void* event, void* key, int right)
{
    unsigned int* k = (unsigned int*)key;
    k[0] = 3;
    k[1] = 0xf8eb75ab;
    unsigned int m = GetHandWeaponSoundMaterial(event, (unsigned char*)&right);
    k[2] = m;
    return true;
}

// From src/Game/0x0069E9A0_CCCreature_BuildUnequipSoundKey.cpp
// FUNCTION: 0x0069E9A0
bool CCCreature::BuildUnequipSoundKey(void* event, void* key, int right)
{
    unsigned int* k = (unsigned int*)key;
    k[0] = 3;
    k[1] = 0x8dfc4c37;
    k[2] = GetHandWeaponSoundMaterial(event, (unsigned char*)&right);
    return true;
}

// From src/Game/0x0069EB60_CCCreature_ApplyControllerInteraction.cpp
// FUNCTION: 0x0069EB60
void CCCreature::ApplyControllerInteraction(unsigned char flag)
{
    if (physicsController == 0) {
        return;
    }
    if (flag && visible != 0) {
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

// From src/Game/0x0069EE10_CCCreature_GetControllerHeight.cpp
// FUNCTION: 0x0069EE10
float CCCreature::GetControllerHeight()
{
    float r;
    if (GetHeight(false) < 1.7000000476837158) {
        r = GetHeight(false);
    } else {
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
int CCCreature::QueueStartConversation(int targetId, void* name, int a, ECBase::ECString* b)
{
    CDataArrays* arr = new CDataArrays();
    arr->SetObject(0, targetId);
    arr->SetString(0, b);
    QueueNewCommand(0x12, (int)arr, (int)name, a, 0, -1, 1);
    return 1;
}

// From src/Game/0x0069F110_CCCreature_HasEquippableSlotMatch.cpp
// FUNCTION: 0x0069F110
bool CCCreature::HasEquippableSlotMatch(void* item)
{
    return (((CItem*)((char*)item + 0x440))->GetEquippableSlots() & equippableSlotMask) != 0;
}

// From src/Game/0x0069F140_CCCreature_InPartyByte.cpp
// FUNCTION: 0x0069F140
bool CCCreature::InPartyByte()
{
    return unkC95;
}

// From src/Game/0x0069F150_CCCreature_UpdateApproachTimeout.cpp
// FUNCTION: 0x0069F150
bool CCCreature::UpdateApproachTimeout()
{
    bool active = approachTimer > 0;
    approachTimerActive = active;
    return !active;
}

// From src/Game/0x0069F180_CCCreature_SetModelLodLevel.cpp
// FUNCTION: 0x0069F180
unsigned char CCCreature::SetModelLodLevel(int level)
{
    unsigned char r;
    if (unk7BC != 0) {
        r = 1;
    } else {
        r = CCObject::SetModelLodLevel(level);
    }
    if (r) {
        UpdateAILevel();
    }
    return r;
}

// From src/Game/0x0069F360_CCCreature_SetDecayDelay.cpp
// FUNCTION: 0x0069F360
void CCCreature::SetDecayDelay(int delay)
{
    int now = g_timeBeforeDecay;
    int fade = s_corpseFadeMs;
    int elapsed = now - decayTime;
    decayDelaySet = true;
    if (elapsed >= fade) {
        decayTime = now - fade - delay - 1;
    }
}

// From src/Game/0x0069F3A0_CCCreature_SnapshotAppearance.cpp
// FUNCTION: 0x0069F3A0
void CCCreature::SnapshotAppearance()
{
    if (appearanceSnapshot != 0) {
        delete appearanceSnapshot;
        appearanceSnapshot = 0;
    }
    appearanceSnapshot = new CAppearance();
    appearanceSnapshot->CopyFrom(appearance);
}

// From src/Game/0x0069F460_CCCreature_ForScript_EndHeartbeat.cpp
// FUNCTION: 0x0069F460
void CCCreature::ForScript_EndHeartbeat()
{
    heartbeatPeriod = 0.0f;
    heartbeatTimer = 0.0f;
}

// From src/Game/0x0069F4A0_CCCreature_SetIsStatue.cpp
// FUNCTION: 0x0069F4A0
void CCCreature::SetIsStatue(bool on)
{
    isStatue = on;
    if (on) {
        ForScript_ClearAllCommands(1, 1);
        static_cast<SEffectsHolder*>(this)->SetAnimationPaused(true);
        Play(GetNextAnimation(), 1.0f, -2.0f, 1);
        static_cast<SEffectsHolder*>(this)->SetMovementSpeedMultiplier(0.0f);
        return;
    }
    static_cast<SEffectsHolder*>(this)->SetAnimationPaused(false);
    static_cast<SEffectsHolder*>(this)->SetMovementSpeedMultiplier(1.0f);
}

// From src/Game/0x0069FE20_CCCreature_GetStats.cpp
// FUNCTION: 0x0069FE20
CCCreatureStats* CCCreature::GetStats()
{
    CCCreatureStats* s = stats.Get();
    if (s->creatureAbilities != 0) {
        return stats.Get();
    }
    return 0;
}

// From src/Game/0x0069FE50_CCCreature_PlaySoundSetVoice.cpp
// FUNCTION: 0x0069FE50
void CCCreature::PlaySoundSetVoice(int strId, unsigned char force)
{
    if (!soundSetName.empty()) {
        ECBase::ECString local_2c(soundSetName);
        ECBase::ECString local_28;
        ECBase::ECString local_0c;
        Conversation::BuildVoiceOverName(strId, soundSetName, &local_28, &local_0c);
        local_2c = local_0c;
        AnimBase* anim = static_cast<SEffectsHolder*>(this)->GetAnimation();
        if (anim != 0) {
            if (force != 0 && anim->HasVoice()) {
                anim->StopVoice(false, true);
            }
            EclipseGame* game = EclipseGame::Get();
            int nonZero = (game->unk254 != 0.0f) ? 1 : 0;
            anim->PlayVoice(
                local_2c, local_0c, local_28, ((unsigned char)nonZero == 0), true, &soundEmitter.reverbPreset);
        }
    }
}

// From src/Game/0x0069FFF0_CCCreature_SetMouseOver.cpp
// FUNCTION: 0x0069FFF0
void CCCreature::SetMouseOver(int value)
{
    unk42F = (unsigned char)value;
    UpdateGlow();
    CCPlaceable* bag = g_clientExoApp->GetPlaceableById(bodyBagId);
    if (bag != 0 && bag->isBodyBag != 0) {
        bag->SetMouseOver(value);
    }
}

// From src/Game/0x006A00B0_CCCreature_OnCommandStarted.cpp
// FUNCTION: 0x006A00B0
void CCCreature::OnCommandStarted(int commandType)
{
    if (commandType != 0x20) {
        syncAlign.SetRate(0.0f);
    }
}

// From src/Game/0x006A00D0_CCCreature_SetEquippedItemsEffectsActive.cpp
// FUNCTION: 0x006A00D0
void CCCreature::SetEquippedItemsEffectsActive(bool active)
{
    unsigned int count = equipment.Get()->ItemLocation::GetItemCount();
    unsigned int i = 0;
    if (active) {
        if (count > 0) {
            do {
                CCItem* item = equipment.Get()->GetItemByIndex(i);
                if (item != 0) {
                    static_cast<SEffectsHolder*>(item)->ApplyAllEffects(0);
                }
                i = i + 1;
            } while (i < count);
            return;
        }
    } else if (count > 0) {
        do {
            CCItem* item = equipment.Get()->GetItemByIndex(i);
            if (item != 0) {
                static_cast<SEffectsHolder*>(item)->RemoveAllEffects();
            }
            i = i + 1;
        } while (i < count);
    }
}

// From src/Game/0x006A0160_CCCreature_GetMainHandAttackRecord.cpp
// FUNCTION: 0x006A0160
void* CCCreature::GetMainHandAttackRecord()
{
    return attackRecords.Get(0);
}

// From src/Game/0x006A0170_CCCreature_GetOffHandAttackRecord.cpp
// FUNCTION: 0x006A0170
void* CCCreature::GetOffHandAttackRecord()
{
    return attackRecords.Get(1);
}

// From src/Game/0x006A0180_CCCreature_GetCastRecord.cpp
// FUNCTION: 0x006A0180
CastRecord* CCCreature::GetCastRecord()
{
    return attackRecords.GetCastRecord();
}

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

// From src/Game/0x006A0CE0_CCCreature_ReserveAreaSlot.cpp
// FUNCTION: 0x006A0CE0
void CCCreature::ReserveAreaSlot(Math::Vector4f* a, const Vector3& b)
{
    if (GetArea() != 0) {
        // CGameObject slot 2: the object as an area (CCArea's 0x0079AF30 returns this)
        CCArea* area = (CCArea*)static_cast<CGameObject*>(GetArea())->vf08();
        if (area != 0) {
            unsigned int v = area->PlacePooledVfx(CGameObject_data.Get(), (void*)a, (void*)&b);
            pooledVfxHandle = v;
        }
    }
}

// From src/Game/0x006A0D40_CCCreature_ReleaseAreaSlot.cpp
// FUNCTION: 0x006A0D40
void CCCreature::ReleaseAreaSlot()
{
    if (pooledVfxHandle != -1) {
        if (GetArea() != 0) {
            // CGameObject slot 2: the object as an area (CCArea's 0x0079AF30 returns this)
            CCArea* area = (CCArea*)static_cast<CGameObject*>(GetArea())->vf08();
            if (area != 0) {
                int key = CGameObject_data.Get();
                area->StopVfxByKey(key);
            }
        }
        pooledVfxHandle = -1;
    }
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
    if (wasPositive != isPositive) {
        ApplyControllerInteraction(param);
    }
}

// From src/Game/0x006A0ED0_CCCreature_ForEachHandSlotItem.cpp
// FUNCTION: 0x006A0ED0
void CCCreature::ForEachHandSlotItem(void* callback)
{
    static const unsigned int s_handSlots[3] = { 0, 1, 2 };
    for (unsigned int i = 0; i < 3; ++i) {
        unsigned int slot = s_handSlots[i];
        Equipment* eq = equipment.Get();
        void* item = eq->slots.ItemIn(slot);
        if (item != 0) {
            ((void(__cdecl*)(void*))callback)(item);
        }
    }
}

// From src/Game/0x006A0F10_CCCreature_SetEffectsActive.cpp
// FUNCTION: 0x006A0F10
void CCCreature::SetEffectsActive(bool run)
{
    if (run) {
        ApplyAllEffects(0);
        unsigned int i = 0;
        do {
            Equipment* eq = equipment.Get();
            CCItem* item = eq->slots.ItemIn(i);
            if (item != 0) {
                item->ApplyAllEffects(0);
            }
            i = i + 1;
        } while (i < 0x14);
        return;
    }
    RemoveAllEffects();
    unsigned int i = 0;
    do {
        Equipment* eq = equipment.Get();
        CCItem* item = eq->slots.ItemIn(i);
        if (item != 0) {
            item->RemoveAllEffects();
        }
        i = i + 1;
    } while (i < 0x14);
}

// From src/Game/0x006A2150_CCCreature_ResetRootMotion.cpp
// FUNCTION: 0x006A2150
void CCCreature::ResetRootMotion()
{
    AnimBase* anim = GetAnimation();
    if (anim != 0) {
        anim->rootMotion.Reset();
    }
}

// From src/Game/0x006A21A0_CCCreature_PersonalSpace.cpp
// FUNCTION: 0x006A21A0
float CCCreature::PersonalSpace()
{
    if (appearance != 0)
        return appearance->radius;
    return 0.0f;
}

// From src/Game/0x006A2570_CCCreature_Movement.cpp
// FUNCTION: 0x006A2570
MovementPath* CCCreature::Movement()
{
    return movementController.path;
}

// From src/Game/0x006A26D0_CCCreature_ChooseAmbientIdle.cpp
// FUNCTION: 0x006A26D0
void CCCreature::ChooseAmbientIdle()
{
    ScriptVariableTable* sb = (ScriptVariableTable*)((char*)this + 0x2E0);
    if (sb != 0) {
        union {
            int buf[4];
            float f;
        } u;
        u.buf[0] = 0;
        u.buf[1] = 1;
        int r = sb->ForScript_GetLocalInt((const ScriptVariableKey*)&u.buf[0]);
        if ((r & 1) > 0 && (r & 2) > 0) {
            u.buf[2] = 0;
            u.buf[3] = 3;
            int n = sb->ForScript_GetLocalInt((const ScriptVariableKey*)&u.buf[2]);
            u.f = 0.0f;
            if (n > 0 && g_rules->GetFloat(0xaa, n, 0x52be3c5e, &u.f) == true) {
                int v = (int)u.f;
                if (v >= 0) {
                    CCObject* obj = (CCObject*)this;
                    int i = 0;
                    unsigned char looping = obj->IsAnimationLooping(v);
                    while (looping == 0 && i < 5) {
                        v = GdaTables::GetAnimTransitionTo(v);
                        i = i + 1;
                        looping = obj->IsAnimationLooping(v);
                    }
                    if (v != 0) {
                        obj->SetNextAnimation(v);
                    }
                }
            }
        }
    }
}

// From src/Game/0x006A27B0_CCCreature_LoadTemplate.cpp
// FUNCTION: 0x006A27B0
int CCCreature::LoadTemplate(void* resref, bool flag, void* tag)
{
    CExoGFF* gff = new CExoGFF(resref, 0x7eb);
    if (gff->unk5C == 0) {
        delete gff;
        {
            ECBase::ECString s(((ResRef*)resref)->ToCString());
        }
        return 0;
    }
    unsigned int root;
    gff->GetRootStruct(&root);
    this->ReadFields(gff, &root, flag ? 9u : 1u);
    const char* text = ((ResRef*)resref)->ToCString();
    {
        ECBase::ECString converted(text);
        wsA = converted;
    }
    if (tag != 0 && static_cast<ECBase::ECString*>(tag)->size() != 0) {
        this->SetTag(tag);
    }
    delete gff;
    return 1;
}

// From src/Game/0x006A2900_CCCreature_LoadTemplateAndFinish.cpp
// FUNCTION: 0x006A2900
int CCCreature::LoadTemplateAndFinish(void* resref, void* fields, void* tag)
{
    bool saved = modelBuildAllowed;
    modelBuildAllowed = false;
    int ok = LoadTemplate(resref, false, tag);
    modelBuildAllowed = saved;
    if (ok) {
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
    GameModeController* gmc = g_clientExoApp->gameModeController;
    GameMode* mode = gmc->currentModeObject;
    if (mode != 0 && mode->modeNumber == 4) {
        unsigned int id = CGameObject_data.Get();
        GameModeDialog* dlg = static_cast<GameModeDialog*>(gmc->modes[4]);
        result = dlg->IsParticipant(id);
    }
    return result;
}

// From src/Game/0x006A2A40_CCCreature_SetupMovementPath.cpp
// FUNCTION: 0x006A2A40
void CCCreature::SetupMovementPath()
{
    MovementPath* path = Movement();
    if (path != 0) {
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
    if (ForScript_IsHumanoid()) {
        void* eq = equipment.Get();
        void* item = ((SlotItemLocation*)((char*)eq + 0x24))->ItemIn(result);
        if (item != 0) {
            int rank = result;
            if (g_rules != 0) {
                g_rules->GetInt(6, *(unsigned short*)((char*)item + 0x464), 0x12a02374, &rank);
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
void CCCreature::GetHandItems(void** mainHand, void** offHand)
{
    Equipment* e = equipment.Get();
    *mainHand = (void*)e->slots.GetItemIdAt(0);
    e = equipment.Get();
    *offHand = (void*)e->slots.GetItemIdAt(1);
}

// From src/Game/0x006A2B80_CCCreature_IsHostileTo.cpp
// FUNCTION: 0x006A2B80
int CCCreature::IsHostileTo(int otherId)
{
    GroupHostility* hostility = g_clientExoApp->groupHostility;
    int result = 0;
    if (hostility != 0) {
        unsigned int id = CGameObject_data.Get();
        result = hostility->ForScript_IsObjectHostile(id, (unsigned int)otherId);
    }
    return result;
}

// From src/Game/0x006A2D10_CCCreature_TickApproachTimer.cpp
// FUNCTION: 0x006A2D10
void CCCreature::TickApproachTimer()
{
    if (approachTimerActive) {
        approachTimer -= objectTimer->unk8;
    }
}

// From src/Game/0x006A2D30_CCCreature_CheckRoamDistance.cpp
// FUNCTION: 0x006A2D30
void CCCreature::CheckRoamDistance()
{
    if (roamDistance != 0.0f) {
        if (roamCheckTimer > 2000) {
            float d = Math::Vector4f::Distance(roamCenter, position);
            float a = fabsf(d);
            if (a > roamDistance) {
                if (!roamReturnPending) {
                    CScriptEvent* ev = new CScriptEvent();
                    ev->type = 0x61;
                    g_clientExoApp->aiMaster->AddEventDeltaTime(
                        0, 0, CGameObject_data.Get(), CGameObject_data.Get(), 10, (int)ev);
                    roamReturnPending = true;
                }
            } else {
                roamReturnPending = false;
            }
            roamCheckTimer = 0;
        }
        roamCheckTimer = roamCheckTimer + objectTimer->unk8;
    }
}

// From src/Game/0x006A2E60_CCCreature_FindItemByTag.cpp
// FUNCTION: 0x006A2E60
void* CCCreature::FindItemByTag(void* tag)
{
    void* result = inventory.Get()->FindByTag(*static_cast<const ECBase::ECString*>(tag));
    if (result == 0) {
        result = equipment.Get()->FindByTag(*static_cast<const ECBase::ECString*>(tag));
    }
    return result;
}

// From src/Game/0x006A2EA0_CCCreature_CountItemsByTag.cpp
// FUNCTION: 0x006A2EA0
int CCCreature::CountItemsByTag(void* tag)
{
    int a = inventory.Get()->CountByTag(*static_cast<const ECBase::ECString*>(tag));
    int b = equipment.Get()->CountByTag(*static_cast<const ECBase::ECString*>(tag));
    return a + b;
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
    if (stats.Get() != 0) {
        int health = GetHealth();
        return health <= 0;
    }
    return true;
}

// From src/Game/0x006A3690_CCCreature_ResetStealthCheckCountdown.cpp
// FUNCTION: 0x006A3690
void CCCreature::ResetStealthCheckCountdown(int otherId, bool force)
{
    if (force || stealthCheckCountdown <= 0) {
        CCParty* party = GetParty();
        int b = reinterpret_cast<Stub*>(&isInParty)->GetByte_0xC();
        int in = party->IsInParty(otherId);
        if (b != 0) {
            if (in == 0) {
            } else {
                return;
            }
        } else {
            if (in == 0) {
                return;
            }
        }
        float v = CRules::GetGlobalFloat(0xb, 0x3fc13de1, 0.0f);
        stealthCheckCountdown = (int)v;
    }
}

// From src/Game/0x006A3750_CCCreature_IsImmortal.cpp
// FUNCTION: 0x006A3750
int CCCreature::IsImmortal()
{
    bool isType = GetCurrentCommandType() == 0x26;
    if (immortal != 0 || isType)
        return 1;
    return 0;
}

// From src/Game/0x006A3780_CCCreature_FindDeathblowSyncPlacement.cpp
// FUNCTION: 0x006A3780
int CCCreature::FindDeathblowSyncPlacement(CCCreature* target)
{
    static float s_deathblowSyncMaxDistance;
    struct {
        int chosen;
        float best;
        int row;
    } state;
    state.chosen = 0;
    state.row = 0;
    if (target->appearance != 0)
        state.row = target->appearance->appearanceType;
    state.best = 65505.0f;
    for (unsigned n = 0; n < 5; ++n) {
        int i = n + 1;
        struct {
            float angTgt, dist, pct;
        } placement;
        if (!GdaTables::GetSyncPlacement(
                i + 0x75, state.row, &placement.pct, &placement.pct, &placement.angTgt, &placement.dist))
            return state.chosen;
        struct {
            Math::Vector4f off, scaled;
        } vectors;
        __declspec(align(16)) Vector3 rot;
        Quaternion q = Quaternion::FromYawPitchRoll(-placement.angTgt, 0.0f, 0.0f);
        Quaternion::RotateVector(&rot, &q, (Vector3*)&target->orientation);
        vectors.scaled.x = placement.dist * rot.x;
        vectors.scaled.y = rot.y * placement.dist;
        vectors.scaled.z = placement.dist * rot.z;

        vectors.off.v = _mm_sub_ps(_mm_add_ps(target->position.v, vectors.scaled.v), position.v);
        float d = vectors.off.x * vectors.off.x + vectors.off.y * vectors.off.y + vectors.off.z * vectors.off.z;
        if (d < (float)(s_deathblowSyncMaxDistance * s_deathblowSyncMaxDistance) && state.best > d) {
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

// From src/Game/0x006A3A30_CCCreature_CanBleed.cpp
// FUNCTION: 0x006A3A30
bool CCCreature::CanBleed()
{
    C2DASource* table = g_rules->gdaStore->FindTable(2);
    unsigned short type = appearance->appearanceType;
    int value = 1;
    table->GetIntByRowId(type, 0x423ad260, &value);
    return value != 0;
}

// From src/Game/0x006A3A80_CCCreature_GetDecayBehaviour.cpp
// FUNCTION: 0x006A3A80
int CCCreature::GetDecayBehaviour()
{
    C2DASource* table = g_rules->gdaStore->FindTable(2);
    unsigned short row = appearance->appearanceType;
    int result;
    result = 0;
    table->GetIntByRowId(row, 0x98BFB469, &result);
    return result;
}

// From src/Game/0x006A3BC0_CCCreature_PlaceObstacle.cpp
// FUNCTION: 0x006A3BC0
void CCCreature::PlaceObstacle()
{
    if (!IsDead() && active != 0) {
        unsigned char flagB;
        if (movementController.state == 2)
            flagB = 1;
        else {
            flagB = 0;
            if (movementController.state == 1)
                flagB = 1;
        }
        Movement()->SetObstacle(&position, (void*)areaId, ghost != 0, flagB);
    }
}

// From src/Game/0x006A3CB0_CCCreature_IsRootMotionLunging.cpp
// FUNCTION: 0x006A3CB0
unsigned char CCCreature::IsRootMotionLunging()
{
    AnimBase* anim = GetAnimation();
    if (anim != 0) {
        return anim->rootMotion.runWithoutClip;
    }
    return 0;
}

// From src/Game/0x006A3DC0_CCCreature_InStrikingReach.cpp
// FUNCTION: 0x006A3DC0
bool CCCreature::InStrikingReach(CCObject* target)
{
    bool result = true;
    if (target->objectType == 6) {
        float reach = (float)(CCObject::PersonalSpaces((int*)this, (int*)target) + 1.2000000476837158);
        Math::Vector4f out;
        target->GetStrikePoint(&out, (int)&position);
        out.v = _mm_sub_ps(position.v, out.v);
        float zero = 0.0f;
        float d = out.y * out.y + out.x * out.x + zero * zero;
        d = sqrtf(d);
        if (d > (float)(reach + 1.0)) {
            result = false;
        }
    }
    return result;
}

// From src/Game/0x006A3E80_CCCreature_IsWithinCameraRange.cpp
// FUNCTION: 0x006A3E80
bool CCCreature::IsWithinCameraRange()
{
    if (!CCObject::IsWithinCameraRange()) {
        return false;
    }
    if (GetParty() == 0) {
        return false;
    }
    if (seenByParty != 0) {
        return true;
    }
    return false;
}

// From src/Game/0x006A4000_CCCreature_SignalAttackPending.cpp
// FUNCTION: 0x006A4000
void CCCreature::SignalAttackPending(void* param)
{
    unsigned int id = CGameObject_data.Get();
    CScriptEvent* ev = new CScriptEvent();
    ev->creator = id;
    ev->type = 0x23;
    ev->SetInteger(0, 1);
    ev->SetInteger(1, 1);
    ev->SetObject(0, id);
    ev->SetObject(1, (int)param);
    RunEventScript(ev);
}

// From src/Game/0x006A42E0_CCCreature_UpdateModelOnScreen.cpp
// FUNCTION: 0x006A42E0
void CCCreature::UpdateModelOnScreen()
{
    modelOnScreen = 0;
    Graphics::IBaseObject* model = (Graphics::IBaseObject*)CCObject::GetModelObject();
    if (model == 0) {
        return;
    }
    if ((model->GetFlags() & 0x20) == 0) {
        CAppearance* app = appearance;
        if (app == 0 || app->appearanceType != 0xe) {
            int handle = selectionVfxHandle;
            if (handle == -1) {
                return;
            }
            CCObject* obj = g_clientExoApp->GetObjectById(handle);
            if (obj == 0) {
                return;
            }
            Graphics::IBaseObject* m2 = (Graphics::IBaseObject*)obj->CCObject::GetModelObject();
            if (m2 == 0) {
                return;
            }
            if ((m2->GetFlags() & 0x20) == 0) {
                return;
            }
        }
    }
    modelOnScreen = 1;
}

// From src/Game/0x006A44D0_CCCreature_IsStealthedHostileTo.cpp
// FUNCTION: 0x006A44D0
int CCCreature::IsStealthedHostileTo(int otherId)
{
    if (stealthMode != 0) {
        if (IsHostileTo(otherId) != 0) {
            return 1;
        }
    }
    return 0;
}

// From src/Game/0x006A4EA0_CCCreature_GetStrikePoint.cpp
// FUNCTION: 0x006A4EA0
Math::Vector4f* CCCreature::GetStrikePoint(Math::Vector4f* out, int from)
{
    MeleeRing* r;
    out->x = position.x;
    out->y = position.y;
    out->z = position.z;
    // the slot's second argument is a pointer (InStrikingReach 0x006A3DC0 passes a position); CCObject.h has it as int
    r = meleeRings.NearestUsableRing((unsigned int*)from);
    if (r) {
        Math::Vector4f t;
        t.x = r->centre.x;
        t.y = r->centre.y;
        t.z = r->centre.z;
        out->v = t.v;
    }
    return out;
}

// From src/Game/0x006A51C0_CCCreature_GetSyncTreeName.cpp
// FUNCTION: 0x006A51C0
bool CCCreature::GetSyncTreeName(ECBase::ECString* outName)
{
    CAppearance* a = appearance;
    bool result = false;
    if (a != 0) {
        AppearanceCache::AppearanceEntry* entry
            = (AppearanceCache::AppearanceEntry*)g_appearanceCache.GetEntry(a->appearanceType);
        *outName = entry->s60;
        result = outName->operator!=(&g_emptyString);
    }
    return result;
}

// From src/Game/0x006A5490_CCCreature_UpdateLightSubsetIndex.cpp
// FUNCTION: 0x006A5490
void CCCreature::UpdateLightSubsetIndex()
{
    CCArea* area = GetArea();
    if (area != 0) {
        Location loc;
        int subset = -1;
        loc.orientation.x = 0.0f;
        loc.orientation.y = 0.0f;
        loc.orientation.z = 0.0f;
        loc.areaId = area->CGameObject_data.Get();
        loc.position.v = position.v;
        g_clientExoApp->pathfindingWorld->GetCellData((void*)&loc, 0, &subset);
        SetLightSubsetIndex(subset);
    }
}

// From src/Game/0x006A6080_CCCreature_RaiseAttackImpact.cpp
// FUNCTION: 0x006A6080
void CCCreature::RaiseAttackImpact(void* swing, void* impact)
{
    if (swing == 0 || impact == 0 || *(int*)impact == 0)
        return;
    unsigned int id = CGameObject_data.Get();
    CScriptEvent* ev = new CScriptEvent();
    ev->type = 0x1d;
    ev->creator = id;
    ev->SetObject(0, id);
    ev->SetObject(1, *(int*)((char*)impact + 4));
    ev->target = *(unsigned int*)((char*)impact + 4);
    ev->SetInteger(0, *(int*)impact);
    ev->SetInteger(1, *(int*)((char*)impact + 8));
    g_clientExoApp->aiMaster->AddEventDeltaTime(
        0, 0, (int)CGameObject_data.Get(), (int)CGameObject_data.Get(), 10, (int)ev);
    if (*(int*)impact == 0 || *(int*)impact == 3)
        return;
    Equipment* eq = equipment.Get();
    CCItem* pc = eq->slots.ItemIn(0xd);
    if (pc == 0) {
        bool right = SwingIsMainHand(swing);
        eq = equipment.Get();
        pc = eq->slots.ItemIn(!right);
    }
    if (pc != 0)
        pc->QueueOnHitEvents((unsigned int)impact, CGameObject_data.Get());
    CCCreature* other = g_clientExoApp->GetCreatureById(*(unsigned int*)((char*)impact + 4));
    if (other != 0) {
        Equipment* oq = other->equipment.Get();
        CCItem* pc2 = oq->slots.ItemIn(4);
        if (pc2 != 0)
            pc2->QueueOnHitEvents((unsigned int)impact, *(unsigned int*)((char*)impact + 4));
    }
}

// From src/Game/0x006A62F0_CCCreature_OnAnimEventDeathblowDamage.cpp
// FUNCTION: 0x006A62F0
void CCCreature::OnAnimEventDeathblowDamage(AnimEvent* event)
{
    if (!CanBleed())
        return;
    int iVar3 = 0x3f7;
    if (event != 0) {
        event = (AnimEvent*)event->value; // the original reuses the parameter's register for the text
        ECBase::ECString s((const wchar_t*)event);
        int r = s.WideToLongSigned();
        if (r != 0)
            iVar3 = r;
    }
    CGameEffect* effect = new CGameEffect(4);
    if (effect != 0) {
        effect->durationType = 1;
        effect->SetInteger(0, iVar3);
        effect->duration = 0; // duration at +0x2c
        unsigned int id = CGameObject_data.Get();
        CGameEffect::SetCreatorFromObjectId(effect, id);
        AddEffect(effect);
    }
}

// From src/Game/0x006A6400_CCCreature_FindAbilityItem.cpp
// FUNCTION: 0x006A6400
void* CCCreature::FindAbilityItem(int abilityId, ECBase::ECString* tag, bool allowAny)
{
    void* fallback = 0;
    ItemLocation* loc = inventory.Get()->backpack.Get();
    unsigned int count = loc->ItemLocation::GetItemCount();
    for (unsigned int i = 0; i < count; ++i) {
        CCItem* item = loc->GetItemByIndex(i);
        if (item != 0 && item->abilityId.Get() == (unsigned int)abilityId) {
            if (tag->size() == 0)
                return item;
            if (item->tagText.EqualsNoCase(tag))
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
    if (appearance != 0) {
        unsigned int row = appearance->GetSlotBaseItem(slot);
        int a4, a3, a1, a2;
        a1 = -1;
        a2 = -1;
        a4 = -1;
        a3 = -1;
        if (g_rules->GetInt(6, row, 0x7083f7d4, &a1) && g_rules->GetInt(6, row, 0xa4c2c80b, &a2)
            && g_rules->GetInt(6, row, 0x9cc4a4af, &a3) && g_rules->GetInt(6, row, 0x48859b70, &a4)) {
            if (local_11 != 0)
                value = (local_12 != 0) ? (unsigned char)a4 : (unsigned char)a3;
            else
                value = (local_12 != 0) ? (unsigned char)a1 : (unsigned char)a2;
        }
    }
    AttachWeaponPart(static_cast<AnimBaseWield*>(animBase), appearance, slot, value);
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
    if (slot == 0 || slot == 1) {
        bVar1 = true;
    } else {
        bVar1 = false;
    }
    if (cVar2 != 0 && !bVar1) {
        HandleEquipAnimationEvent(3);
        HandleEquipAnimationEvent(4);
        return;
    }
    UpdateWeaponTrees(0, 0);
}

// From src/Game/0x006A6740_CCCreature_ConsumeAmmunition.cpp
// FUNCTION: 0x006A6740
void CCCreature::ConsumeAmmunition()
{
    Equipment* eq = equipment.Get();
    CCItem* loc = eq->slots.ItemIn(2);
    if (loc != 0) {
        if (!loc->defaultAmmo.Get()) {
            int rule = 0;
            unsigned short row = loc->baseItemRow;
            g_rules->GetInt(6, row, 0x15032bb, &rule);
            if (rule != 0) {
                ItemMove move = ItemLocation::RemoveItemFromItsLocation(loc, 1);
                if (move.success == 1 && move.item != 0) {
                    delete move.item;
                }
                eq = equipment.Get();
                if (eq->slots.ItemIn(2) == 0) {
                    eq = equipment.Get();
                    CCItem* w = eq->slots.ItemIn(0);
                    if (w != 0) {
                        int ammo = 0;
                        unsigned short row2 = w->baseItemRow;
                        g_rules->GetInt(6, row2, 0xe6203b7e, &ammo);
                        if (ammo != 0) {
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
void CCCreature::SetGender(int gender)
{
    appearance->SetGender((unsigned char)gender);
    unsigned int a = GetParty()->leader.Get();
    unsigned int b = CGameObject_data.Get();
    if (a != b)
        return;
    if (appearance->gender == 2) {
        g_tlkTable->SetGender(DAT_00AF1111);
        return;
    }
    g_tlkTable->SetGender(DAT_00AF1110);
}

// From src/Game/0x006A6D90_CCCreature_SetBodyOverlayWeightSlot0.cpp
// FUNCTION: 0x006A6D90
void CCCreature::SetBodyOverlayWeightSlot0(float blend)
{
    if (animBase == 0)
        return;
    unsigned short ty = appearance->appearanceType;
    bool c = (ty == 3);
    bool bVar3 = c && (GetGender() == 2);
    bool bVar1 = movementController.combatSpeed;
    if (!bVar3) {
        Equipment* pEVar5 = equipment.Get();
        CCItem* iVar6 = pEVar5->slots.ItemIn(4);
        bool bOk = true;
        if (iVar6 != 0) {
            ECBase::ECString local_2c;
            unsigned short u = iVar6->baseItemRow;
            g_rules->GetString(6, u, 0x543cc507, &local_2c);
            if (local_2c.size() != 0 && !bVar1) {
                animBase->SetWeightRequest(0, 1, CRules::GetGlobalFloat(0x13, 0x3fc13de1, 0.1f), blend);
                bOk = false;
            }
        }
        if (!bOk)
            return;
        animBase->weightRequests.SetRequest(0, 1, 0.0f, blend);
    } else {
        Equipment* pEVar5 = equipment.Get();
        CCItem* iVar6 = pEVar5->slots.ItemIn(4);
        float local_30 = 0.0f;
        if (!bVar1 && iVar6 != 0) {
            int uVar2 = iVar6->baseItemRow;
            if (uVar2 >= 9) {
                if (uVar2 > 11) {
                    if (uVar2 == 12)
                        local_30 = 0.2f;
                    else
                        local_30 = 0.1f;
                } else
                    local_30 = 0.15f;
            } else
                local_30 = 0.1f;
        }
        animBase->weightRequests.SetRequest(0, 1, local_30, blend);
    }
}

// From src/Game/0x006A6F60_CCCreature_SetBodyOverlayWeightSlot1.cpp
// FUNCTION: 0x006A6F60
void CCCreature::SetBodyOverlayWeightSlot1(float blend)
{
    if (animBase != 0) {
        float local = 0.0f;
        bool isT3 = false;
        if (!movementController.combatSpeed)
            isT3 = appearance->appearanceType == 3;
        if (isT3) {
            if (GetGender() == 1)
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
    Physics::PhysicsActor* actor = FindCoarseSelectionActor();
    if (actor == 0) {
        CreateCoarseSelectionActor();
        return;
    }
    Math::Vector4f pos(position.x, position.y, position.z, 1.0f);
    if (IsDead()) {
        pos.z = pos.z - GetHeight(0);
    } else {
        float r = appearance->radius;
        if (GetHeight(0) >= r * 2.0f)
            pos.z = (float)(pos.z - appearance->radius * 1.600000023841858);
        else
            pos.z = (float)(pos.z - appearance->radius * 1.7999999523162842);
    }
    Math::Matrix4x4f m = Math::Matrix4x4f::TranslationFromVector4(pos);
    actor->SetGlobalPose(m.Floats());
}

// From src/Game/0x006A73E0_CCCreature_HandleMessage_DisplayFloatyMessage.cpp
// FUNCTION: 0x006A73E0
bool CCCreature::HandleMessage_DisplayFloatyMessage(DisplayFloatyMessage* msg)
{
    CCParty* party = g_clientExoApp->GetParty();
    if (party == 0) {
        return false;
    }
    bool inParty = party->IsInParty(CGameObject_data.Get()) == 1;
    int style = msg->unk24;
    if (style != 1 && style != 2) {
        FloatyLayer::Get()->AddMessageFloaty(this, &msg->text, style, msg->colour, msg->duration);
        return true;
    }
    CClientOptions* opts = g_ClientOptions;
    if (!inParty || !opts->attrD8.Get()) {
        if (!isHostile.Get()) {
            return true;
        }
        if (!opts->attrE8.Get()) {
            return true;
        }
    }
    FloatyLayer::Get()->AddMessageFloaty(this, &msg->text, style, msg->colour, msg->duration);
    return true;
}

// From src/Game/0x006A7D50_CCCreature_SetRacialType.cpp
// FUNCTION: 0x006A7D50
void CCCreature::SetRacialType(int race)
{
    if (stats.Get() != 0) {
        stats.Get()->SetRacialType(race);
    }
    if (appearance != 0) {
        ((Stub*)appearance)->SetDword_0x54(race);
    }
}

// From src/Game/0x006A7D90_CCCreature_GetRacialType.cpp
// FUNCTION: 0x006A7D90
int CCCreature::GetRacialType()
{
    if (stats.Get() != 0) {
        return stats.Get()->GetRacialType();
    }
    if (appearance != 0) {
        return appearance->dw54;
    }
    return -1;
}

// From src/Game/0x006A8680_CCCreature_GetWeaponCombatRating.cpp
// FUNCTION: 0x006A8680
float CCCreature::GetWeaponCombatRating(int hand)
{
    float rating = 0.0f;
    void* mainHand;
    void* offHand;
    GetHandItems(&mainHand, &offHand);
    void* pItem;
    if (hand == 1)
        pItem = g_clientExoApp->GetItemById((unsigned int)mainHand);
    else
        pItem = g_clientExoApp->GetItemById((unsigned int)offHand);
    if (pItem != 0) {
        g_rules->GetFloat(6, (unsigned int)*(unsigned short*)((char*)pItem + 0x464), 0xa2ce7725, &rating);
    }
    return rating;
}

// From src/Game/0x006A86F0_CCCreature_GetWeaponBaseDamage.cpp
// FUNCTION: 0x006A86F0
int CCCreature::GetWeaponBaseDamage(int hand)
{
    int result = 0;
    void* mainHand;
    void* offHand;
    GetHandItems(&mainHand, &offHand);
    void* pvVar2;
    if (hand == 1) {
        pvVar2 = g_clientExoApp->GetItemById((unsigned int)mainHand);
    } else {
        pvVar2 = g_clientExoApp->GetItemById((unsigned int)offHand);
    }
    if (pvVar2 != 0) {
        unsigned short row = *(unsigned short*)((char*)pvVar2 + 0x464);
        bool bVar1 = g_rules->GetInt(6, row, 0x3f1a84f6, &result);
        if (!bVar1) {
            return 0;
        }
    }
    return result;
}

// From src/Game/0x006A87E0_CCCreature_GetHandWeaponArmourPenetration.cpp
// FUNCTION: 0x006A87E0
float CCCreature::GetHandWeaponArmourPenetration(void* target, int hand)
{
    float result = 0.0f;
    void* offHand;
    void* mainHand;
    GetHandItems(&mainHand, &offHand);
    void* item;
    if (hand == 1) {
        item = g_clientExoApp->GetItemById((unsigned int)mainHand);
    } else {
        item = g_clientExoApp->GetItemById((unsigned int)offHand);
    }
    if (item != 0) {
        float v = 0.0f;
        g_rules->GetFloat(6, *(unsigned short*)((char*)item + 0x464), 0x16731bcd, &v);
        double d = (double)v + 0.0;
        result = (float)d;
    }
    return result;
}

// From src/Game/0x006A8A40_CCCreature_RemoveAbility.cpp
// FUNCTION: 0x006A8A40
void CCCreature::RemoveAbility(int abilityId, ECBase::ECString* tag, unsigned char flag)
{
    int mode = flag ? 2 : 3;
    stats.Get()->RemoveAbility(abilityId, 4, tag, mode);
}

// From src/Game/0x006A8A70_CCCreature_AddAbility.cpp
// FUNCTION: 0x006A8A70
void CCCreature::AddAbility(int abilityId, void* sourceObject)
{
    int v = ((SmartData::Attribute<int>*)((char*)sourceObject + 4))->Get();
    stats.Get()->AddAbility(abilityId, 4, v);
}

// From src/Game/0x006A8AA0_CCCreature_GetAppearanceHasTurnAttacks.cpp
// FUNCTION: 0x006A8AA0
unsigned char CCCreature::GetAppearanceHasTurnAttacks()
{
    unsigned int key = appearance->appearanceType;
    void* p = g_appearanceCache.GetEntry(key);
    return static_cast<AppearanceCache::AppearanceEntry*>(p)->flag98.v;
}

// From src/Game/0x006A8EE0_CCCreature_MeleeRingSpot.cpp
// FUNCTION: 0x006A8EE0
unsigned char CCCreature::MeleeRingSpot(unsigned int attackerId, Math::Vector4f* out, float space, bool claim, int flag)
{
    unsigned char lifted = 0;
    unsigned char result = 0;
    CCCreature* creature = g_clientExoApp->GetCreatureById(attackerId);
    if (creature != 0) {
        float offset = reinterpret_cast<MeleeRing*>(creature->meleeRings.At(0))->offset;
        lifted = creature->Movement()->parameters->stamped;
        if (lifted) {
            MovementPath* path = creature->Movement();
            path->LiftObstacle();
        }
        unsigned int area = creature->areaId;
        result = meleeRings.ClaimNearest(
            out, attackerId, (void*)area, &creature->position, creature->PersonalSpace(), offset, claim);
        if (lifted) {
            creature->PlaceObstacle();
        }
    }
    return result;
}

// From src/Game/0x006A90D0_CCCreature_HasLootableItems.cpp
// FUNCTION: 0x006A90D0
bool CCCreature::HasLootableItems()
{
    int n = inventory.Get()->money.Get()->total.Get();
    if (n > 0)
        return true;
    // 0x0069FA00 is named ItemRepository::CountItemsIf upstream but is called with ecx = the Equipment and the
    // Inventory (both ItemLocations): no class between ItemLocation and ItemRepository holds it in the headers yet.
    if (reinterpret_cast<ItemRepository*>(equipment.Get())->CountItemsIf((bool (*)(void*))&CCItem::IsDroppableByte) > 0)
        return true;
    int c = reinterpret_cast<ItemRepository*>(inventory.Get())->CountItemsIf((bool (*)(void*))&CCItem::IsDroppableByte);
    if (c > 0)
        return true;
    return false;
}

// From src/Game/0x006A9390_CCCreature_ForScript_InteractWithObject.cpp
// FUNCTION: 0x006A9390
void CCCreature::ForScript_InteractWithObject(int a1, bool a2, int a3, int a4, int a5, bool a6, bool a7)
{
    field_C74 = a3;
    field_C78 = a4;
    field_C7C = a5;
    field_C80 = a6;
    if (GetCurrentCommandType() != 0x25) {
        QueueInteractCommand(a1, a2, a7);
    }
}

// From src/Game/0x006A93F0_CCCreature_HandleEmptiedBodyBag.cpp
// FUNCTION: 0x006A93F0
void CCCreature::HandleEmptiedBodyBag(bool param)
{
    RemoveInteractiveEffect();
    SetObjectInteractive(false);
    if (param) {
        bodyBagId = 0xffffffff;
    }
    if (CanCorpseDecay()) {
        SetDecayDelay(0);
    }
}

// From src/Game/0x006AABB0_CCCreature_OnDeathblowAttackEvent.cpp
// FUNCTION: 0x006AABB0
bool CCCreature::OnDeathblowAttackEvent(void* event)
{
    int animId = GetDeathblowAttackAnimationId();
    if (animId != 0) {
        ResetRootMotion();
        Play(animId, 1.0f, DAT_00AE2E00, 0);
        return true;
    }
    return false;
}

// From src/Game/0x006AAC00_CCCreature_OnEquipAnimationEvent.cpp
// FUNCTION: 0x006AAC00
bool CCCreature::OnEquipAnimationEvent(void* event)
{
    HandleEquipAnimationEvent(*(unsigned int*)event);
    return true;
}

// From src/Game/0x006AAC20_CCCreature_OnDecapitateEvent.cpp
// FUNCTION: 0x006AAC20
bool CCCreature::OnDecapitateEvent(void* event)
{
    appearance->decapitated = 1;
    CAppearance* ap = appearance;
    AnimBase* model = GetAnimation();
    CAppearance::UpdateHeadPartVisibility(ap, model);
    return true;
}

// From src/Game/0x006AAE00_CCCreature_SetCursorTargeted.cpp
// FUNCTION: 0x006AAE00
void CCCreature::SetCursorTargeted(bool targeted)
{
    cursorTargeted = targeted;
    UpdateSelectionRing(0);
}

// From src/Game/0x006AB100_CCCreature_HasLootableBodyBag.cpp
// FUNCTION: 0x006AB100
bool CCCreature::HasLootableBodyBag()
{
    if (!IsDead())
        return false;

    unsigned int id = bodyBagId;
    CClientExoApp* app = g_clientExoApp;
    CCPlaceable* bag = app->GetPlaceableById(id);
    if (bag == 0) {
        _ReadWriteBarrier();
        return false;
    }
    if (!bag->GetAction(0)) {
        _ReadWriteBarrier();
        return false;
    }
    if (!HasLootableItems()) {
        ItemLocation* inventory = bag->inventory.Get();
        if (inventory->ItemLocation::GetItemCount() == 0)
            return false;
    }
    return true;
}

// From src/Game/0x006AB380_CCCreature_HandleMessage_SwitchWeaponSetMessage.cpp
// FUNCTION: 0x006AB380
bool CCCreature::HandleMessage_SwitchWeaponSetMessage(void* message)
{
    int type = GetCurrentCommandType();
    if (type == 1 || type == 0x19) {
        ForScript_ClearAllCommands(1, 0);
    }
    ForScript_SwitchWeaponSet(-1);
    CCCreatureStats* s = stats.Get();
    s->UpdateQuickbarUsable();
    return true;
}

// From src/Game/0x006AB440_CCCreature_GetOrCreateSubActionProgress.cpp
// FUNCTION: 0x006AB440
SubActionProgress* CCCreature::GetOrCreateSubActionProgress()
{
    if (subActionProgress == 0) {
        subActionProgress = new SubActionProgress();
    }
    return subActionProgress;
}

// From src/Game/0x006AB5B0_CCCreature_SetMaxHealth.cpp
// FUNCTION: 0x006AB5B0
void CCCreature::SetMaxHealth(int value)
{
    if (stats.Get() != 0) {
        float fv = (float)value;
        CreatureProperties* props = &(*stats.GetValueAddress())->properties;
        if (props->size() > 7 && (*props)[7] != 0) {
            CreatureProperty** pp = props->GetProperty(7);
            CreatureProperty* o = *pp;
            o->SetCurrent(fv);
        }
        props->dirty = 1;
    }
}

// From src/Game/0x006ABA40_CCCreature_EnterCombat.cpp
// FUNCTION: 0x006ABA40
void CCCreature::EnterCombat()
{
    static int s_weaponDrawDelayMinMs = 0;
    static int s_weaponDrawDelayMaxMs = 0;
    if (ForScript_IsHumanoid()) {
        if (!combatData->WeaponsDrawn()) {
            if (GetCurrentCommandType() == 0) {
                int minMs = s_weaponDrawDelayMinMs;
                int delay = (minMs <= 0 ? 0 : -1) & minMs;
                int span = s_weaponDrawDelayMaxMs - minMs;
                if (span > 0)
                    delay += rand() % span;
                CDataArrays* arr = new CDataArrays();
                arr->SetInteger(0, 1);
                arr->SetInteger(1, delay);
                QueueNewCommand(0x27, (int)arr, 0, 0, 0, 0, 0);
            } else if (movementController.state != 0) {
                if (!(unsigned char)IsAnimationActive(100)) {
                    if (!(unsigned char)IsAnimationActive(0x6d))
                        PlayOverlayAnimation(0x6c, 0, 3.0f);
                }
            }
        }
    } else {
        if (GetCurrentCommandType() == 0) {
            CDataArrays* arr = new CDataArrays();
            arr->SetInteger(0, 100);
            arr->SetInteger(3, 1);
            QueueNewCommand(0xe, (int)arr, 1, 1, 0, -1, 1);
            return;
        }
    }
    SetCombatTrees(1);
}

// From src/Game/0x006ABBF0_CCCreature_LeaveCombat.cpp
// FUNCTION: 0x006ABBF0
void CCCreature::LeaveCombat()
{
    static int s_weaponSheatheDelayMinMs;
    static int s_weaponSheatheDelayMaxMs;

    combatData->attackTargetId = -1;
    bool humanoid = ForScript_IsHumanoid();
    if (humanoid) {
        CCCombatData* cd = combatData;
        unsigned char flag = cd->templateWeaponsDrawn;
        _ReadWriteBarrier();
        if (flag)
            return;
        if (cd->WeaponsDrawn() == 1) {
            if (movementController.state != 0) {
                if (!(unsigned char)IsAnimationActive(0x65)) {
                    if (!(unsigned char)IsAnimationActive(0x6c)) {
                        PlayOverlayAnimation(0x6d, 0, 3.0f);
                        return;
                    }
                }
                return;
            } else {
                int minMs = s_weaponSheatheDelayMinMs;
                int delay = ((minMs <= 0) - 1) & minMs;
                int range = s_weaponSheatheDelayMaxMs - minMs;
                if (range > 0)
                    delay += rand() % range;
                CDataArrays* arr = new CDataArrays();
                arr->SetInteger(0, 0);
                arr->SetInteger(1, delay);
                QueueNewCommand(0x27, (int)arr, 0, 0, 0, 0, 0);
                return;
            }
        }
    } else {
        if (GetCurrentCommandType() == 0) {
            CDataArrays* arr = new CDataArrays();
            arr->SetInteger(0, 0x65);
            arr->SetInteger(3, 1);
            QueueNewCommand(0xe, (int)arr, 1, 1, 0, -1, 1);
            return;
        }
    }
    SetCombatTrees(0);
}

// From src/Game/0x006AC230_CCCreature_IsPerceivingHostiles.cpp
// FUNCTION: 0x006AC230
bool CCCreature::IsPerceivingHostiles()
{
    bool found = false;
    DefaultSet<int>::Iterator it;
    int otherId = perceivedIds.Begin(it);
    while (it.second) {
        if (IsHostileTo(otherId) == 1) {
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
    static unsigned int s_ringTableIds[9] = { 125, 126, 127, 128, 129, 130, 131, 132, 133 };
    CCCreature* volatile self = this;
    unsigned int i;
    MeleeRings* rings = &meleeRings;
    rings->DestroyRings();
    unsigned int appearanceType = appearance->appearanceType;
    float lo;
    float fc = PersonalSpace();
    float f10 = 0.0f;
    float f14 = 0.0f;
    float f18 = 0.0f;
    unsigned char b19 = 0;
    g_rules->GetFloat(2, appearanceType, 0x6b668b36, &f10);
    g_rules->GetFloat(2, appearanceType, 0x126d9f8a, &f14);
    g_rules->GetFloat(2, appearanceType, 0xed58b0c9, &f18);
    g_rules->GetBool(2, appearanceType, 0x7acd13ee, &b19);

    lo = -s_meleeRingOffsetLimit;
    double old = f18;
    if (lo < old)
        f18 = old;
    else
        f18 = lo;
    f18 = f18 < s_meleeRingOffsetLimit ? (lo < old ? old : lo) : s_meleeRingOffsetLimit;
    f18 = (volatile float&)f18 * 0.6000000238418579; // 0x00B0F500 CCCreature::s_bodyRadiusScale
    i = 0;

    MeleeRing* r = reinterpret_cast<MeleeRing*>(rings->At(0));
    r->radius = fc + 1.2000000476837158;
    r->countIndex = 0;
    r->BuildPlaces();
    ((Stub*)r)->SetFloatPair_0x1C(f10, f14);
    r->offset = f18;
    reinterpret_cast<unsigned char&>(r->updateAlways) = b19;

    do {
        GdaStore* store = g_rules->gdaStore;
        C2DASource* t = store->FindTable(s_ringTableIds[i]);
        if (t != 0) {
            int crust = 0;
            if (!t->GetIntByRowId(appearanceType, 0xcc54d0c, &crust)) {
                break;
            }
            t->GetFloatByRowId(appearanceType, 0xae283c02, &fc);
            t->GetFloatByRowId(appearanceType, 0x6b668b36, &f10);
            t->GetFloatByRowId(appearanceType, 0x126d9f8a, &f14);
            t->GetBoolByRowId(appearanceType, 0x7acd13ee, &b19);
            r = reinterpret_cast<MeleeRing*>(rings->At(i + 1));
            r->radius = fc + 1.2000000476837158;
            r->countIndex = 0;
            r->BuildPlaces();
            ((Stub*)r)->SetFloatPair_0x1C(f10, f14);
            reinterpret_cast<unsigned char&>(r->updateAlways) = b19;
            r->crustId = crust;
        }
        i = i + 1;
    } while (i < 9);

    for (unsigned int j = 0; j < rings->rings.InlineSize(); ++j) {
        self->UpdateMeleeRingCentre((int)j);
    }
}

// From src/Game/0x006ACEB0_CCCreature_MeetsItemRequirement.cpp
// FUNCTION: 0x006ACEB0
bool CCCreature::MeetsItemRequirement(CCItem* item, float param2)
{
    bool result = false;
    if (item != 0) {
        float local = 0.0f;
        int prop = 0;
        item->GetRequirement(*(int*)&param2, &prop, &local, this);
        CCCreatureStats* s = stats.Get();
        param2 = ((CreatureProperties*)((char*)s + 0x190))->GetTotal(prop);
        result = !(GetParty() != 0 && GetParty()->IsInPartyPool(CGameObject_data.Get())) || (param2 < 1e-6f)
            || (local <= param2);
    }
    return result;
}

// From src/Game/0x006AD8F0_CCCreature_UpdateMovementSoundState.cpp
// FUNCTION: 0x006AD8F0
void CCCreature::UpdateMovementSoundState(float dt)
{
    UpdateSoundEmitters(dt);
    int state = movementController.state;
    unk958 = (unsigned char)state;
    switch ((unsigned char)state) {
    case 1:
    case 4: {
        dt = unk954 - dt;
        unk954 = dt;
        if (dt < 0.0f)
            unk954 = 0.0f;
        return;
    }
    case 0:
    case 3:
        unk954 = 0.0f;
        return;
    case 2: {
        // Keep the elapsed value in x87 before reading the current level.
        double delta = *(volatile float*)&dt;
        _ReadBarrier();
        dt = (float)(delta + unk954);
        unk954 = dt;
        if (dt > 1.0f)
            unk954 = 1.0f;
        return;
    }
    default:
        return;
    }
}

// From src/Game/0x006AD9A0_CCCreature_GetMoveToLocationTarget.cpp
// FUNCTION: 0x006AD9A0
bool CCCreature::GetMoveToLocationTarget(Math::Vector4f* targetOut)
{
    ECStack<Command*>* st = reinterpret_cast<ECStack<Command*>*>(&commandQueue);
    Command* cmd;
    if (!commandQueue.empty()) {
        ECStack<Command*>::Cursor pr;
        Command* v = *st->Top(&pr);
        if (pr.second) {
            do {
                if (v != 0 && v->type == 0x14) {
                    cmd = v;
                    goto found;
                }
                v = *st->GetPrev(&pr);
            } while (pr.second);
        }
    }
    {
        Command* cur = reinterpret_cast<Command*>(GetCurrentCommand());
        if (cur == 0 || cur->type != 0x14) {
            return false;
        }
        cmd = cur;
    }
found:
    targetOut->v = cmd->data->GetVector(0)->v;
    if (cmd->data->GetFlag(6) == 1) {
        return true;
    }
    return false;
}

// From src/Game/0x006ADE40_CCCreature_TurnToAngle.cpp
// FUNCTION: 0x006ADE40
void CCCreature::TurnToAngle(float angle)
{
    float rad = (float)(-angle * 0.017453279346227646);
    float s, c;
    DAO_SinCos(rad, &s, &c);
    Math::Vector4f v(s, c, 0.0f);

    Command* node = currentActionQueue->command;
    if (node != 0 && node->type == 0x29) {
        ECBase::ECList<SubAction*>* list = &currentActionQueue->subActions;
        ECBase::ECList<SubAction*>::Cursor pr;
        SubAction** it = list->GetFirst(&pr);
        SubAction* sub = *it;
        while (pr.second == 1) {
            if (sub != 0 && sub->type == 0x28) {
                CDataArrays* d = sub->data;
                if (d != 0) {
                    d->SetVector(0, &v);
                    return;
                }
            }
            it = list->GetNext_0xC(&pr);
            sub = *it;
        }
    } else {
        ECBase::ECList<Command*>::Cursor pr;
        Command** it = commandQueue.GetFirst(&pr);
        node = *it;
        while (pr.second) {
            if (node != 0 && node->type == 0x29) {
                CDataArrays* d = node->data;
                if (d != 0) {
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
void CCCreature::MoveToLocation(Math::Vector4f* point, int run, float distance, int playerIssued, int delay)
{
    Command* obj = currentActionQueue->command;
    if (obj == 0 || obj->type != 0x14) {
        QueueMoveToLocation(point, run, distance, playerIssued, delay, 0, 0, 1, -1, 0, 0);
        return;
    }
    obj->playerIssued = 1;
    ECBase::ECList<SubAction*>* list = &currentActionQueue->subActions;
    ECBase::ECList<SubAction*>::Cursor pr;
    SubAction** slot = list->GetFirst(&pr);
    SubAction* node = *slot;
    while (pr.second == 1) {
        if (node != 0 && node->type == 0xe) {
            CDataArrays* d = node->data;
            if (d != 0) {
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
    if (obj->data != 0) {
        obj->data->SetVector(0, point);
        obj->data->SetFlag(6, playerIssued);
    }
}

// From src/Game/0x006AE2B0_CCCreature_IsInsideTriggerOrAOE.cpp
// FUNCTION: 0x006AE2B0
bool CCCreature::IsInsideTriggerOrAOE(unsigned int id)
{
    return triggerSet.VectorContains(id);
}

// From src/Game/0x006AE550_CCCreature_RefreshCommandDisplayStrings.cpp
// FUNCTION: 0x006AE550
void CCCreature::RefreshCommandDisplayStrings()
{
    Command* cmd = (Command*)GetCurrentCommand();
    if (cmd) {
        currentAction.Set(cmd->GetDisplayName());
        currentActionIcon.Set(cmd->GetIconName());
    } else {
        currentAction.Set(LocString());
        currentActionIcon.Set(ECBase::ECString());
    }
    Core::ListQueue<Command*>* queue = &commandQueue;
    if (queue->size() && queue->front()) {
        cmd = queue->front();
        if (cmd) {
            pendingAction.Set(cmd->GetDisplayName());
            pendingActionIcon.Set(cmd->GetIconName());
        } else {
            pendingAction.Set(LocString());
            pendingActionIcon.Set(ECBase::ECString());
        }
    } else {
        pendingAction.Set(LocString());
        pendingActionIcon.Set(ECBase::ECString());
    }
}

// From src/Game/0x006AE780_CCCreature_UpdatePartyAreaSlot.cpp
// FUNCTION: 0x006AE780
void CCCreature::UpdatePartyAreaSlot()
{
    CCParty* party = g_clientExoApp->GetParty();
    bool inParty = g_clientExoApp->GetParty()->IsInParty(CGameObject_data.Get()) == 1;
    bool selected = inParty && party->IsSelected(CGameObject_data.Get());
    struct Locals {
        Math::Vector4f pos;
        Vector3 zero;
    };
    __declspec(align(16)) Locals loc;
    Math::Vector4f& pos = loc.pos;
    Vector3& zero = loc.zero;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    if (!inParty || !selected || IsDead() || !GetMoveToLocationTarget(&pos)) {
        if (pooledVfxHandle != -1) {
            ReleaseAreaSlot();
        }
        return;
    }
    if (pooledVfxHandle != -1) {
        if (Vector3::NotEquals((const Vector3*)&areaSlotPosition, (const Vector3*)&pos)) {
            ReleaseAreaSlot();
            zero.x = 0.0f;
            zero.y = 0.0f;
            zero.z = 0.0f;
            ReserveAreaSlot(&pos, zero);
            goto store;
        }
        if (pooledVfxHandle != -1) {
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

// From src/Game/0x006B3070_CCCreature_ReattachAreasOfEffect.cpp
// FUNCTION: 0x006B3070
int CCCreature::ReattachAreasOfEffect(const Math::Vector4f* position, unsigned int areaId)
{
    CCArea* area = g_clientExoApp->GetAreaById(areaId);
    ECBase::ECDynArray<unsigned int> local(0);
    int result = 0;
    int hasTriggers = 0 < triggerSet.size();
    if (area == 0 || !static_cast<unsigned char>(IsActive()) || IsDead()) {
        areaId = 0;
    } else {
        areaId = area->GetAreasOfEffectAffecting(*position, local);
        if (!IsInConversation()) {
            for (unsigned int index = 0; index < ownedAreasOfEffect.size(); ++index) {
                CCAreaOfEffectObject* obj
                    = (CCAreaOfEffectObject*)g_clientExoApp->GetAreaOfEffectObjectById(ownedAreasOfEffect[index]);
                if (obj != 0) {
                    obj->ReattachToOwner(area, position);
                    local.FindOrAppend(*(unsigned int*)ownedAreasOfEffect.At(index));
                }
            }
        }
    }
    if ((hasTriggers || areaId != 0) && UpdateTriggerSet(&local) == 1) {
        triggerSet = local;
        result = 1;
    }
    if (movementController.state == 0) {
        MovementPath* path = movementController.path;
        if (path != 0) {
            if (static_cast<unsigned char>(IsActive()))
                PlaceObstacle();
            else
                path->LiftObstacle();
        }
    }
    return result;
}

// From src/Game/0x006B6E60_CCCreature_RemoveFromArea.cpp
// FUNCTION: 0x006B6E60
void CCCreature::RemoveFromArea()
{
    unsigned int id = CGameObject_data.Get();
    CAmbientDialogManager::Get()->Clear(id, false, 1);
    MovementPath* mp = Movement();
    if (mp != 0) {
        mp->Clear();
    }
    CCArea* area = GetArea();
    if (area != 0) {
        area->RemoveFromCreatureTree(this);
        ForScript_ClearAllCommands(true, false);
    }
    Math::Vector4f p;
    p.x = 0.0f;
    p.y = 0.0f;
    p.z = 0.0f;
    ReattachAreasOfEffect(&p, -1);
    for (unsigned int i = 0; i < ownedAreasOfEffect.InlineSize(); ++i) {
        CCObject* o = (CCObject*)g_clientExoApp->GetAreaOfEffectObjectById(ownedAreasOfEffect[i]);
        if (o != 0) {
            o->RemoveFromArea();
        }
    }
    DestroyPhysicsController();
    SetEquippedItemsEffectsActive(false);
    CCObject::RemoveFromArea();
    ResetRootMotion();
}

// From src/Game/0x006B8D20_CCCreature_ForScript_ClearPerceptionList.cpp
// FUNCTION: 0x006B8D20
void CCCreature::ForScript_ClearPerceptionList()
{
    perceivedIds.set.clear();
    pendingHostilityChanged.FUN_005198D0(false);
}

// From src/Game/0x006BA870_CCCreature_EndManualPlacement.cpp
// FUNCTION: 0x006BA870
void CCCreature::EndManualPlacement()
{
    if (manualPlacement != 0) {
        manualPlacement = 0;
        SnapToGround(false);
    }
}

// From src/Game/0x006BC420_CCCreature_RefreshHandItemStealth.cpp
// FUNCTION: 0x006BC420
void CCCreature::RefreshHandItemStealth()
{
    if (handItemStealthDirty != 0) {
        if (isInParty.Get()) {
            if (stealthMode != 0) {
                ForEachHandSlotItem((void*)&CCCreature::ApplyHandItemStealth);
                handItemStealthDirty = 0;
                return;
            }
            ForEachHandSlotItem((void*)&CCCreature::ClearHandItemStealth);
            handItemStealthDirty = 0;
            return;
        }
        AnimBase* anim = GetAnimation();
        if (anim != 0) {
            Graphics::IBaseObject* p = anim->modelLods->currentModel;
            if (p != 0) {
                GraphicsStructures::Object* obj = static_cast<GraphicsStructures::Object*>(p);
                if (obj != 0 && obj->physicsObject != 0) {
                    ApplyShownInRoomFlag();
                    handItemStealthDirty = 0;
                }
            }
        }
    }
}

// From src/Game/0x006BFC80_CCCreature_OnAnimEventDeathblowDieMerge.cpp
// FUNCTION: 0x006BFC80
bool CCCreature::OnAnimEventDeathblowDieMerge(void* animEvent)
{
    int anim = GetKillerDeathAnimation();
    if (anim != 0) {
        ResetRootMotion();
        Play(anim, 1.0f, -1.0f, 0);
        return true;
    }
    return false;
}

// From src/Game/0x0069E690_CCCreature_SwingIsMainHand.cpp
// FUNCTION: 0x0069E690
bool CCCreature::SwingIsMainHand(void* event)
{
    SwingEventText text(*(const wchar_t**)((char*)event + 0x1c));
    int found = ((ECBase::ECString*)&text)->Find(L"|Left", 0);
    return found == -1;
}

// From src/Game/0x0069E9D0_CCCreature_GetLookAt.cpp
// FUNCTION: 0x0069E9D0
LookAt* CCCreature::GetLookAt()
{
    if (lookAt == 0) {
        lookAt = new LookAt(this);
    }
    return lookAt;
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
    if (flags & 0x80) {
        PushInputMode(L"Effect_DisableInput");
    }
    if (flags & 1) {
        PushInputMode(L"Effect_DisableMovement");
    }
}

// From src/Game/0x006A0220_CCCreature_PlayImpactSound.cpp
// FUNCTION: 0x006A0220
void CCCreature::PlayImpactSound(int weaponMaterial, int eventId)
{
    bool bVar2 = false;
    int local_88;

    local_88 = appearance->GetSlotMaterialType(bVar2);
    C2DASource* table = g_rules->gdaStore->FindTable(0x59);
    if (table != 0) {
        table->GetIntByRowId(local_88, 0xbb8ad13b, &local_88);
    }
    StringTemporary name;
    table = g_rules->gdaStore->FindTable(0x99);
    if (table != 0) {
        table->GetStringByRowId(local_88, 0xb49ca166, &name);
    }
    if (name.size() == 0 || ((ECBase::ECString*)&name)->operator==(StringTemporary("INVALID")))
        name = NarrowString_FUN_004C4140("Unknown");
    unsigned int crc
        = ((ECBase::ECString*)&(
               (ECBase::ECString*)&(
                   ((ECBase::ECString*)&name)->*reinterpret_cast<TrimWithGameLifetime>(&ECBase::ECString::Trim))(
                   &DAT_00ADEE0C))
                ->ToLowerAscii())
              ->Crc32();
    StringTemporary result;
    table = g_rules->gdaStore->FindTable(0x9a);
    if (table != 0) {
        if (table->GetStringByRowId(weaponMaterial, crc, &result)) {
            ((SoundManager*)SoundManager::Get())
                ->PlayOneShot((ECBase::ECString*)((SoundName*)&result), (void*)eventId, false, 0);
        }
    }
}

// From src/Game/0x006A04A0_CCCreature_BuildAttackImpactSoundKey.cpp
// FUNCTION: 0x006A04A0
bool CCCreature::BuildAttackImpactSoundKey(void* event, void* key)
{
    unsigned int uVar5 = 0;
    unsigned int uVar4 = 0;
    unsigned int local = 0;
    void* record;
    if (SwingIsMainHand(event)) {
        record = GetMainHandAttackRecord();
    } else {
        record = GetOffHandAttackRecord();
    }
    if (record != 0) {
        int type = *(int*)record;
        if (type == 0 || type == 3 || type == 8) {
            return true;
        }
        typedef void*(__thiscall * GetTargetCall)(CCCreature*, void*);
        AttackTarget* target = (AttackTarget*)((GetTargetCall)&AttackRecord::GetTarget)(this, record);
        if (target != 0) {
            if (target->vf4() != 0) {
                uVar4 = *(unsigned int*)((char*)target->vf4() + 0x930);
                uVar5 = 0x9a;
                local = GetHandWeaponSoundMaterial(event, 0);
            } else {
                if (target->vf9() != 0) {
                    uVar4 = GetHandWeaponSoundMaterial(event, 0);
                    uVar5 = 0x5d;
                    local = *(unsigned short*)((char*)target->vf9() + 0x4f0);
                }
            }
        }
    }
    unsigned int* k = (unsigned int*)key;
    k[0] = 4;
    k[1] = uVar5;
    k[2] = uVar4;
    k[3] = local;
    return true;
}

// From src/Game/0x006A1A30_CCCreature_GetHeight.cpp
// FUNCTION: 0x006A1A30
float CCCreature::GetHeight(bool a)
{
    CAppearance* app = appearance;
    if (app != 0 && !a) {
        return app->height;
    }
    AnimBase* anim = GetAnimation();
    if (anim != 0) {
        Graphics::IBaseObject* n = anim->modelLods->currentModel;
        if (n != 0 && n->AsAnimatable() != 0) {
            GraphicsStructures::ObjectNode* e;
            {
                e = FindNodeNamed(n->AsAnimatable(), L"head");
            }
            if (e != 0) {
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

// From src/Game/0x006A1BF0_CCCreature_EyesLocal.cpp
// FUNCTION: 0x006A1BF0
void CCCreature::EyesLocal(float* out)
{
    __declspec(align(16)) float m[16];
    __declspec(align(16)) float e[16];
    AnimBase* anim = GetAnimation();
    if (anim != 0) {
        Graphics::IBaseObject* model = anim->modelLods->currentModel;
        if (model != 0 && model->AsAnimatable() != 0) {
            GraphicsStructures::ObjectNode* left;
            GraphicsStructures::ObjectNode* right;
            left = FindBoneNamed(model->AsAnimatable(), L"eye_Left");
            right = FindBoneNamed(model->AsAnimatable(), L"eye_Right");
            if (left == 0 || right == 0) {
                left = FindBoneNamed(model->AsAnimatable(), L"LeftEye");
                right = FindBoneNamed(model->AsAnimatable(), L"RightEye");
            }
            if (left != 0 && right != 0) {
                __declspec(align(16)) float v1[4];
                __declspec(align(16)) float v2[4];
                left->GetBindMatrices(m, e);
                Math::Matrix4x4f::MultiplyVector4(v1, m, (float*)Math::Vector4f::UnitW());
                right->GetBindMatrices(m, e);
                Math::Matrix4x4f::MultiplyVector4(v2, m, (float*)Math::Vector4f::UnitW());
                out[0] = (v1[0] + v2[0]) * 0.5f;
                out[1] = (v1[1] + v2[1]) * 0.5f;
                out[2] = (v1[2] + v2[2]) * 0.5f;
                return;
            }
            GraphicsStructures::ObjectNode* head;
            head = FindBoneNamed(model->AsAnimatable(), L"Head");
            if (head != 0) {
                __declspec(align(16)) float v[4];
                head->GetBindMatrices(m, e);
                Math::Matrix4x4f::MultiplyVector4(v, m, (float*)Math::Vector4f::UnitW());
                out[0] = v[0];
                out[1] = v[1];
                out[2] = v[2];
                return;
            }
        }
    }
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = g_defaultCreatureHeight;
}

// From src/Game/0x006A1FD0_CCCreature_HandleMessage_AcquireAllItemsMessage.cpp
// FUNCTION: 0x006A1FD0
unsigned char CCCreature::HandleMessage_AcquireAllItemsMessage(AcquireAllItemsMessage* msg)
{
    InventoryFlagsGuard guard;
    ItemMove move = MoveAllItemsIn(msg->unk4);
    if (!move.success) {
        Messages::Send(GUI::InvokeCallbackMessage(L"inventory", L"Inventory.FlashFullOverlay", *move.message.GetText()),
            g_clientExoApp->guiSystem);
    }
    return move.success;
}

// From src/Game/0x006A29A0_CCCreature_CreateBackpack.cpp
// FUNCTION: 0x006A29A0
void CCCreature::CreateBackpack()
{
    Inventory* inv = 0;
    inv = new Inventory(CreatureOwnerId(this), 9, 12);
    inventory.Set(inv);
}

// From src/Game/0x006A2CC0_CCCreature_GetParty.cpp
// FUNCTION: 0x006A2CC0
CCParty* CCCreature::GetParty()
{
    CCPlayer* p = g_clientExoApp->player;
    if (p != 0) {
        return p->party;
    }
    return 0;
}

// From src/Game/0x006A2EE0_CCCreature_OnItemAdded.cpp
// FUNCTION: 0x006A2EE0
void CCCreature::OnItemAdded(void* item)
{
    if (GetParty() != 0) {
        unsigned int id = CGameObject_data.Get();
        if (GetParty()->IsInParty(id)) {
            ItemPossessor::OnItemAdded(item);
            return;
        }
    }
    InventoryFlagGuard guard;
    ItemPossessor::OnItemAdded(item);
}

// From src/Game/0x006A2FA0_CCCreature_OnItemRemoved.cpp
// FUNCTION: 0x006A2FA0
void CCCreature::OnItemRemoved(void* item)
{
    if (GetParty() != 0) {
        unsigned int id = CGameObject_data.Get();
        if (!GetParty()->IsInParty(id)) {
            InventoryFlagScope scope(2);
            ItemPossessor::OnItemRemoved(item);
            return;
        }
    }
    ItemPossessor::OnItemRemoved(item);
}

// From src/Game/0x006A3AD0_CCCreature_CanCorpseDecay.cpp
// FUNCTION: 0x006A3AD0
bool CCCreature::CanCorpseDecay()
{
    if (!decayDelaySet) {
        if ((!canDiePermanently || creaturePoolRef) && !combatantType
            && (!g_clientExoApp->GetParty()
                || !g_clientExoApp->GetParty()->IsInPartyPool(
                    ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>*)((char*)this + 4))
                        ->Get()))) {
            ScriptVariableTable* sb = (ScriptVariableTable*)((char*)this + 0x2e0);
            if (!sb || GetLocal(sb) <= 0) {
                int behaviour = GetDecayBehaviour();
                return behaviour == 0 || behaviour == 3;
            }
        }
        return false;
    }
    return true;
}

// From src/Game/0x006A3D00_CCCreature_InMeleeReach.cpp
// FUNCTION: 0x006A3D00
int CCCreature::InMeleeReach(CCCreature* other, Math::Vector4f* param_2)
{
    float fVar3 = (float)(CCObject::PersonalSpaces((int*)other, (int*)this) + (double)1.2f);
    __m128 d = _mm_sub_ps(other->position.v, position.v);
    float d2 = (d.m128_f32[1] * d.m128_f32[1] + d.m128_f32[0] * d.m128_f32[0]) + d.m128_f32[2] * d.m128_f32[2];
    float dist = sqrtf(d2);
    if (dist <= fVar3) {
        if (SubActions::WithinBand(&other->position, param_2, 1.2f, 0.0f)) {
            return 1;
        }
    }
    return 0;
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

// From src/Game/0x006A5510_CCCreature_UpdateVegetationSound.cpp
// FUNCTION: 0x006A5510
void CCCreature::UpdateVegetationSound(const float* position)
{
    if (Audio::ShouldPlayMovementSound(this)) {
        __m128 pos;
        pos.m128_f32[0] = this->position.x;
        pos.m128_f32[1] = this->position.y;
        pos.m128_f32[2] = this->position.z;
        if (position != 0) {
            pos = *(const __m128*)position;
        }
        {
            __m128 diff = _mm_sub_ps(vel9F0, pos);
            float dist = diff.m128_f32[0] * diff.m128_f32[0] + diff.m128_f32[1] * diff.m128_f32[1]
                + diff.m128_f32[2] * diff.m128_f32[2];
            if (dist > unkA00) {
                unsigned int rowId = GetVegetationSoundRow();
                if (0 < (int)rowId && g_rules != 0) {
                    GdaStore* gda = g_rules->gdaStore;
                    C2DASource* table = gda->FindTable(0x9b);
                    if (table != 0) {
                        ECBase::ECString s;
                        bool ok = table->GetStringByRowId(rowId, field934, &s);
                        if (ok) {
                            SoundManager::Get()->PlayOneShot(&s, &pos, false, 0);
                        }
                        vel9F0 = pos;
                        int r = rand() % 100;
                        unkA00 = (float)((double)r * 0.004f + 0.8f);
                    }
                }
            }
        }
    }
}

// From src/Game/0x006A5B70_CCCreature_OnAnimEventWeaponBlocked.cpp
// FUNCTION: 0x006A5B70
bool CCCreature::OnAnimEventWeaponBlocked(void* event)
{
    if (Lod::IsModelLevelAtMost2(this) != 0) {
        FxParams buf;
        buf.type = 8;
        buf.objectId = CGameObject_data.Get();
        VfxManager::Get()->Place(reinterpret_cast<VisualEffectParams*>(&buf), -1, 0, 0, 0, 0);
    }
    return true;
}

// From src/Game/0x006A5C10_CCCreature_OnAnimEventDecapitateVFX.cpp
// FUNCTION: 0x006A5C10
bool CCCreature::OnAnimEventDecapitateVFX(void* event)
{
    if (CanBleed()) {
        VfxParams p;
        p.type = 0x402;
        p.objectId = CGameObject_data.Get();
        int r = VfxManager::Get()->Place(reinterpret_cast<VisualEffectParams*>(&p), -1, 0, 0, 0, 0);
        return r != -1;
    }
    return true;
}

// From src/Game/0x006A5DE0_CCCreature_SnapToGround.cpp
// FUNCTION: 0x006A5DE0
void CCCreature::SnapToGround(float* position)
{
    if (GetArea() != 0) {
        RefreshGroundCache();
        float fVar1 = groundHeight;
        volatile float z = this->position.z;
        position[2] = z;
        position[2] = GetArea()->GroundHeight(position, 0, 0);
        float h = GetHeight(0);
        float diff = position[2] - fVar1;
        if (fabs(diff) > h) {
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
            // CCArea.h declares the hit record as HitInfo; the caller's is a CWalkHitInfo
            unsigned char r
                = GetArea()->RaycastAllSegmentWalk(&this->position.v, &start.v, &a80.v, &a0.v, (HitInfo*)&hit);
            if (r == 0) {
                position[2] = fVar1;
            }
        }
    }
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
    else {
        float step = unkB38 * rate * dt < diff ? unkB38 * rate * dt : diff;
        if (bodyTiltA < pitch)
            step = (float)(step * -1.0);
        newPitch = step + pitch;
    }
    float newRoll;
    diff = TiltAbs(bodyTiltB - roll);
    if (diff < 1e-6f || applyAtOnce)
        newRoll = bodyTiltB;
    else {
        float step = unkB3C * rate * dt < diff ? unkB3C * rate * dt : diff;
        if (bodyTiltB < roll)
            step = (float)(step * -1.0);
        newRoll = step + roll;
    }
    if (newPitch == pitch && newRoll == roll)
        return;
    Quaternion o = Quaternion::FromYawPitchRoll(yaw, newPitch, newRoll);
    animBase->SetOrientation(&o);
}

// From src/Game/0x006A8D60_CCCreature_IsStillPerceived.cpp
// FUNCTION: 0x006A8D60
int CCCreature::IsStillPerceived(
    unsigned int id, int flag, int, CCArea* area, CRoom* room, const Math::Vector4f*, unsigned char* stealthed)
{
    *stealthed = 0;
    if (area == 0 || room == 0)
        goto failed;
    CCCreature* other = g_clientExoApp->GetCreatureById(id);
    if (other == 0)
        goto failed;
    if (other->areaId != areaId)
        goto failed;
    CRoom* otherRoom = other->room;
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
    if ((unsigned char)other->IsStealthedHostileTo(CGameObject_data.Get())) {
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

// From src/Game/0x006AA940_CCCreature_PlayMovementSoundInstance.cpp
// FUNCTION: 0x006AA940
bool CCCreature::PlayMovementSoundInstance(SoundEventInstance* inst, void* name, void** out)
{
    if (inst == 0)
        return false;
    inst->occludable = 1;
    if (IsControlled())
        inst->occludable = 0;
    bool stopped = inst->Stop(0);
    EventPath path;
    if (!stopped || !inst->GetEventPath(&path.value()) || (path.value() != (ECBase::ECString*)name))
        stopped = inst->Resolve(name, false, false, 0);
    if (stopped) {
        {
            MovementParameter walk(L"walk/run");
            inst->SetParameter((void*)&walk.value(), unk954, 0);
        }
        if (inst->Start(0, true)) {
            *out = inst->GetEvent();
            return true;
        }
    }
    return false;
}

// From src/Game/0x006BC670_CCCreature_UpdateCorpseDecay.cpp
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

    int count;
    if (DAT_00C35530 == 0)
        count = 0;
    else
        count = (DAT_00C35534 - DAT_00C35530) >> 2;
    unsigned int limit = CClientOptions::GetCorpseLimit();
    if ((unsigned int)count > (unsigned int)limit)
        SetDecayDelay(0);

    int& decayTime = *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0xC88);
    decayTime = decayTime + dtMs;
    int t = decayTime;
    if (t < g_timeBeforeDecay) {
        int delta = g_timeBeforeDecay - t;
        int remain = delta & ((delta < 0) - 1);
        // VC8 uses the incoming argument slot for the x87 integer load and the rounded fade value.
        static_cast<volatile int&>(dtMs) = remain;
        if ((int)remain < s_corpseFadeMs) {
            *(float*)&dtMs = (float)dtMs / (float)s_corpseFadeMs;
            SetFade(*(float*)&dtMs, true);
            if ((int)remain <= s_corpseDecayStepMs && !*reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x794))
                DecayCorpse(false);
            dtMs = CGameObject_data.Get();
            reinterpret_cast<ECBase::ECDynArray<void*>*>(&s_pendingCorpseIds)
                ->RemoveValue(reinterpret_cast<void* const&>(dtMs));
            return;
        }
        dtMs = CGameObject_data.Get();
        s_pendingCorpseIds.FindOrAppend((unsigned int&)dtMs);
        return;
    }
    SetFade(0.0f, false);
    DecayCorpse(true);
    if (*reinterpret_cast<CreaturePool**>(reinterpret_cast<char*>(this) + 0xB60) != 0)
        SetActive(false);
    dtMs = CGameObject_data.Get();
    reinterpret_cast<ECBase::ECDynArray<void*>*>(&s_pendingCorpseIds)
        ->RemoveValue(reinterpret_cast<void* const&>(dtMs));
}

// From src/Game/0x006AA0B0_CCCreature_RegisterHandler_AcquireItemMessage.cpp
namespace Registration
{
class CCCreature : public ::CCCreature
{
public:
    static unsigned int* StaticClassInfo();
    bool HandleMessage_AcquireItemMessage(const AcquireItemMessage& message);
    void RegisterHandler_AcquireItemMessage();
};
}

typedef Messages::Private::MemberFunctionMessageHandler<CCCreature, AcquireItemMessage, &CCCreature::HandleMessage>
    AcquireItemMessageHandler;

template <> inline AcquireItemMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::CCCreature::*Callback)(const AcquireItemMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::CCCreature::HandleMessage_AcquireItemMessage;
}

// FUNCTION: 0x006AA0B0
void Registration::CCCreature::RegisterHandler_AcquireItemMessage()
{
    AcquireItemMessageHandler* h = (AcquireItemMessageHandler*)::operator new(0x10);
    if (h != 0) {
        new (h) AcquireItemMessageHandler();
    } else {
        h = 0;
    }
    if ((AcquireItemMessage::GetType::s_guard & 1) == 0) {
        AcquireItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AcquireItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(StaticClassInfo(), (unsigned int*)&AcquireItemMessage::s_classInfo, (unsigned int)h);
}

// From src/Game/0x0069EB30_CCCreature_MarkEffectsDirty.cpp
// FUNCTION: 0x0069EB30
void CCCreature::MarkEffectsDirty()
{
    effectsDirty = true;
}

// From src/Game/0x006B98E0_CCCreature_DecayCorpse.cpp
// FUNCTION: 0x006B98E0
void CCCreature::DecayCorpse(bool atEnd)
{
    unsigned int id = bodyBagId;
    if (!corpseDecayStarted && (id != 0xffffffff || decayTime >= 15000)) {
        if (CanCorpseDecay() && creaturePoolRef == 0) {
            corpseDecayStarted = true;
            int iVar2 = 0;
            if (!atEnd)
                iVar2 = s_corpseDecayStepMs;
            ForScript_DestroyObject(iVar2);
            CCPlaceable* p = g_clientExoApp->GetPlaceableById(id);
            if (p != 0) {
                MoveLootToBag(p);
                p->InitBodyBagFromCreature(this);
                p->AddInteractiveEffect();
            }
        }
    }
}

// From src/Game/0x006AA4D0_CCCreature_UpdateSoundEmitters.cpp
// FUNCTION: 0x006AA4D0
void CCCreature::UpdateSoundEmitters(float elapsed)
{
    float local_b4;
    __declspec(align(16)) Math::Vector4f local;
    __declspec(align(16)) Math::Vector4f buf;

    CClientExoApp* app = g_clientExoApp;
    local.x = position.x;
    local.y = position.y;
    local.z = position.z;

    GameModeController* gm = app->gameModeController;
    if (gm != 0) {
        int mode = gm->GetGameMode();
        if (mode == 4 || mode == 5) {
            if (static_cast<SEffectsHolder*>(this)->GetAnimation() != 0) {
                *(__m128*)&local = *(__m128*)((AnimBaseWield*)static_cast<SEffectsHolder*>(this)->GetAnimation())
                                        ->GetPosition(&buf.x);
                CCArea* area = GetArea();
                if (area != 0) {
                    UpdateSurfaceRow(g_clientExoApp, area, local, surfaceSoundRow);
                    UpdateVegetationSound(&local.x);
                }
            }
        }
    }

    local_b4 = 0.9f;
    if (appearance != 0) {
        local_b4 = (float)(GetHeight(false) * 0.5);
    }
    local.z = (volatile float&)local.z + local_b4;
    soundEmitter.SetPosition(local);

    __declspec(align(16)) Math::Vector4f local2;
    local2.x = local.x;
    local2.y = local.y;
    local2.z = local.z;
    AnimBaseWield* wield = (AnimBaseWield*)static_cast<SEffectsHolder*>(this)->GetAnimation();
    if (wield != 0 && (wield->flags & 2) != 0) {
        Graphics::IBaseObject* w = wield->GetWeapon(3);
        if (w != 0) {
            // GetPlace (slot 13) returns its result through a hidden pointer; the exe reuses the scratch slot for it
            typedef Math::Vector4f*(__thiscall * GetPlaceFn)(Graphics::IBaseObject*, Math::Vector4f*);
            Math::Vector4f* pw = (*(GetPlaceFn**)w)[13](w, &buf);
            local2.NormalizedW(&pw->x);
        }
    }
    soundEmitter2.SetPosition(local2);

    local_b4 = updateTimer - elapsed;
    updateTimer = local_b4;
    if (local_b4 < 0.0f) {
        int r = rand() % 100;
        updateTimer = (float)r * 0.0020000000949949026 + 0.30000001192092896;
        CCArea* area = GetArea();
        if (area != 0) {
            if (CGameObject_data.Get() != g_clientExoApp->GetControlledCreatureId()) {
                ECBase::ECString name;
                area->GetReverbPresetAtPoint(&local.x, &name);
                soundEmitter.SetReverbPresetName(name);
                soundEmitter2.SetReverbPresetName(name);
            }
        }
    }
}

// From src/Game/0x006A88F0_CCCreature_ForScript_ScaleEquippedItems.cpp
// FUNCTION: 0x006A88F0
void CCCreature::ForScript_ScaleEquippedItems(int param_1)
{
    static unsigned int s_materialColumnHashes[8] = { 1 };
    static int s_equipmentSlots[12] = { 0, 1, 2, 4, 5, 6, 7, 9, 10, 11, 12, 13 };
    if ((equippedItemsScaled == 0 || param_1 != 0) && combatantType == 0) {
        if (!g_clientExoApp->GetParty()->IsInParty(CGameObject_data.Get())) {
            equippedItemsScaled = 1;
            unsigned int row = 0;
            CCArea* p = GetArea();
            if (p) row = (unsigned int)p->areaId;
            if ((p != 0 && row != 0) || param_1 > 0) {
                int tmp = -1;
                if (param_1 <= 0) g_rules->GetInt(0xe1, row, 0x39e0446f, &tmp);
                else tmp = param_1;
                unsigned int idx = (unsigned int)(tmp / 3);
                if (idx <= 7) {
                    Equipment* eq = equipment.Get();
                    for (int i = 0; i < 12; ++i) {
                        int slot = s_equipmentSlots[i];
                        CCItem* item = eq->slots.ItemIn(slot);
                        if (item && item->GetShowMaterial()) {
                            unsigned int mrow = (unsigned int)item->materialProgression.Get();
                            if (mrow) {
                                int out = 0;
                                unsigned int col = s_materialColumnHashes[idx];
                                g_rules->GetInt(0xc7, mrow, col, &out);
                                if (out) item->SetMaterialType(out);
                            }
                        }
                    }
                }
            }
        }
    }
}
