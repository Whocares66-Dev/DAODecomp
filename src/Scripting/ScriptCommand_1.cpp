// The original translation unit of the object 0x0064DC30..0x00653650 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define LOCSTRING_ASSIGN
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset

#include "CScriptLocation.h"
#include "CResGFF.h"
#include "GUI/GUITournamentScoreboard.h"
#include "GUI/TournamentScoreboardEntry.h"
#include "ScriptCommand.h"
#include "EngineServices.h"
#include <string>
#include "CVirtualMachine.h"
#include <windows.h>

extern "C" unsigned long __stdcall GetTickCount();

#include "ECBase/ECString.h"
#pragma intrinsic(_ReadWriteBarrier)
#include "RandomGenerator.h"
#include <stdlib.h>
#include <math.h>
#include <xmmintrin.h>
#include "Math/Vector3.h"
#include <dao_x87.h>
#pragma inline_depth(1)
#include <LocString.h>
#include "CDataArrays.h"
#undef GetObject
#include "CAmbientDialogManager.h"
#include "SoundManager.h"
#include "PartyTactics.h"
#include "Renderer/FBFloat32Resource.h"
#undef FindResource
#define Refresh()                                                                                                      \
    Refresh();                                                                                                         \
    void *FindResource(void *name)
#include "Renderer/FrameBufferEffects.h"
#undef Refresh
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "CClientExoApp.h"
#include "EC/WorldTimer.h"
#include "C2DASource.h"
#include "CRules.h"
#define LoadEnvironmentTables()                                                                                        \
    LoadEnvironmentTables();                                                                                           \
    void *FindTableByName(void *name)
#undef LoadEnvironmentTables
#include "CTlkTable.h"
#include "SmartData/Attribute.h"
#include "CCModule.h"
#include "CCItem.h"
#pragma inline_depth(8)
#include "AttachRuneToItemMessage.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CCCombatData.h"
#include "CGameObject.h"
#include "CCArea.h"
#include "EffectsHolder.h"
#include "RootMotion.h"
#include "AnimBase.h"
#include "ScriptVariableTable.h"
#include "ScriptVariableKey.h"
#include "AIMaster.h"
#include "CClientOptions.h"
#include "Game/ScriptConstants.h"
#include "Scripting/VMOpcodes.h"

namespace ScriptType = Scripting::ScriptType;

namespace VMError = Scripting::VMError;

template <class T> static __forceinline ScriptVariableTable *GetVariables(T *object, ScriptVariableTable T::*member)
{
    return &(object->*member);
}

namespace
{
// Handler IDs from the CVirtualMachineCommands dispatch table.
enum ServerCommandId
{
    kGetArea = 0xdf,
    kGetAttackTarget = 0x20a,
    kUnlockAchievementById = 0x268,
    kUnlockAchievement = 0x27e,
    kSetEffectInteger = 0x2ac,
    kSetEffectFloat = 0x2ae,
    kSetEffectObject = 0x2b0,
    kSetEffectString = 0x2b2,
};

} // namespace

extern "C" void _ReadWriteBarrier(void);

struct __declspec(align(16)) VecAligned
{
    float x;
    float y;
    float z;
    float w;
};

struct PowArgs
{
    float first;
    float second;
};

__declspec(align(16)) struct Vec3f
{
    float x;
    float y;
    float z;
};

int _ftol2_sse();

struct ECObject
{
    char pad0[0x20];
    int areaId;
};

void ForScript_PreloadCharGen();

Renderer::FrameBufferEffects *g_currentFrameBufferEffects;

extern CClientExoApp *g_clientExoApp;

extern CRules *g_rules;

extern CTlkTable *g_tlkTable;

extern const bool DAT_00AF1110;

extern const bool DAT_00AF1111;

static __forceinline void SetTlkFlagAndGet(CTlkTable *t, unsigned char flag, int id, ECBase::ECString *out)
{
    t->tlkFlag = flag;
    t->GetString(id, out, 0);
}

extern CClientOptions *g_ClientOptions;

class CCObject;

void __cdecl SetFacing(CCObject *param_1, Vector3 *param_2);

struct __declspec(align(16)) Vec3
{
    float x;
    float y;
    float z;
};

extern const float g_lineOfSightEyeHeight;

#include "Command.h"
#include "CommandPool.h"
#include "CSCommandHandler.h"
#include "DetachRuneFromItemMessage.h"
#include <new>
#include "ItemMove.h"
#include "GameModeDialogData.h"
#include "CCParty.h"
#include "ResRef.h"
#include "Math/Vector4f.h"
#include "Console/Console.h"
#include "CScriptEvent.h"
#include "CResRef.h"
#include "GameModeController.h"
#include "PlotManager.h"
#include "PartyTacticEntry.h"
#include "FloatyLayer.h"
#include "Journal.h"
#include "MapLocation.h"
#include "SaveGame.h"
#include "CGameEffect.h"
#include "ThreatTable.h"
#include "Store.h"
#include "CAppearance.h"
#include "Pathfinding/World.h"
#include "MovementParameters.h"
#include "MovementPath.h"
#include <intrin.h>
#include "ECMemory/ECMemory.h"
#include "CCSoundObject.h"
#include "EffectList.h"
#include "CCWayPoint.h"
#include "CCPlaceable.h"
#include "SaveGameMessage.h"
#include "MessageRegistry.h"
#include "GUI/GUIInventory.h"
#include "GUI/GUIPaperdoll.h"
#include "IGUISystem.h"
#include "SetFullScreenGUIMessage.h"
#include "PopupData.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUICharacterRecord.h"
#include "CCPlayer.h"
#include "EC/ChunkManager.h"
#include "MapObject.h"
#include "Equipment.h"
#include "ItemPossessor.h"
#include "ECLog.h"
#include "ScriptStackValue.h"
#include "MusicController.h"
#include "Inventory.h"
#include "Money.h"
#include "Backpack.h"
#include "MeleeRings.h"
#include "ThreatEntry.h"
#include "Geometry.h"
#include "EffectMatcherVector.h"
#include "ItemIteratorHandle.h"
#include "ItemIteratorImpl.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "ScriptArray.h"
#include "CCAreaOfEffectObject.h"
#include "IniFile.h"
#include "ListItemLocation.h"
#include "BuyDownloadMessage.h"
#include "AddInsManager.h"
#include "ContentManager.h"
#include "GUI/GUIGeneralScoreboard.h"
#include "Notifications.h"
#include "WorldMap.h"
#include "CCCreatureStats.h"
#include "CGameObjectArray.h"
#include "GroupHostility.h"
#include "GUI/GUISystem.h"
#include "GUI/GUIDeath.h"
#include "GdaStore.h"
#include "GUI/GUILoading.h"
#include "CProjectileManager.h"
#include "CProjectile.h"
#include "GUI/InvokeCallbackMessage.h"
#include "DisplayFloatyMessage.h"
#include "ShowPartyPickerMessage.h"
#include "ShowCraftingGUIMessage.h"
#include "GUI/GoToJournalPRCTabMessage.h"
#include "CameraControllerExplore.h"
#include "ModuleResourceManager.h"
#include "ECBase/ECDynArray.h"
#include "General/Token.h"
#include "SmartData/TokenManager.h"
#include "AutoLevelUpMessage.h"
#include "GameModeCharGen.h"
#include "GUI/GUICharGen.h"
#include "GUI/GUILevelUp.h"
#include "CreatureProperties.h"
#include "ExploredAreaMap.h"
#include "ArmyControl.h"
#include "TutorialControl.h"
#include "CreatureProperty.h"
#include "GUI/ShowContainerGUIMessage.h"
#include "SEffectsHolder.h"
#include "GdaTables.h"
#include "OpenStoreMessage.h"
#include "GameModeMovie.h"
#include "ArrivalPoint.h"
#include "GUI/GUIChampionshipScoreboard.h"
#include "IRoomLayout.h"
#include "ClusterEntry.h"
#include "FixedArray.h"
#include "Math/Sphere.h"
#include "ECBase/ECDynArrayOps.h"
#undef LOCSTRING_ASSIGN

template __declspec(noinline) void std::vector<int>::push_back(const int &value);

template __declspec(noinline) std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

extern const int DAT_00B5940C;

extern const unsigned char DAT_00B593FC;

extern const unsigned char DAT_00B59400;

extern const unsigned char DAT_00B59403;

extern const int g_invalidTeamId;

__forceinline ScriptVariableTable *TableAt(int base, int offset)
{
    return (ScriptVariableTable *)(base + offset);
}

static __forceinline ResRef CopyResRef(const void *p)
{
    return *static_cast<const ResRef *>(p);
}

void __cdecl SetFacing(CCObject *object, Vector3 *facing);

// These address getters are out of line in the three inventory commands.
template <>
inline __declspec(noinline) Inventory **SmartData::Attribute<Inventory *,
                                                             SmartData::IndexedPointerMemberLookup>::GetValueAddress()
{
    return &value;
}

template <>
inline __declspec(noinline) Backpack **SmartData::Attribute<Backpack *,
                                                            SmartData::IndexedPointerMemberLookup>::GetValueAddress()
{
    return &value;
}

template <>
inline __declspec(noinline) Money **SmartData::Attribute<Money *, SmartData::PointerMemberLookup>::GetValueAddress()
{
    return &value;
}

extern const bool DAT_00B59409;

extern int g_timeBeforeDecay;

extern unsigned int g_inventoryFlags;

#pragma intrinsic(_WriteBarrier)

bool __cdecl IsObjectNearCameraFocus(CCObject *obj);

unsigned char __cdecl IsObjectOnScreen(CCObject *object, const Math::Vector4f *offset, int marginX, int marginY);

int __stdcall GetCreatureProperty(float *value);

class InventoryFlagsGuard
{
  public:
    __forceinline InventoryFlagsGuard(unsigned int bits) : saved(g_inventoryFlags)
    {
        g_inventoryFlags |= bits;
    }
    __forceinline ~InventoryFlagsGuard()
    {
        g_inventoryFlags = saved;
    }

  private:
    unsigned int saved;
};

// The inline message lifetime in this command tears down the Message base
// directly.
class CraftingMessageScope;

inline void *operator new(size_t, CraftingMessageScope *storage) throw()
{
    return storage;
}

class CraftingMessageScope
{
  public:
    __forceinline CraftingMessageScope(const int &value)
    {
        int requestedMode = value;
        ShowCraftingGUIMessage *message = new (this) ShowCraftingGUIMessage;
        message->craftingSkillId = requestedMode;
    }

    ~CraftingMessageScope()
    {
        static_cast<Messages::Message *>(get())->Message::~Message();
    }

    __forceinline ShowCraftingGUIMessage *get()
    {
        return reinterpret_cast<ShowCraftingGUIMessage *>(storage);
    }

  private:
    unsigned int storage[sizeof(ShowCraftingGUIMessage) / sizeof(unsigned int)];
};

static __forceinline unsigned int ReadObjectId(const volatile int &id)
{
    return id;
}

static __forceinline bool TryGetObjectProperty(CCObject *obj, int propertyId, int &result)
{
    switch (propertyId)
    {
    case 0x8d:
        result = (unsigned char)static_cast<SEffectsHolder *>(obj)->IsActive() != 0;
        return true;
    case 0xc0:
        result = obj->GetEffectsFlags();
        return true;
    case 0x2a5:
        result = obj->interactive != 0;
        return true;
    }
    return false;
}

static __forceinline bool TryGetCreatureProperty(CCCreature *creature, int propertyId, const int &first,
                                                 const int &second, int &result)
{
    if (creature == 0)
        return false;
    switch (propertyId)
    {
    case 0xa0:
        if (creature->combatData)
            result = creature->combatData->WeaponsDrawn();
        return true;
    case 0xa4:
        result = creature->IsPerceivingHostiles();
        return true;
    case 0xa5: {
        CCParty *party = creature->GetParty();
        if (party)
            result = party->IsPerceivingHostiles();
        return true;
    }
    case 0x146:
        result = creature->HasTopDeathEffect(first > 0);
        return true;
    case 0x162:
        result = creature->GetWeaponStyle();
        return true;
    case 0x267: {
        CCCreatureStats *stats = (CCCreatureStats *)creature->stats.Get();
        result = stats->CountAbilities(first, second);
        return true;
    }
    case 0x2f7:
        result = creature->stealthMode;
        return true;
    case 0x2fd:
        result = creature->trackable;
        return true;
    }

    return false;
}

extern ECBase::ECString g_partyPickerName;

static __forceinline void ReplaceEffectResourceSuffix(ECBase::ECString &resource, const ECBase::ECString &suffix,
                                                      const ECBase::ECString &replacement)
{
    resource.ReplaceFirst(const_cast<ECBase::ECString *>(&suffix), const_cast<ECBase::ECString *>(&replacement), 0);
}

static __forceinline const ECBase::ECString &NamedCreatureTag(const ECBase::ECString &tag)
{
    return tag;
}

static __forceinline float ReadManaOrStaminaCurrent(CreatureProperties &properties)
{
    if (properties.InlineSize() > 8 && *properties.GetOrDefault(8) != 0)
        return (*properties.GetProperty(8))->GetCurrent();
    return 0.0f;
}

static __forceinline float ReadManaOrStaminaTotal(CreatureProperties &properties)
{
    if (properties.InlineSize() > 8 && *properties.GetOrDefault(8) != 0)
        return (*properties.GetProperty(8))->GetTotal();
    return 0.0f;
}

static __forceinline unsigned int FirstObjectId(ECBase::ECDynArray<unsigned int> &objects) throw()
{
    return *static_cast<unsigned int *>(objects.At(0));
}

extern ECBase::ECString g_emptyString;

namespace ECResMan
{
bool IsValidResourceName(const ECBase::ECString &name, bool strictSingleDot);

}

namespace Items
{
unsigned int MaskToSlot(unsigned int mask);

}

static __forceinline Messages::MessageReceiver *GuiSystemOf(CClientExoApp *app)
{
    return app->guiSystem;
}

#include "Gff4/BlockRef.h"
#include "Gff4/Field.h"
// Save schema templates destroy the field array inline and call the vector
// cleanup out of line.

#include "CreaturePropertyDepletable.h"
#include "Gff4/RootedFile.h"
#include "Gff4/FieldIds.h"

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

static __forceinline int StackPushString(const ECBase::ECString &s)
{
    return g_pVirtualMachine->StackPushString(const_cast<ECBase::ECString *>(&s));
}

static __forceinline Vector3 *AsVector3(Math::Vector4f *v)
{
    return reinterpret_cast<Vector3 *>(v);
}

static __forceinline const Vector3 *AsConstVector3(const Math::Vector4f *v)
{
    return reinterpret_cast<const Vector3 *>(v);
}

struct RawScriptVariableKey
{
    unsigned storage[sizeof(ScriptVariableKey) / sizeof(unsigned)];
    __forceinline ScriptVariableKey &ref()
    {
        return *reinterpret_cast<ScriptVariableKey *>(storage);
    }
};

// From src/Scripting/0x0064DD90_CScriptLocation_CScriptLocation_copy.cpp
// FUNCTION: 0x0064DD90
CScriptLocation &CScriptLocation::operator=(const CScriptLocation &src)
{
    position.x = src.position.x;
    position.y = src.position.y;
    position.z = src.position.z;
    orientation.x = src.orientation.x;
    orientation.y = src.orientation.y;
    orientation.z = src.orientation.z;
    area = src.area;
    return *this;
}

// From src/Scripting/0x0064DF50_ScriptCommand_PRINTINTEGER.cpp
// FUNCTION: 0x0064DF50
int ScriptCommand::PRINTINTEGER(int, int)
{
    int a;
    int b;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) != 0)
        return 0;
    return VMError::StackUnderflow;
}

// From src/Scripting/0x0064DFA0_ScriptCommand_PRINTFLOAT.cpp
// FUNCTION: 0x0064DFA0
int ScriptCommand::PRINTFLOAT(int, int)
{
    float f;
    int args[3];
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&args[1]) == 0)
        return VMError::StackUnderflow;
    if (args[1] < 0x12)
    {
        if (args[1] < 0)
            args[1] = 0;
    }
    else
    {
        args[1] = 0x12;
    }
    if (g_pVirtualMachine->StackPopInteger(&args[0]) == 0)
        return VMError::StackUnderflow;
    if (args[0] < 9)
    {
        if (args[0] < 0)
            args[0] = 0;
    }
    else
    {
        args[0] = 9;
    }
    if (g_pVirtualMachine->StackPopInteger(&args[2]) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString s;
    if (args[2] == 0)
    {
        if (args[1] >= 10)
            ECBase::ECString::Format(&s, L"<PL> %%%2d.%02df\n", args[1], args[0]);
        else
            ECBase::ECString::Format(&s, L"<PL> %%%1d.%02df\n", args[1], args[0]);
    }
    else
    {
        if (args[1] >= 10)
            ECBase::ECString::Format(&s, L"<PL> PRINTFLOAT: %%%2d.%02df\n", args[1], args[0]);
        else
            ECBase::ECString::Format(&s, L"<PL> PRINTFLOAT: %%%1d.%02df\n", args[1], args[0]);
    }
    return 0;
}

// From src/Scripting/0x0064E0F0_ScriptCommand_PRINTSTRING.cpp
// FUNCTION: 0x0064E0F0
int ScriptCommand::PRINTSTRING(int, int)
{
    ECBase::ECString s;
    int v;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// From src/Scripting/0x0064E1A0_ScriptCommand_PRINTOBJECT.cpp
// FUNCTION: 0x0064E1A0
int ScriptCommand::PRINTOBJECT(int, int)
{
    void *obj;
    int value;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    int m = g_pVirtualMachine->StackPopInteger(&value) != 0 ? -1 : 0;
    int t = m & -VMError::StackUnderflow;
    _ReadWriteBarrier();
    return t + VMError::StackUnderflow;
}

// From src/Scripting/0x0064E1F0_ScriptCommand_PRINTVECTOR.cpp
// FUNCTION: 0x0064E1F0
int ScriptCommand::PRINTVECTOR(int, int)
{
    VecAligned v;
    int flag;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector((float *)&v) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) != 0)
        return 0;
    return VMError::StackUnderflow;
}

// From src/Scripting/0x0064E250_ScriptCommand_PRINTTOLOGANDFLUSH.cpp
// FUNCTION: 0x0064E250
int ScriptCommand::PRINTTOLOGANDFLUSH(int, int)
{
    void *s;
    if (g_pVirtualMachine->StackPeekString(&s, 0) == 0)
        return VMError::StackUnderflow;
    g_pVirtualMachine->StackPopCells(1);
    return 0;
}

// From src/Scripting/0x0064E290_ScriptCommand_PRINTTOSCREEN.cpp
// FUNCTION: 0x0064E290
int ScriptCommand::PRINTTOSCREEN(int, int)
{
    ECBase::ECString s;
    float f = 15.0f;
    int n = 12;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// From src/Scripting/0x0064E370_ScriptCommand_PRINTTOLOGWINDOW.cpp
// FUNCTION: 0x0064E370
int ScriptCommand::PRINTTOLOGWINDOW(int, int argc)
{
    ECBase::ECString msg;
    if (g_pVirtualMachine->StackPopString(&msg) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString second;
    bool flag = true;
    if (argc >= 2)
    {
        if (g_pVirtualMachine->StackPopString(&second) == 0)
            return VMError::StackUnderflow;
    }
    return 0;
}

// From src/Scripting/0x0064E450_ScriptCommand_IgnoreString.cpp
// FUNCTION: 0x0064E450
int ScriptCommand::IgnoreString(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// From src/Scripting/0x0064E4E0_ScriptCommand_SENDGAMEEVENTTORUNDB.cpp
// FUNCTION: 0x0064E4E0
int ScriptCommand::SENDGAMEEVENTTORUNDB(int, int argc)
{
    ECBase::ECString w0;
    int v0, v1, v2, v3, v4;
    v3 = -1;
    v0 = -1;
    ECBase::ECString wA;
    ECBase::ECString wB;
    ECBase::ECString wC;
    ECBase::ECString wD;
    ECBase::ECString wE;
    ECBase::ECString wF;
    v1 = 0;
    v2 = 0;
    v4 = 0;
    if (!g_pVirtualMachine->StackPopInteger(&v1))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopObject(&v3))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopObject(&v0))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&v2))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&v4))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopString(&wD))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopString(&wE))
        return VMError::StackUnderflow;
    if (argc >= 8)
    {
        if (!g_pVirtualMachine->StackPopString(&wA))
            return VMError::StackUnderflow;
    }
    else
    {
        ECBase::ECString::Format(&wA, L"xE");
    }
    return 0;
}

// From src/Scripting/0x0064E7B0_ScriptCommand_SCREENSHOT.cpp
// FUNCTION: 0x0064E7B0
int ScriptCommand::SCREENSHOT(int, int argc)
{
    ECBase::ECString a;
    ECBase::ECString b;
    int v = 0;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&b) == 0)
        return VMError::StackUnderflow;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// From src/Scripting/0x0064E8B0_ScriptCommand_PROBE.cpp
// FUNCTION: 0x0064E8B0
int ScriptCommand::PROBE(int, int)
{
    ECBase::ECString s;
    float f;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// From src/Scripting/0x0064E960_ScriptCommand_GETLOWRESTIMER.cpp
// FUNCTION: 0x0064E960
int ScriptCommand::GETLOWRESTIMER(int, int)
{
    DWORD t = GetTickCount();
    int r = g_pVirtualMachine->StackPushInteger((int)t);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064E990_ScriptCommand_CONSOLECOMMAND.cpp
// FUNCTION: 0x0064E990
int ScriptCommand::CONSOLECOMMAND(int, int)
{
    ECBase::ECString a;
    ECBase::ECString b;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    Console::Console *c = (Console::Console *)Console::Console::Get();
    b = c->ExecuteCommand(a, false);
    if (g_pVirtualMachine->StackPushString(&b) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064EAB0_ScriptCommand_RANDOM.cpp
// FUNCTION: 0x0064EAB0
int ScriptCommand::RANDOM(int, int)
{
    int range;
    unsigned int result = 0;
    if (g_pVirtualMachine->StackPopInteger(&range) == 0)
        return VMError::StackUnderflow;
    if (range != 0)
    {
        RandomGenerator *gen = (RandomGenerator *)EngineServices::GetRandomGenerator();
        result = gen->Next();
        result = result % range;
        if (range < 0)
            result = -result;
    }
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EB20_ScriptCommand_RANDOMFLOAT.cpp
// FUNCTION: 0x0064EB20
int ScriptCommand::RANDOMFLOAT(int, int)
{
    static unsigned s_seed;
    s_seed = s_seed * 0x343fd + 0x269ec3;
    unsigned v = (s_seed >> 0x10) & 0x7fff;
    float f = (float)((double)(int)v * 3.0518509447574615e-05);
    int r = g_pVirtualMachine->StackPushFloat(f);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EB80_ScriptCommand_ABS.cpp
// FUNCTION: 0x0064EB80
int ScriptCommand::ABS(int, int)
{
    int v;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    int r = g_pVirtualMachine->StackPushInteger(abs(v));
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EBD0_ScriptCommand_FABS.cpp
// FUNCTION: 0x0064EBD0
int ScriptCommand::FABS(int, int)
{
    float v;
    if (g_pVirtualMachine->StackPopFloat(&v) == 0)
        return VMError::StackUnderflow;
    float r = fabs(v);
    return g_pVirtualMachine->StackPushFloat(r) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EC30_ScriptCommand_COS.cpp
// FUNCTION: 0x0064EC30
int ScriptCommand::COS(int, int)
{
    float v;
    int r = g_pVirtualMachine->StackPopFloat(&v);
    if (r == 0)
        return VMError::StackUnderflow;
    float c = (float)cos((double)v);
    r = g_pVirtualMachine->StackPushFloat(c);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EC90_ScriptCommand_SIN.cpp
// FUNCTION: 0x0064EC90
int ScriptCommand::SIN(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float result = (float)sin((double)value);
    if (g_pVirtualMachine->StackPushFloat(result) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064ECF0_ScriptCommand_TAN.cpp
// FUNCTION: 0x0064ECF0
int ScriptCommand::TAN(int, int)
{
    float a;
    float b;
    if (g_pVirtualMachine->StackPopFloat(&a) == 0)
        return VMError::StackUnderflow;
    b = tanf(a);
    if (g_pVirtualMachine->StackPushFloat(b) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064ED50_ScriptCommand_ACOS.cpp
// FUNCTION: 0x0064ED50
int ScriptCommand::ACOS(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float result = (float)acos(value);
    return g_pVirtualMachine->StackPushFloat(result) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EDB0_ScriptCommand_ASIN.cpp
// FUNCTION: 0x0064EDB0
int ScriptCommand::ASIN(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float result = (float)asin((float)(value * 0.017453279346227646));
    return g_pVirtualMachine->StackPushFloat(result) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EE20_ScriptCommand_ATAN.cpp
// FUNCTION: 0x0064EE20
int ScriptCommand::ATAN(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float radians = (float)((double)value * 0.017453279346227646);
    float result = (float)atan((double)radians);
    if (g_pVirtualMachine->StackPushFloat(result) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064EE90_ScriptCommand_LOG.cpp
// FUNCTION: 0x0064EE90
int ScriptCommand::LOG(int, int)
{
    float r;
    float x;
    if (g_pVirtualMachine->StackPopFloat(&x) == 0)
        return VMError::StackUnderflow;
    r = 0.0f;
    if (x > 0.0f)
    {
        r = (float)log(x);
    }
    return g_pVirtualMachine->StackPushFloat(r) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EF00_ScriptCommand_POW.cpp
// FUNCTION: 0x0064EF00
int ScriptCommand::POW(int, int)
{
    PowArgs a;
    if (g_pVirtualMachine->StackPopFloat(&a.first) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&a.second) == 0)
        return VMError::StackUnderflow;
    float value;
    if (a.first != 0.0 || a.second >= 0.0)
        value = (float)pow(a.first, a.second);
    else
        value = 0.0;
    if (g_pVirtualMachine->StackPushFloat(value) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064EFA0_ScriptCommand_SQRT.cpp
// FUNCTION: 0x0064EFA0
int ScriptCommand::SQRT(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float result;
    if (value > 0.0f)
    {
        result = (float)sqrt(value);
    }
    else
        result = 0.0f;
    if (g_pVirtualMachine->StackPushFloat(result) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064F010_ScriptCommand_ISVECTOREMPTY.cpp
// FUNCTION: 0x0064F010
int ScriptCommand::ISVECTOREMPTY(int, int)
{
    Vec3f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector((float *)&v) == 0)
        return VMError::StackUnderflow;
    int empty = 0;
    if (v.x == 0.0f && v.y == 0.0f && v.z == 0.0f)
        empty = 1;
    if (g_pVirtualMachine->StackPushInteger(empty) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064F0A0_ScriptCommand_VECTOR.cpp
// FUNCTION: 0x0064F0A0
int ScriptCommand::VECTOR(int, int)
{
    VecAligned v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&v.x) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&v.y) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&v.z) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPushVector((float *)&v) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064F120_ScriptCommand_GETVECTORMAGNITUDE.cpp
// FUNCTION: 0x0064F120
int ScriptCommand::GETVECTORMAGNITUDE(int, int)
{
    VecAligned v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector((float *)&v) == 0)
        return VMError::StackUnderflow;
    float z = v.z;
    float y = v.y;
    float x = v.x;
    float d = sqrtf(x * x + y * y + z * z);
    return g_pVirtualMachine->StackPushFloat(d) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064F1B0_ScriptCommand_GETVECTORNORMALIZE.cpp
// FUNCTION: 0x0064F1B0
int ScriptCommand::GETVECTORNORMALIZE(int, int)
{
    VecAligned in;
    VecAligned out;
    VecAligned tmp;
    in.x = 0.0f;
    in.y = 0.0f;
    in.z = 0.0f;
    out.x = 0.0f;
    out.y = 0.0f;
    out.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector((float *)&in) == 0)
        return VMError::StackUnderflow;
    if (in.x != 0.0f && in.y != 0.0f && in.z != 0.0f)
    {
        Vector3 *r = Vector3::Normalized((Vector3 *)&tmp, (const Vector3 *)&in);
        *(__m128 *)&out = *(__m128 *)r;
    }
    return g_pVirtualMachine->StackPushVector((float *)&out) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064F260_ScriptCommand_ANGLETOVECTOR.cpp
// FUNCTION: 0x0064F260
int ScriptCommand::ANGLETOVECTOR(int, int)
{
    float angle;
    float s;
    float c;
    float rad;
    VecAligned v;
    VecAligned t;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&angle) == 0)
        return VMError::StackUnderflow;
    rad = (float)((double)(-angle) * 0.017453279346227646);
    DAO_SinCos(rad, &s, &c);
    t.x = s;
    t.y = c;
    t.z = 0.0f;
    *(__m128 *)&v = *(__m128 *)&t;
    if (g_pVirtualMachine->StackPushVector((float *)&v) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064F310_ScriptCommand_VECTORTOANGLE.cpp
// FUNCTION: 0x0064F310
int ScriptCommand::VECTORTOANGLE(int, int)
{
    Math::Vector4f v;
    Math::Vector4f n;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector(&v.x) == 0)
        return Scripting::VMError::StackUnderflow;
    Vector3 *p = Vector3::Normalized(AsVector3(&n), AsConstVector3(&v));
    v.v = _mm_load_ps(&p->x);
    float angle = Vector3::ToAngle(*AsConstVector3(&v));
    if (g_pVirtualMachine->StackPushFloat(angle) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0064F3A0_ScriptCommand_INTTOFLOAT.cpp
// FUNCTION: 0x0064F3A0
int ScriptCommand::INTTOFLOAT(int, int)
{
    int v;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    float f = (float)v;
    int r = g_pVirtualMachine->StackPushFloat(f);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064F3F0_ScriptCommand_FLOATTOINT.cpp
// FUNCTION: 0x0064F3F0
int ScriptCommand::FLOATTOINT(int, int)
{
    float f;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return VMError::StackUnderflow;
    int v = (int)f;
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064F440_ScriptCommand_INTTOSTRING.cpp
// FUNCTION: 0x0064F440
int ScriptCommand::INTTOSTRING(int, int)
{
    int v;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    ((ECBase::ECString *)&s)->IntToWide(v);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064F510_ScriptCommand_StringToInt.cpp
// FUNCTION: 0x0064F510
int ScriptCommand::StringToInt(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    int v = ((ECBase::ECString *)&s)->WideToLongSigned();
    if (g_pVirtualMachine->StackPushInteger(v) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064F7C0_ScriptCommand_STRINGTOFLOAT.cpp
// FUNCTION: 0x0064F7C0
int ScriptCommand::STRINGTOFLOAT(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    float f = ((ECBase::ECString *)&s)->WideToFloat();
    if (g_pVirtualMachine->StackPushFloat(f) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064F890_ScriptCommand_OBJECTTOSTRING.cpp
// FUNCTION: 0x0064F890
int ScriptCommand::OBJECTTOSTRING(int, int)
{
    ECBase::ECString s;
    int v;
    if (g_pVirtualMachine->StackPopObject(&v) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString::Format(&s, L"%d", v);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064F9D0_ScriptCommand_VECTORTOSTRING.cpp
// FUNCTION: 0x0064F9D0
int ScriptCommand::VECTORTOSTRING(int, int)
{
    Math::Vector4f vec;
    vec.x = 0.0;
    vec.y = 0.0;
    vec.z = 0.0;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopVector(&vec.x) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString::Format(&s, L"%f %f %f", vec.x, vec.y, vec.z);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064FAD0_ScriptCommand_STRINGTOVECTOR.cpp
// FUNCTION: 0x0064FAD0
int ScriptCommand::STRINGTOVECTOR(int, int)
{
    __declspec(align(16)) float v[4];
    ECBase::ECString s;
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString::Format(&s, L"%f %f %f", &v[0], &v[1], &v[2]);
    if (g_pVirtualMachine->StackPushVector(v) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064FBC0_ScriptCommand_INTTOHEXSTRING.cpp
// FUNCTION: 0x0064FBC0
int ScriptCommand::INTTOHEXSTRING(int, int)
{
    ECBase::ECString s;
    int v;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString::Format(&s, L"0x%08x", v);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064FCA0_ScriptCommand_INTTOCHAR.cpp
// FUNCTION: 0x0064FCA0
int ScriptCommand::INTTOCHAR(int, int)
{
    char v[4];
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopInteger((int *)v) == 0)
        return VMError::StackUnderflow;
    ((ECBase::ECString *)&s)->IntToWide(v[0]);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064FD70_ScriptCommand_FEETTOMETERS.cpp
// FUNCTION: 0x0064FD70
int ScriptCommand::FEETTOMETERS(int, int)
{
    float feet;
    if (g_pVirtualMachine->StackPopFloat(&feet) == 0)
        return VMError::StackUnderflow;
    float meters = feet * 0.30480000376701355;
    return g_pVirtualMachine->StackPushFloat(meters) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064FDD0_ScriptCommand_YARDSTOMETERS.cpp
// FUNCTION: 0x0064FDD0
int ScriptCommand::YARDSTOMETERS(int, int)
{
    float v;
    if (g_pVirtualMachine->StackPopFloat(&v) == 0)
        return VMError::StackUnderflow;
    float r = (float)((double)v * 0.9114000201225281);
    if (g_pVirtualMachine->StackPushFloat(r) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064FE30_ScriptCommand_STRINGUPPERCASE.cpp
// FUNCTION: 0x0064FE30
int ScriptCommand::STRINGUPPERCASE(int, int)
{
    ECBase::ECString src;
    ECBase::ECString dst;
    if (g_pVirtualMachine->StackPopString(&src) == 0)
        return VMError::StackUnderflow;
    ((ECBase::ECString *)&src)->ToUpperAscii(dst);
    if (g_pVirtualMachine->StackPushString(&dst) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064FF30_ScriptCommand_STRINGLOWERCASE.cpp
// FUNCTION: 0x0064FF30
int ScriptCommand::STRINGLOWERCASE(int, int)
{
    ECBase::ECString a;
    ECBase::ECString b;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return VMError::StackUnderflow;
    ((ECBase::ECString *)&a)->ToLowerAscii(b);
    if (g_pVirtualMachine->StackPushString(&b) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00650030_ScriptCommand_STRINGRIGHT.cpp
// FUNCTION: 0x00650030
int ScriptCommand::STRINGRIGHT(int, int)
{
    ECBase::ECString a;
    ECBase::ECString b;
    int n;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return VMError::StackUnderflow;
    b = ((ECBase::ECString *)&a)->Right(n);
    if (g_pVirtualMachine->StackPushString(&b) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00650170_ScriptCommand_STRINGLEFT.cpp
// FUNCTION: 0x00650170
int ScriptCommand::STRINGLEFT(int, int)
{
    ECBase::ECString s;
    ECBase::ECString r;
    int n;
    if (!g_pVirtualMachine->StackPopString(&s))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&n))
        return VMError::StackUnderflow;
    r = ((ECBase::ECString *)&s)->Left(n);
    if (!g_pVirtualMachine->StackPushString(&r))
        return VMError::StackOverflow;
    return 0;
}

// The script command calls this pool-string overload out of line.
// FUNCTION: 0x004C25D0
__declspec(noinline) void ECBase::ECString::Insert(const ECString &value, unsigned position)
{
    if (position <= size())
        insert(position, value, 0, npos);
}

// FUNCTION: 0x006502B0
int ScriptCommand::INSERTSTRING(int, int)
{
    ECBase::ECString insertion;
    ECBase::ECString text;
    int position;
    if (g_pVirtualMachine->StackPopString(&text) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&insertion) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&position) == 0)
        return Scripting::VMError::StackUnderflow;
    text.Insert(insertion, position);
    if (g_pVirtualMachine->StackPushString(&text) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006503F0
int ScriptCommand::SUBSTRING(int, int)
{
    ECBase::ECString src;
    ECBase::ECString dst;
    int pos;
    int count;
    if (g_pVirtualMachine->StackPopString(&src) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&pos) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&count) == 0)
        return Scripting::VMError::StackUnderflow;
    dst = src.CheckedSubstring(pos, count);
    if (g_pVirtualMachine->StackPushString(&dst) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00650550_ScriptCommand_FINDSUBSTRING.cpp
// FUNCTION: 0x00650550
int ScriptCommand::FINDSUBSTRING(int, int)
{
    ECBase::ECString haystack;
    ECBase::ECString needle;
    int pos;
    if (g_pVirtualMachine->StackPopString(&haystack) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&needle) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&pos) == 0)
        return VMError::StackUnderflow;
    int r = haystack.find(needle, pos);
    if (g_pVirtualMachine->StackPushInteger(r) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00650680_ScriptCommand_GETSTRINGBYSTRID.cpp
// FUNCTION: 0x00650680
int ScriptCommand::GETSTRINGBYSTRID(int, int)
{
    int id = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    LocString s(id);
    void *text = s.GetText();
    if (g_pVirtualMachine->StackPushString((ECBase::ECString *)text) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00650740_ScriptCommand_GETEVENTINTEGER.cpp
// FUNCTION: 0x00650740
int ScriptCommand::GETEVENTINTEGER(int, int)
{
    CDataArrays *pCStack;
    int uStack;
    int iStack;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure,
                                                   (void **)&pCStack) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&uStack) == 0)
        return VMError::StackUnderflow;
    iStack = -1;
    if (pCStack != 0)
        iStack = pCStack->GetInteger(uStack);
    if (g_pVirtualMachine->StackPushInteger(iStack) == 0)
        return VMError::StackOverflow;
    if (pCStack != 0)
        delete pCStack;
    return 0;
}

// From src/Scripting/0x006507C0_ScriptCommand_SETEVENTINTEGER.cpp
// FUNCTION: 0x006507C0
int ScriptCommand::SETEVENTINTEGER(int, int)
{
    CDataArrays *cs;
    int a;
    int b;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure, (void **)&cs) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return VMError::StackUnderflow;
    if (cs != 0)
        cs->SetInteger(a, b);
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Event - ScriptType::EngineStructure, cs) == 0)
        return VMError::StackOverflow;
    if (cs != 0)
        delete cs;
    return 0;
}

// From src/Scripting/0x00650860_ScriptCommand_GETEVENTFLOAT.cpp
// FUNCTION: 0x00650860
int ScriptCommand::GETEVENTFLOAT(int, int)
{
    CDataArrays *pCStack;
    int uStack;
    float fStack;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure,
                                                   (void **)&pCStack) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&uStack) == 0)
        return VMError::StackUnderflow;
    fStack = pCStack->GetFloat(uStack);
    if (g_pVirtualMachine->StackPushFloat(fStack) == 0)
        return VMError::StackOverflow;
    if (pCStack != 0)
        delete pCStack;
    return 0;
}

// From src/Scripting/0x006508F0_ScriptCommand_SETEVENTFLOAT.cpp
// FUNCTION: 0x006508F0
int ScriptCommand::SETEVENTFLOAT(int, int)
{
    CDataArrays *pCStack;
    int uStack;
    float fStack;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure,
                                                   (void **)&pCStack) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&uStack) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&fStack) == 0)
        return VMError::StackUnderflow;
    pCStack->SetFloat(uStack, fStack);
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Event - ScriptType::EngineStructure, pCStack) == 0)
        return VMError::StackOverflow;
    if (pCStack != 0)
        delete pCStack;
    return 0;
}

// From src/Scripting/0x00650990_ScriptCommand_GETEVENTOBJECT.cpp
// FUNCTION: 0x00650990
int ScriptCommand::GETEVENTOBJECT(int, int)
{
    CDataArrays *pStack;
    int idx;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure,
                                                   (void **)(int *)&pStack) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return VMError::StackUnderflow;
    int obj = pStack->GetObject(idx);
    if (g_pVirtualMachine->StackPushObject(obj) == 0)
        return VMError::StackOverflow;
    delete pStack;
    return 0;
}

// From src/Scripting/0x00650A10_ScriptCommand_SETEVENTOBJECT.cpp
// FUNCTION: 0x00650A10
int ScriptCommand::SETEVENTOBJECT(int, int)
{
    CDataArrays *pStack;
    int idx;
    int obj;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure,
                                                   (void **)(int *)&pStack) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    pStack->SetObject(idx, obj);
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Event - ScriptType::EngineStructure,
                                                    (void *)(int)pStack) == 0)
        return VMError::StackOverflow;
    delete pStack;
    return 0;
}

// From src/Scripting/0x00650AB0_ScriptCommand_GETEVENTSTRING.cpp
// FUNCTION: 0x00650AB0
int ScriptCommand::GETEVENTSTRING(int, int)
{
    ECBase::ECString s;
    CDataArrays *arr;
    int idx;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure, (void **)&arr) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return VMError::StackUnderflow;
    s = *(ECBase::ECString *)arr->GetString(idx);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    delete arr;
    return 0;
}

// From src/Scripting/0x00650BC0_ScriptCommand_SETEVENTSTRING.cpp
// FUNCTION: 0x00650BC0
int ScriptCommand::SETEVENTSTRING(int, int)
{
    ECBase::ECString s;
    CDataArrays *arr;
    int idx;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure, (void **)&arr) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    arr->SetString(idx, &s);
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Event - ScriptType::EngineStructure, arr) == 0)
        return VMError::StackOverflow;
    if (arr != 0)
        delete arr;
    return 0;
}

// From src/Scripting/0x00650F90_ScriptCommand_GETAREAFROMLOCATION.cpp
// FUNCTION: 0x00650F90
int ScriptCommand::GETAREAFROMLOCATION(int, int)
{
    void *obj = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Location - ScriptType::EngineStructure, &obj) == 0)
        return VMError::StackUnderflow;
    int v = ((ECObject *)obj)->areaId;
    if (g_pVirtualMachine->StackPushObject(v) == 0)
        return VMError::StackOverflow;
    if (obj == 0)
        return 0;
    delete reinterpret_cast<CScriptLocation *>(obj);
    return 0;
}

// From src/Scripting/0x00651000_ScriptCommand_SETLOCATIONAREA.cpp
// FUNCTION: 0x00651000
int ScriptCommand::SETLOCATIONAREA(int, int)
{
    CScriptLocation *obj = 0;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Location - ScriptType::EngineStructure,
                                                   (void **)(int *)&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&value) == 0)
        return VMError::StackUnderflow;
    obj->area = value;
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Location - ScriptType::EngineStructure,
                                                    (void *)(int)obj) == 0)
        return VMError::StackOverflow;
    if (obj != 0)
        delete obj;
    return 0;
}

// From src/Scripting/0x00651090_ScriptCommand_ISCOMMANDPLAYERISSUED.cpp
// FUNCTION: 0x00651090
int ScriptCommand::ISCOMMANDPLAYERISSUED(int, int)
{
    int obj = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Command - ScriptType::EngineStructure, (void **)&obj) ==
        0)
        return VMError::StackUnderflow;
    int value = 0;
    if (obj != 0)
        value = *(int *)(obj + 0x10);
    int ok = g_pVirtualMachine->StackPushInteger(value);
    return ok ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x006510F0_ScriptCommand_CLEARAMBIENTDIALOGS.cpp
// FUNCTION: 0x006510F0
int ScriptCommand::CLEARAMBIENTDIALOGS(int, int)
{
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CAmbientDialogManager::Get()->Clear(obj, obj == -1, 1);
    if (g_pVirtualMachine->StackPushInteger(1) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x00651150_ScriptCommand_PopEquipSlotAndWeaponSet.cpp
// FUNCTION: 0x00651150
bool ScriptCommand::PopEquipSlotAndWeaponSet(int *a, int *b)
{
    if (g_pVirtualMachine->StackPopInteger(a) == 0)
        return false;
    if (g_pVirtualMachine->StackPopInteger(b) != 0)
        return true;
    return false;
}

// From src/Scripting/0x00651190_ScriptCommand_STOPSOUND.cpp
// FUNCTION: 0x00651190
int ScriptCommand::STOPSOUND(int, int)
{
    ECBase::ECString path;
    if (g_pVirtualMachine->StackPopString(&path) == 0)
        return VMError::StackUnderflow;
    SoundManager::Get()->StopByPath(&path);
    return 0;
}

// From src/Scripting/0x00651240_ScriptCommand_PLAYCUTSCENE.cpp
// FUNCTION: 0x00651240
int ScriptCommand::PLAYCUTSCENE(int, int)
{
    int obj = -1;
    int r = g_pVirtualMachine->StackPopObject(&obj);
    return (r != 0) ? 0 : VMError::StackUnderflow;
}

// From src/Scripting/0x00651270_ScriptCommand_GetEffectValue.cpp
// FUNCTION: 0x00651270
int ScriptCommand::GetEffectValue(int id, int)
{
    CDataArrays *arr = 0;
    unsigned int idx;
    float f;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void **)(int *)&arr) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger((int *)&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    if (id == 0x2ab)
    {
        int v = -1;
        if (arr)
            v = arr->GetInteger(idx);
        if (g_pVirtualMachine->StackPushInteger(v) == 0)
            return Scripting::VMError::StackOverflow;
    }
    else if (id == 0x2ad)
    {
        f = -1.0f;
        if (arr)
            f = arr->GetFloat(idx);
        if (g_pVirtualMachine->StackPushFloat(f) == 0)
            return Scripting::VMError::StackOverflow;
    }
    else if (id == 0x2af)
    {
        int v = -1;
        if (arr)
            v = arr->GetObject(idx);
        if (g_pVirtualMachine->StackPushObject(v) == 0)
            return Scripting::VMError::StackOverflow;
    }
    else if (id == 0x2b1)
    {
        ECBase::ECString s;
        if (arr)
        {
            ECBase::ECString *p = arr->GetString(idx);
            s = *p;
        }
        if (g_pVirtualMachine->StackPushString(&s) == 0)
            return Scripting::VMError::StackOverflow;
    }
    if (arr)
        delete arr;
    return 0;
}

// From src/Scripting/0x00651430_ScriptCommand_SetEffectValue.cpp
// FUNCTION: 0x00651430
int ScriptCommand::SetEffectValue(int param, int)
{
    CDataArrays *arr = 0;
    int id;
    union {
        int i;
        float f;
    } value;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Effect - ScriptType::EngineStructure, (void **)&arr) ==
        0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    if (param == kSetEffectInteger)
    {
        if (g_pVirtualMachine->StackPopInteger(&value.i) == 0)
            return VMError::StackUnderflow;
        if (arr != 0)
            arr->SetInteger(id, value.i);
    }
    else if (param == kSetEffectFloat)
    {
        if (g_pVirtualMachine->StackPopFloat(&value.f) == 0)
            return VMError::StackUnderflow;
        if (arr != 0)
            arr->SetFloat(id, value.f);
    }
    else if (param == kSetEffectObject)
    {
        if (g_pVirtualMachine->StackPopObject(&value.i) == 0)
            return VMError::StackUnderflow;
        if (arr != 0)
            arr->SetObject(id, value.i);
    }
    else if (param == kSetEffectString)
    {
        ECBase::ECString s;
        if (g_pVirtualMachine->StackPopString(&s) == 0)
            return VMError::StackUnderflow;
        if (arr != 0)
            arr->SetString(id, &s);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Effect - ScriptType::EngineStructure, arr) == 0)
        return VMError::StackOverflow;
    if (arr != 0)
        delete arr;
    return 0;
}

// From src/Scripting/0x00651610_ScriptCommand_GETPARTY.cpp
// FUNCTION: 0x00651610
int ScriptCommand::GETPARTY(int, int)
{
    void *obj;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    int r = g_pVirtualMachine->StackPushObject(-1);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00651650_ScriptCommand_GETTACTICPRESETID.cpp
// FUNCTION: 0x00651650
int ScriptCommand::GETTACTICPRESETID(int, int)
{
    int obj;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    PartyTactics *t = PartyTactics::Of(obj);
    if (t != 0)
        result = t->GetPresetId();
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x006516B0_ScriptCommand_SETTACTICPRESETID.cpp
// FUNCTION: 0x006516B0
int ScriptCommand::SETTACTICPRESETID(int, int)
{
    int obj;
    int id;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    PartyTactics *t = PartyTactics::Of(obj);
    if (t != 0)
        t->SetPresetId(id);
    return 0;
}

// From src/Scripting/0x00651710_ScriptCommand_ADDTACTICPRESETID.cpp
// FUNCTION: 0x00651710
int ScriptCommand::ADDTACTICPRESETID(int, int)
{
    int obj;
    int presetId;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&presetId) == 0)
        return VMError::StackUnderflow;
    PartyTactics *tactics = PartyTactics::Of(obj);
    if (tactics != 0)
        tactics->AddPresetId(presetId);
    return 0;
}

// From src/Scripting/0x00651770_ScriptCommand_PRELOADCHARGEN.cpp
// FUNCTION: 0x00651770
int ScriptCommand::PRELOADCHARGEN(int, int)
{
    ForScript_PreloadCharGen();
    return 0;
}

// From src/Scripting/0x00651780_ScriptCommand_SHOWTUTORIAL.cpp
// FUNCTION: 0x00651780
int ScriptCommand::SHOWTUTORIAL(int, int)
{
    int value = 0;
    int r = g_pVirtualMachine->StackPopInteger(&value);
    return (r != 0) ? 0 : VMError::StackUnderflow;
}

// From src/Scripting/0x00651880_ScriptCommand_FB_SETEFFECTRESOURCE.cpp
// FUNCTION: 0x00651880
int ScriptCommand::FB_SETEFFECTRESOURCE(int, int)
{

    ECBase::ECString name;
    ECBase::ECString res;
    float value;
    if (!g_pVirtualMachine->StackPopString(&name))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopString(&res))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopFloat(&value))
        return VMError::StackUnderflow;
    if (g_currentFrameBufferEffects != 0)
    {
        Renderer::FrameBufferEffect *e = g_currentFrameBufferEffects->Find(&name);
        if (e == 0)
            return 0;
        {
            Renderer::FBFloat32Resource *r = (Renderer::FBFloat32Resource *)e->FindResource(&res);
            if (r != 0 && r->kind == 3)
                r->SetValue(value);
        }
    }
    return 0;
}

// From src/Scripting/0x006519B0_ScriptCommand_FB_SETEFFECTENABLED.cpp
// FUNCTION: 0x006519B0
int ScriptCommand::FB_SETEFFECTENABLED(int, int)
{
    ECBase::ECString name;
    int enabled;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&enabled) == 0)
        return VMError::StackUnderflow;
    if (g_currentFrameBufferEffects != 0)
    {
        Renderer::FrameBufferEffect *fx = g_currentFrameBufferEffects->Find(&name);
        if (fx != 0)
            fx->SetEnabled(enabled != 0);
    }
    return 0;
}

// From src/Scripting/0x00651AB0_ScriptCommand_GETPLATFORM.cpp
// FUNCTION: 0x00651AB0
int ScriptCommand::GETPLATFORM(int, int)
{
    int r = g_pVirtualMachine->StackPushInteger(ScriptConst::PLATFORM_PC);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00651AD0_ScriptCommand_DEBUGSENDRAWINPUTEVENT.cpp
// FUNCTION: 0x00651AD0
int ScriptCommand::DEBUGSENDRAWINPUTEVENT(int, int)
{
    int v = 0;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// From src/Scripting/0x00651B90_ScriptCommand_DEBUGSETCURSORPOSITION.cpp
// FUNCTION: 0x00651B90
int ScriptCommand::DEBUGSETCURSORPOSITION(int, int)
{
    int a = 0;
    int b = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) != 0)
        return 0;
    return VMError::StackUnderflow;
}

// From src/Scripting/0x00651BE0_ScriptCommand_UnlockAchievement.cpp
// FUNCTION: 0x00651BE0
int ScriptCommand::UnlockAchievement(int id, int)
{
    ECBase::ECString name;
    int index;
    if (id == kUnlockAchievement)
    {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return VMError::StackUnderflow;
        if (EclipseGame::Get() != 0)
            EclipseGame::Get()->GetOnlineFeatures()->UnlockAchievementByName(name);
    }
    else if (id == kUnlockAchievementById)
    {
        if (g_pVirtualMachine->StackPopInteger(&index) == 0)
            return VMError::StackUnderflow;
        if (EclipseGame::Get() != 0)
            EclipseGame::Get()->GetOnlineFeatures()->UnlockAchievementByIndex(index);
    }
    return 0;
}

// FUNCTION: 0x00652370
void CCModule::SetSharedCharAreaName(ECBase::ECString name)
{
    sharedCharAreaName = name;
}

// FUNCTION: 0x006523D0
void CCModule::SetSharedChar2DAName(ECBase::ECString name)
{
    partyPicker = name;
}

// From src/Scripting/0x00651CF0_ScriptCommand_GetHasAchievement.cpp
// FUNCTION: 0x00651CF0
int ScriptCommand::GetHasAchievement(int cmd, int argc)
{
    bool found = false;
    ECBase::ECString name;
    int idx;
    if (cmd == 0x275)
    {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return Scripting::VMError::StackUnderflow;
        if (EclipseGame::Get() != 0)
        {
            if (EclipseGame::Get()->GetOnlineFeatures()->HasAchievementByName(name) != 0)
                found = true;
        }
    }
    else if (cmd == 0x25b)
    {
        if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
            return Scripting::VMError::StackUnderflow;
        if (EclipseGame::Get() != 0)
        {
            if (EclipseGame::Get()->GetOnlineFeatures()->HasAchievementByIndex(idx) != 0)
                found = true;
        }
    }
    if (g_pVirtualMachine->StackPushInteger(found) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00651E20_ScriptCommand_INCREMENTACHIEVEMENTCOUNT.cpp
// FUNCTION: 0x00651E20
int ScriptCommand::INCREMENTACHIEVEMENTCOUNT(int, int)
{
    int a = 0;
    int r = -1;
    int b = 1;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    if (EclipseGame::Get() != 0)
    {
        r = EclipseGame::Get()->GetOnlineFeatures()->ForScript_IncrementAchievementCountByID(a, b);
    }
    if (g_pVirtualMachine->StackPushInteger(r) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00651EC0_ScriptCommand_UPDATESTAT.cpp
// FUNCTION: 0x00651EC0
int ScriptCommand::UPDATESTAT(int, int)
{
    ECBase::ECString s1;
    ECBase::ECString s2;
    float f = 0.0f;
    int i1;
    int i2;
    if (g_pVirtualMachine->StackPopString(&s1) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&i1) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&i2) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&s2) == 0)
        return Scripting::VMError::StackUnderflow;
    if (EclipseGame::Get() != 0)
    {
        EclipseGame::Get()->GetOnlineFeatures()->ForScript_UpdateOnlineStatistic(s1, i1, i2, f, s2);
    }
    return 0;
}

// From src/Scripting/0x00652050_ScriptCommand_GETSTAT.cpp
// FUNCTION: 0x00652050
int ScriptCommand::GETSTAT(int, int)
{
    ECBase::ECString s;
    int v;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
    {
        return Scripting::VMError::StackUnderflow;
    }
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
    {
        return Scripting::VMError::StackUnderflow;
    }
    if (EclipseGame::Get() != 0)
    {
        EclipseGame::Get()->GetOnlineFeatures()->ForScript_GetOnlineStatistic(s, v);
    }
    if (g_pVirtualMachine->StackPushFloat(0.0f) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00652170_ScriptCommand_SENDTELEMTRY.cpp
// FUNCTION: 0x00652170
int ScriptCommand::SENDTELEMTRY(int, int)
{
    ECBase::ECString s;
    int a;
    int b;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    if (EclipseGame::Get() != 0)
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(a, b, &s, 0);
    return 0;
}

// From src/Scripting/0x00652260_ScriptCommand_ISPRC.cpp
// FUNCTION: 0x00652260
int ScriptCommand::ISPRC(int, int)
{
    ECBase::ECString s;
    int v = 0;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPushInteger(0) == 0)
        return VMError::StackOverflow;
    return 0;
}
