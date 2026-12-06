// The original translation unit of the object 0x006D2790..0x006D3C30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ScriptingPCH.h"
#include "ClientAIMaster.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "EngineServices.h"
#include "ECLog.h"
#include "CVirtualMachine.h"
#include "CreatureProperties.h"
#include "CCCreatureStats.h"
#include "CCCreature.h"
#include "CCObject.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include "CScriptEvent.h"
#include "CClientVirtualMachineCommands.h"
#include "ClientScriptCommand.h"
#include "ScriptCommand.h"
#include "VMCommandHandler.h"
#include "EC/WorldTimer.h"
#include "CommandPool.h"
#include "Command.h"
#include "CSCommandHandler.h"
#include "CGameEffect.h"
#include "Clock.h"
#include "CTlkTable.h"

extern CTlkTable *g_tlkTable;

extern const bool DAT_00AF1110;

static __forceinline void GetText(CTlkTable *table, int id, ECBase::ECString *out)
{
    table->tlkFlag = DAT_00AF1110;
    table->GetString(id, out, 0);
}

#include <string>
#include <vector>
#include <windows.h>
#include "Animation/AnimationManager.h"
#include <stdlib.h>
#include <math.h>
#include "EclipseGame.h"
#include "CCModule.h"
#include "GameMode.h"
#include "CRules.h"
#include "C2DASource.h"
#include "Equipment.h"
#include "CCPlaceable.h"
#include "CCParty.h"
#include "CGameObject.h"
#include <xmmintrin.h>
#include "CProjectileManager.h"
#include "CProjectile.h"
#include "CCItem.h"
#include "ECBase/ECDynArray.h"
#include "GameModeController.h"
#include "GdaStore.h"
#include "CResRef.h"
#include "ResRef.h"
#include "CCArea.h"
#include "CCCombatData.h"
#include "CAppearance.h"
#include "ItemLocation.h"
#include "ItemMove.h"
#include "Inventory.h"
#include "ScriptArray.h"
#include "CCAreaOfEffectObject.h"
#include "CDataArrays.h"
#include "CGameObjectArray.h"
#include "EquipSlotKey.h"
#include "CreatureProperty.h"
#include "Orders.h"
#include "PlayerSteering.h"
#include "ScriptStackValue.h"
#include "CVirtualMachineScript.h"
#include "ScriptVariableTable.h"
#include "ScriptVariableKey.h"
#include "ItemIteratorHandle.h"
#include "ItemIteratorImpl.h"
#include "EffectsHolder.h"
#include "CScriptLocation.h"
#include <new>
#include "VC8StringOperations.h"
#include "GUI/PrintToLogWindowMessage.h"
#include "Console/Console.h"
#include "SmartData/TokenManager.h"
#include "PartyTactics.h"
#include "PartyTacticEntry.h"
#include "OnlineFeatures.h"
#include "IGUISystem.h"
#include "CCPlayer.h"
#include "CRoom.h"
#include "GameModeDialog.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "Money.h"
#include "MessageRegistry.h"
#include "Game/ScriptConstants.h"
#include "Scripting/VMOpcodes.h"

extern "C" unsigned long __stdcall GetTickCount();

namespace ScriptType = Scripting::ScriptType;

namespace VMError = Scripting::VMError;

// Client VM command ID constants emitted at 0x00B11100..0x00B113AF (688 bytes, 172 u32s:
// 0..35, 37..172, skipping 0x24; 0xAC = command count).
extern const unsigned int CLIENT_COMMAND_CONSOLECOMMAND = 0;
extern const unsigned int CLIENT_COMMAND_ISCAMPAIGNLOADED = 1;
extern const unsigned int CLIENT_COMMAND_SHUTDOWN = 2;
extern const unsigned int CLIENT_COMMAND_PERFORMWALKTO = 3;
extern const unsigned int CLIENT_COMMAND_VECTOR = 4;
extern const unsigned int CLIENT_COMMAND_EQUIPITEM = 5;
extern const unsigned int CLIENT_COMMAND_UNEQUIPITEM = 6;
extern const unsigned int CLIENT_COMMAND_GETITEMINEQUIPSLOT = 7;
extern const unsigned int CLIENT_COMMAND_PRINTTOLOG = 8;
extern const unsigned int CLIENT_COMMAND_ASSERT = 9;
extern const unsigned int CLIENT_COMMAND_SETWAITTIMEOUT = 10;
extern const unsigned int CLIENT_COMMAND_GETSELECTEDCHARACTER = 11;
extern const unsigned int CLIENT_COMMAND_GETCONTROLLEDCHARACTER = 12;
extern const unsigned int CLIENT_COMMAND_GETISOBJECTVALID = 13;
extern const unsigned int CLIENT_COMMAND_GETPOSITION = 14;
extern const unsigned int CLIENT_COMMAND_GETOBJECTBYTAG = 15;
extern const unsigned int CLIENT_COMMAND_GETDISTANCEBETWEENOBJECTS = 16;
extern const unsigned int CLIENT_COMMAND_GETCURRENTANIMATION = 17;
extern const unsigned int CLIENT_COMMAND_PERFORMUSEOBJECT = 18;
extern const unsigned int CLIENT_COMMAND_PRINTTOLOGANDFLUSH = 19;
extern const unsigned int CLIENT_COMMAND_EXIT = 20;
extern const unsigned int CLIENT_COMMAND_STRINGTOINT = 21;
extern const unsigned int CLIENT_COMMAND_PERFORMATTACK = 22;
extern const unsigned int CLIENT_COMMAND_GETCURRENTHEALTH = 23;
extern const unsigned int CLIENT_COMMAND_GETARMOUR = 24;
extern const unsigned int CLIENT_COMMAND_GETISDEAD = 25;
extern const unsigned int CLIENT_COMMAND_PERFORMABILITY = 26;
extern const unsigned int CLIENT_COMMAND_INTTOSTRING = 27;
extern const unsigned int CLIENT_COMMAND_PRINTTOCONSOLE = 28;
extern const unsigned int CLIENT_COMMAND_GETINTTOKEN = 29;
extern const unsigned int CLIENT_COMMAND_GETFLOATTOKEN = 30;
extern const unsigned int CLIENT_COMMAND_GETSTRINGTOKEN = 31;
extern const unsigned int CLIENT_COMMAND_SETINTTOKEN = 32;
extern const unsigned int CLIENT_COMMAND_SETFLOATTOKEN = 33;
extern const unsigned int CLIENT_COMMAND_SETSTRINGTOKEN = 34;
extern const unsigned int CLIENT_COMMAND_GETPARTYSIZE = 35;
extern const unsigned int CLIENT_COMMAND_PROBE = 37;
extern const unsigned int CLIENT_COMMAND_INTTOFLOAT = 38;
extern const unsigned int CLIENT_COMMAND_FLOATTOINT = 39;
extern const unsigned int CLIENT_COMMAND_PERFORMDIALOG = 40;
extern const unsigned int CLIENT_COMMAND_PRINTTOLOGWINDOW = 41;
extern const unsigned int CLIENT_COMMAND_SENDDIALOGREPLY = 42;
extern const unsigned int CLIENT_COMMAND_SETANIMATION = 43;
extern const unsigned int CLIENT_COMMAND_PLAYFIREANDFORGETANIMATION = 44;
extern const unsigned int CLIENT_COMMAND_GETANIMATIONLENGTH = 45;
extern const unsigned int CLIENT_COMMAND_GETANIMATIONEVENTTIME = 46;
extern const unsigned int CLIENT_COMMAND_SETCOMBATSTATE = 47;
extern const unsigned int CLIENT_COMMAND_GETAREANAME = 48;
extern const unsigned int CLIENT_COMMAND_VECTORTOSTRING = 49;
extern const unsigned int CLIENT_COMMAND_ISINDIALOG = 50;
extern const unsigned int CLIENT_COMMAND_GETSTRINGLENGTH = 51;
extern const unsigned int CLIENT_COMMAND_SUBSTRING = 52;
extern const unsigned int CLIENT_COMMAND_GETCOMBATSTATE = 53;
extern const unsigned int CLIENT_COMMAND_GETWAITUNTILRESULT = 54;
extern const unsigned int CLIENT_COMMAND_GET2DARESOURCE = 55;
extern const unsigned int CLIENT_COMMAND_GET2DASTRING = 56;
extern const unsigned int CLIENT_COMMAND_GET2DAINT = 57;
extern const unsigned int CLIENT_COMMAND_GET2DAFLOAT = 58;
extern const unsigned int CLIENT_COMMAND_GET2DAROWS = 59;
extern const unsigned int CLIENT_COMMAND_GET2DACOLUMNS = 60;
extern const unsigned int CLIENT_COMMAND_FLOATTOSTRING = 61;
extern const unsigned int CLIENT_COMMAND_GETARRAYSIZE = 62;
extern const unsigned int CLIENT_COMMAND_RANDOM = 63;
extern const unsigned int CLIENT_COMMAND_GETISVISIBLE = 64;
extern const unsigned int CLIENT_COMMAND_SQRT = 65;
extern const unsigned int CLIENT_COMMAND_GETROOMID = 66;
extern const unsigned int CLIENT_COMMAND_GETROOMVISIBILITY = 67;
extern const unsigned int CLIENT_COMMAND_GETTIME = 68;
extern const unsigned int CLIENT_COMMAND_UNUSED_45 = 69;
extern const unsigned int CLIENT_COMMAND_GETOBJECTTAG = 70;
extern const unsigned int CLIENT_COMMAND_ISHOSTILETOPLAYER = 71;
extern const unsigned int CLIENT_COMMAND_GETISLEVELLOADED = 72;
extern const unsigned int CLIENT_COMMAND_GETEFFECTS = 73;
extern const unsigned int CLIENT_COMMAND_HASEFFECTS = 74;
extern const unsigned int CLIENT_COMMAND_GETACTIVEWEAPONSET = 75;
extern const unsigned int CLIENT_COMMAND_SWITCHWEAPONSET = 76;
extern const unsigned int CLIENT_COMMAND_PERFORMLOOTOBJECT = 77;
extern const unsigned int CLIENT_COMMAND_GUIPRINTHIERARCHY = 78;
extern const unsigned int CLIENT_COMMAND_GUIFINDELEMENT = 79;
extern const unsigned int CLIENT_COMMAND_GUICALLFUNCTION = 80;
extern const unsigned int CLIENT_COMMAND_GETITEMSININVENTORY = 81;
extern const unsigned int CLIENT_COMMAND_OBJECTTOSTRING = 82;
extern const unsigned int CLIENT_COMMAND_FINDSUBSTRING = 83;
extern const unsigned int CLIENT_COMMAND_GETMODULE = 84;
extern const unsigned int CLIENT_COMMAND_STRINGUPPERCASE = 85;
extern const unsigned int CLIENT_COMMAND_STRINGLOWERCASE = 86;
extern const unsigned int CLIENT_COMMAND_GETLOCALSTRING = 87;
extern const unsigned int CLIENT_COMMAND_SETLOCALSTRING = 88;
extern const unsigned int CLIENT_COMMAND_GETLOCALINT = 89;
extern const unsigned int CLIENT_COMMAND_SETLOCALINT = 90;
extern const unsigned int CLIENT_COMMAND_GETLOCALFLOAT = 91;
extern const unsigned int CLIENT_COMMAND_SETLOCALFLOAT = 92;
extern const unsigned int CLIENT_COMMAND_SENDTPMMESSAGE = 93;
extern const unsigned int CLIENT_COMMAND_GETOBJECTACTIVE = 94;
extern const unsigned int CLIENT_COMMAND_SETOBJECTACTIVE = 95;
extern const unsigned int CLIENT_COMMAND_GETPERCEIVEDCREATURELIST = 96;
extern const unsigned int CLIENT_COMMAND_GETCREATUREPROPERTY = 97;
extern const unsigned int CLIENT_COMMAND_SETCREATUREPROPERTY = 98;
extern const unsigned int CLIENT_COMMAND_GETM2DASTRING = 99;
extern const unsigned int CLIENT_COMMAND_GETM2DARESOURCE = 100;
extern const unsigned int CLIENT_COMMAND_GETM2DAINT = 101;
extern const unsigned int CLIENT_COMMAND_GETM2DAFLOAT = 102;
extern const unsigned int CLIENT_COMMAND_GETM2DAROWS = 103;
extern const unsigned int CLIENT_COMMAND_GETM2DACOLUMNS = 104;
extern const unsigned int CLIENT_COMMAND_CLEARPERCEPTIONLIST = 105;
extern const unsigned int CLIENT_COMMAND_ISPERCEIVING = 106;
extern const unsigned int CLIENT_COMMAND_SETORIENTATION = 107;
extern const unsigned int CLIENT_COMMAND_GETORIENTATION = 108;
extern const unsigned int CLIENT_COMMAND_SETPOSITION = 109;
extern const unsigned int CLIENT_COMMAND_GETCURRENTSCRIPTNAME = 110;
extern const unsigned int CLIENT_COMMAND_GETRESREF = 111;
extern const unsigned int CLIENT_COMMAND_GETATTACKTARGET = 112;
extern const unsigned int CLIENT_COMMAND_GETCOMMANDQUEUESIZE = 113;
extern const unsigned int CLIENT_COMMAND_ADDCOMMAND = 114;
extern const unsigned int CLIENT_COMMAND_COMMANDMOVETOOBJECT = 115;
extern const unsigned int CLIENT_COMMAND_RANDOMFLOAT = 116;
extern const unsigned int CLIENT_COMMAND_ISSTRINGEMPTY = 117;
extern const unsigned int CLIENT_COMMAND_GETWEAPONSTYLE = 118;
extern const unsigned int CLIENT_COMMAND_SETSTEALTHENABLED = 119;
extern const unsigned int CLIENT_COMMAND_SETOBJECTTAG = 120;
extern const unsigned int CLIENT_COMMAND_SETPLACEABLESTATE = 121;
extern const unsigned int CLIENT_COMMAND_INTRIGGER = 122;
extern const unsigned int CLIENT_COMMAND_CHECKLINEOFSIGHTOBJECT = 123;
extern const unsigned int CLIENT_COMMAND_ADDABILITY = 124;
extern const unsigned int CLIENT_COMMAND_HASABILITY = 125;
extern const unsigned int CLIENT_COMMAND_GETPLACEABLESTATE = 126;
extern const unsigned int CLIENT_COMMAND_GETSTEALTHENABLED = 127;
extern const unsigned int CLIENT_COMMAND_GETEFFECTID = 128;
extern const unsigned int CLIENT_COMMAND_ISEFFECTVALID = 129;
extern const unsigned int CLIENT_COMMAND_GETREMAININGCOOLDOWN = 130;
extern const unsigned int CLIENT_COMMAND_GETCREATUREGORELEVEL = 131;
extern const unsigned int CLIENT_COMMAND_STRINGTOFLOAT = 132;
extern const unsigned int CLIENT_COMMAND_GETHERO = 133;
extern const unsigned int CLIENT_COMMAND_GETAREA = 134;
extern const unsigned int CLIENT_COMMAND_ENGINE_SETIMMORTAL = 135;
extern const unsigned int CLIENT_COMMAND_COS = 136;
extern const unsigned int CLIENT_COMMAND_SIN = 137;
extern const unsigned int CLIENT_COMMAND_TAN = 138;
extern const unsigned int CLIENT_COMMAND_ACOS = 139;
extern const unsigned int CLIENT_COMMAND_ASIN = 140;
extern const unsigned int CLIENT_COMMAND_ATAN = 141;
extern const unsigned int CLIENT_COMMAND_GETPARTYLIST = 142;
extern const unsigned int CLIENT_COMMAND_GETITEMMATERIALTYPE = 143;
extern const unsigned int CLIENT_COMMAND_DOAREATRANSITION = 144;
extern const unsigned int CLIENT_COMMAND_OPENITEMUPGRADEGUI = 145;
extern const unsigned int CLIENT_COMMAND_GETPLACEABLETREASURERANK = 146;
extern const unsigned int CLIENT_COMMAND_GETCREATURERANK = 147;
extern const unsigned int CLIENT_COMMAND_GETMONEY = 148;
extern const unsigned int CLIENT_COMMAND_GETNEARESTOBJECTBYTAG = 149;
extern const unsigned int CLIENT_COMMAND_GETNEARESTOBJECT = 150;
extern const unsigned int CLIENT_COMMAND_GETNEARESTOBJECTBYGROUP = 151;
extern const unsigned int CLIENT_COMMAND_GETNEARESTOBJECTBYHOSTILITY = 152;
extern const unsigned int CLIENT_COMMAND_GETNEARESTOBJECTTOLOCATION = 153;
extern const unsigned int CLIENT_COMMAND_GETOBJECTVISIBILITY = 154;
extern const unsigned int CLIENT_COMMAND_GETVISUALEFFECTID = 155;
extern const unsigned int CLIENT_COMMAND_FIREPROJECTILETOPOSITION = 156;
extern const unsigned int CLIENT_COMMAND_FIREPROJECTILEATOBJECT = 157;
extern const unsigned int CLIENT_COMMAND_SETTACTICENTRY = 158;
extern const unsigned int CLIENT_COMMAND_SETNUMTACTICS = 159;
extern const unsigned int CLIENT_COMMAND_SETPRIMARYCONTROLLED = 160;
extern const unsigned int CLIENT_COMMAND_GETCREATUREBODYBAG = 161;
extern const unsigned int CLIENT_COMMAND_GETOBJECTSINAREA = 162;
extern const unsigned int CLIENT_COMMAND_GETOBJECTTYPE = 163;
extern const unsigned int CLIENT_COMMAND_GETOBJECTINTERACTIVE = 164;
extern const unsigned int CLIENT_COMMAND_GETPLACEABLEBASETYPE = 165;
extern const unsigned int CLIENT_COMMAND_GETBASEITEMTYPE = 166;
extern const unsigned int CLIENT_COMMAND_GETCREATURETREASURECATEGORY = 167;
extern const unsigned int CLIENT_COMMAND_GETPLACEABLETREASURECATEGORY = 168;
extern const unsigned int CLIENT_COMMAND_GETITEMVALUE = 169;
extern const unsigned int CLIENT_COMMAND_GETCREATURERACIALTYPE = 170;
extern const unsigned int CLIENT_COMMAND_GETHASACHIEVEMENTBYID = 171;
extern const unsigned int CLIENT_COMMAND_COUNT = 172;

namespace
{
// Handler IDs from the CClientVirtualMachineCommands (client-side) dispatch
// table. This is a distinct ID space from the server CVirtualMachineCommands
// table in ScriptCommand.cpp (e.g. client kGetArea = 0x86 / kGetAttackTarget =
// 0x70 vs server 0xdf / 0x20a).
enum ClientCommandId
{
    kGetPosition = 0x0e,
    kGetEffects = 0x49,
    kHasEffects = 0x4a,
    kStringUpperCase = 0x55,
    kStringLowerCase = 0x56,
    kGetLocalInt = 0x59,
    kSetLocalInt = 0x5a,
    kGetLocalFloat = 0x5b,
    kSetLocalFloat = 0x5c,
    kGetObjectActive = 0x5e,
    kGetM2DAString = 0x63,
    kGetM2DAResource = 0x64,
    kGetM2DAInt = 0x65,
    kGetM2DAFloat = 0x66,
    kSetOrientation = 0x6b,
    kGetOrientation = 0x6c,
    kSetPosition = 0x6d,
    kGetAttackTarget = 0x70,
    kGetWeaponStyle = 0x76,
    kSetStealthEnabled = 0x77,
    kGetStealthEnabled = 0x7f,
    kGetArea = 0x86,
    kGetNearestObjectByTag = 0x95,
    kGetNearestObject = 0x96,
    kGetNearestObjectByGroup = 0x97,
    kGetNearestObjectByHostility = 0x98,
    kGetNearestObjectToLocation = 0x99,
    kFireProjectileToPosition = 0x9c,
    kFireProjectileAtObject = 0x9d,
    kGetObjectsInArea = 0xa2,
    kGetObjectInteractive = 0xa4,
};

} // namespace

extern CRules *g_rules;

extern CClientExoApp *g_clientExoApp;

extern CVirtualMachine *g_VirtualMachine;

extern const bool DAT_00B59409;

extern const unsigned char DAT_00B593FC;

extern const unsigned char DAT_00B59400;

extern const float g_lineOfSightEyeHeight;

void *GetControlledCreature();

bool IsLogSuppressed();

static __forceinline CreatureProperty *const *PropPtrAt(CreatureProperties &props, unsigned int id)
{
    static CreatureProperty *const nullProp = 0;
    if (id < props.InlineSize())
        return &props.CheckedAt(id);
    return &nullProp;
}

static __forceinline float LookupCreaturePropCurrent(CreatureProperties &props, unsigned int id)
{
    if (*PropPtrAt(props, id) != 0)
        return (*props.GetProperty(id))->GetCurrent();
    return 0.0f;
}

static __forceinline float LookupCreaturePropTotal(CreatureProperties &props, unsigned int id)
{
    if (*PropPtrAt(props, id) != 0)
        return (*props.GetProperty(id))->GetTotal();
    return 0.0f;
}

static __forceinline ResRef CopyResRef(const void *p)
{
    return *static_cast<const ResRef *>(p);
}

template __declspec(noinline) std::list<Command *>::size_type std::list<Command *>::size() const;

#pragma inline_depth(0)
#include "ECResMan/ResMan.h"
#include "ECResMan/ResourceSource.h"
#include "ECResMan/RIMSource.h"
#include "ECResMan/DirectorySource.h"
#include "ECResMan/ErfSource.h"
#include "ECResMan/DeleteSourceTask.h"
#include "ECResMan/RIMLoadTask.h"
#include "Multithreading/ThreadManager.h"
#include "Resource.h"
#include "dao_vc8_intrin.h"

namespace ECBase
{
inline size_t hash_value(const ECString &value)
{
    return stdext::hash_value(value.textref());
}

} // namespace ECBase

#undef Yield
#undef FindResource

namespace Multithreading
{
unsigned int GetCurrentThreadId();

void Yield();

} // namespace Multithreading

extern unsigned int g_streamingThreadId;

template __declspec(noinline) std::pair<std::list<ECResMan::ResourceSource *>::iterator, bool>::pair();

typedef Map<unsigned int, void *>::Tree MakerMap;

typedef std::_Tree<std::_Tmap_traits<unsigned int, void *, MakerMap::key_compare, MakerMap::allocator_type, false> >
    MakerTree;

#include "ECResMan/NameList.h"

template __declspec(noinline) void std::list<ECBase::ECString>::push_back(const ECBase::ECString &);

extern "C" void __cdecl _invalid_parameter_noinfo();

#include <stddef.h>

namespace
{
typedef ECResMan::ResourceSource StdLayoutClass0;

typedef char StdOffset0_name[offsetof(StdLayoutClass0, name) == 0x4 ? 1 : -1];

typedef char StdOffset0_map[offsetof(StdLayoutClass0, map) == 0x20 ? 1 : -1];

typedef char StdOffset0_list[offsetof(StdLayoutClass0, list) == 0x50 ? 1 : -1];

typedef char StdOffset0_priority[offsetof(StdLayoutClass0, priority) == 0x60 ? 1 : -1];

typedef char StdOffset0_refCount[offsetof(StdLayoutClass0, refCount) == 0x64 ? 1 : -1];

typedef char StdOffset0_closed[offsetof(StdLayoutClass0, closed) == 0x68 ? 1 : -1];

typedef char StdOffset0_open[offsetof(StdLayoutClass0, open) == 0x69 ? 1 : -1];

typedef char StdOffset0_flag6a[offsetof(StdLayoutClass0, flag6a) == 0x6A ? 1 : -1];

typedef char StdOffset0_mutex[offsetof(StdLayoutClass0, mutex) == 0x6C ? 1 : -1];

} // namespace

#include <list>
#include "ObjectTimer.h"
#include "CAIEvent.h"
#include "VfxManager.h"
#include "ECStack.h"

// The exe calls these list members out of line.
template __declspec(noinline) std::pair<std::list<unsigned int>::iterator, bool>::pair(); // 0x005389F0

template __declspec(noinline) std::pair<std::list<void *>::iterator, bool>::pair(); // 0x005389F0

template __declspec(noinline) void std::list<unsigned int>::push_back(const unsigned int &value); // 0x00698C30

#include "CVirtualMachineCommands.h"
#include "CVirtualMachineCmdImplementer.h"
#include "CResGFF.h"
#include <CNetLayer.h>
#include <string.h>

void operator delete(void *p) throw();

class CNetLayer;

#include "LocString.h"

extern CTlkTable *g_tlkTable;

__forceinline ECBase::ECString LookupText(int id)
{
    ECBase::ECString tmp;
    g_tlkTable->tlkFlag = DAT_00AF1110;
    g_tlkTable->GetString(id, static_cast<ECBase::ECString *>(&tmp), 0);
    return tmp;
}

// From
// src/Scripting/0x006D2790_CClientVirtualMachineCommands_ExecuteCommand.cpp
// FUNCTION: 0x006D2790
int CClientVirtualMachineCommands::ExecuteCommand(int commandId, int parameterCount)
{
    if (commandId < 0xac && commandTable[commandId] != 0)
    {
        Clock::Microseconds();
        return (this->*commandTable[commandId])(commandId, parameterCount);
    }
    return -0x282;
}

// The folded return-0 body (shared with the virtual stubs of CClientVirtualMachineCommands) that ErfSource::Add
// and Resource::Load call on the manager.
// FUNCTION: 0x006D27D0
Resource *ECResMan::ResMan::ReturnZero_16(void *name, void *list, int flag, int zero)
{
    return 0;
}

int CClientVirtualMachineCommands::ReceiveFromDebugger(void *, void *)
{
    return 0;
}

// FUNCTION: 0x006D27E0
int CClientVirtualMachineCommands::CompareGameDefinedStructure(int, void *, void *)
{
    return 0;
}

// From
// src/Scripting/0x006D27F0_CClientVirtualMachineCommands_GetGameDefinedStructureName.cpp
// FUNCTION: 0x006D27F0
ECBase::ECString CClientVirtualMachineCommands::GetGameDefinedStructureName(int type)
{
    return ECBase::ECString("");
}

// From
// src/Scripting/0x006D2820_CClientVirtualMachineCommands_DescribeGameDefinedStructure.cpp
// FUNCTION: 0x006D2820
void CClientVirtualMachineCommands::DescribeGameDefinedStructure(int a1, void *a2, int *out, void **a4, void **a5)
{
    *out = 0;
}

// FUNCTION: 0x006D2830
int ClientScriptCommand::CONSOLECOMMAND(int commandId, int parameterCount)
{
    ECBase::ECString popped;
    ECBase::ECString result;
    if (g_VirtualMachine->StackPopString(&popped) == 0)
        return VMError::StackUnderflow;
    Console::Console *console = static_cast<Console::Console *>(Console::Console::Get());
    result = console->ExecuteCommand(popped, false);
    if (g_VirtualMachine->StackPushString(&result) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D2950
int ClientScriptCommand::UNEQUIPITEM(int commandId, int parameterCount)
{
    void *obj;
    int r = g_VirtualMachine->StackPopObject((int *)&obj);
    return r != 0 ? 0 : VMError::StackUnderflow;
}

// FUNCTION: 0x006D2980
int ClientScriptCommand::STRINGTOINT(int id, int nArgs)
{
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    int v = ((ECBase::ECString *)&s)->WideToLongSigned();
    if (g_VirtualMachine->StackPushInteger(v) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D2A40
int ClientScriptCommand::SETWAITTIMEOUT(int id, int nArgs)
{
    float seconds;
    if (g_VirtualMachine->StackPopFloat(&seconds) == 0)
        return VMError::StackUnderflow;
    int ms = (int)((double)seconds * 1000.0);
    this->vf3C(ms);
    return 0;
}

// FUNCTION: 0x006D2A90
int ClientScriptCommand::GETANIMATIONLENGTH(int id, int nArgs)
{
    ECBase::ECString name;
    if (g_VirtualMachine->StackPopString(&name) == 0)
    {
        return VMError::StackUnderflow;
    }
    Animation::AnimationManager *mgr = Animation::AnimationManager::Get();
    float length = mgr->GetAnimationLength(name);
    if (g_VirtualMachine->StackPushFloat(length) == 0)
    {
        return VMError::StackOverflow;
    }
    return 0;
}

// FUNCTION: 0x006D2B70
int ClientScriptCommand::GETANIMATIONEVENTTIME(int id, int nArgs)
{
    ECBase::ECString name;
    int frame = 0;
    if (g_VirtualMachine->StackPopString(&name) == 0)
    {
        return VMError::StackUnderflow;
    }
    if (g_VirtualMachine->StackPopInteger(&frame) == 0)
    {
        return VMError::StackUnderflow;
    }
    Animation::AnimationManager *mgr = Animation::AnimationManager::Get();
    float t = mgr->GetEventTime(name, frame);
    if (g_VirtualMachine->StackPushFloat(t) == 0)
    {
        return VMError::StackOverflow;
    }
    return 0;
}

// FUNCTION: 0x006D2C60
int ClientScriptCommand::INTTOSTRING(int id, int nArgs)
{
    long value;
    if (g_VirtualMachine->StackPopInteger((int *)&value) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString s(value, 0);
    if (g_VirtualMachine->StackPushString(&s) == 0)
    {
        return VMError::StackOverflow;
    }
    return 0;
}

// FUNCTION: 0x006D2D20
int ClientScriptCommand::PRINTTOCONSOLE(int id, int nArgs)
{
    ECBase::ECString text;
    ECBase::ECString other;
    if (g_VirtualMachine->StackPopString(&text) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// FUNCTION: 0x006D2DE0
int ClientScriptCommand::PROBE(int id, int nArgs)
{
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    float f;
    if (g_VirtualMachine->StackPopFloat(&f) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// FUNCTION: 0x006D2E90
int ClientScriptCommand::INTTOFLOAT(int commandId, int argumentCount)
{
    int v;
    int r = g_VirtualMachine->StackPopInteger(&v);
    if (r == 0)
        return VMError::StackUnderflow;
    float f = (float)v;
    r = g_VirtualMachine->StackPushFloat(f);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D2EE0
int ClientScriptCommand::FLOATTOINT(int commandId, int argumentCount)
{
    float f;
    int r = g_VirtualMachine->StackPopFloat(&f);
    if (r == 0)
        return VMError::StackUnderflow;
    int v = (int)f;
    r = g_VirtualMachine->StackPushInteger(v);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D2F30
int ClientScriptCommand::SUBSTRING(int id, int nArgs)
{
    ECBase::ECString source;
    ECBase::ECString result;
    if (g_VirtualMachine->StackPopString(&source) == 0)
        return VMError::StackUnderflow;
    int start;
    if (g_VirtualMachine->StackPopInteger(&start) == 0)
        return VMError::StackUnderflow;
    int length;
    if (g_VirtualMachine->StackPopInteger(&length) == 0)
        return VMError::StackUnderflow;
    result = source.CheckedSubstring(start, length);
    if (g_VirtualMachine->StackPushString(&result) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D3090
int ClientScriptCommand::GETWAITUNTILRESULT(int id, int nArgs)
{
    ECBase::ECString s;
    int r = g_VirtualMachine->StackPushInteger(waitUntilDone != 1);
    if (r == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D3130
int ClientScriptCommand::RANDOM(int id, int nArgs)
{
    int range;
    int result = 0;
    if (g_VirtualMachine->StackPopInteger(&range) == 0)
        return VMError::StackUnderflow;
    if (range != 0)
    {
        result = rand() % range;
        if (range < 0)
            result = -result;
    }
    return g_VirtualMachine->StackPushInteger(result) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D3190
int ClientScriptCommand::OBJECTTOSTRING(int id, int nArgs)
{
    ECBase::ECString s;
    void *obj;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString::Format(&s, L"%x", obj);
    if (g_VirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D3270
int ClientScriptCommand::FINDSUBSTRING(int id, int nArgs)
{
    ECBase::ECString haystack;
    ECBase::ECString needle;
    int pos;
    if (g_VirtualMachine->StackPopString(&haystack) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&needle) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&pos) == 0)
        return VMError::StackUnderflow;
    int found = haystack.find(needle, pos);
    if (g_VirtualMachine->StackPushInteger(found) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D33A0
int ClientScriptCommand::STRINGUPPERCASE(int id, int nArgs)
{
    ECBase::ECString src;
    ECBase::ECString dst;
    if (g_VirtualMachine->StackPopString(&src) == 0)
        return VMError::StackUnderflow;
    if (id == kStringUpperCase)
        ((ECBase::ECString *)&src)->ToUpperAscii(dst);
    else if (id == kStringLowerCase)
        ((ECBase::ECString *)&src)->ToLowerAscii(dst);
    if (g_VirtualMachine->StackPushString(&dst) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D34C0
int ClientScriptCommand::SENDTPMMESSAGE(int id, int nArgs)
{
    ECBase::ECString text;
    if (g_VirtualMachine->StackPopString(&text) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// FUNCTION: 0x006D3550
int ClientScriptCommand::STRINGTOFLOAT(int id, int nArgs)
{
    ECBase::ECString s;
    if (!g_VirtualMachine->StackPopString(&s))
        return VMError::StackUnderflow;
    float f = ((ECBase::ECString *)&s)->WideToFloat();
    if (g_VirtualMachine->StackPushFloat(f) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D3620
int ClientScriptCommand::COS(int commandId, int argumentCount)
{
    float v;
    int r = g_VirtualMachine->StackPopFloat(&v);
    if (r == 0)
        return VMError::StackUnderflow;
    float c = (float)cos((double)v);
    r = g_VirtualMachine->StackPushFloat(c);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D3680
int ClientScriptCommand::SIN(int commandId, int argumentCount)
{
    float buf[2];
    int r = g_VirtualMachine->StackPopFloat(&buf[0]);
    if (r == 0)
        return VMError::StackUnderflow;
    buf[1] = (float)sin((double)buf[0]);
    r = g_VirtualMachine->StackPushFloat(buf[1]);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D36E0
int ClientScriptCommand::TAN(int commandId, int nArgs)
{
    float v;
    if (g_VirtualMachine->StackPopFloat(&v) == 0)
        return VMError::StackUnderflow;
    float r = (float)tan((double)v);
    return g_VirtualMachine->StackPushFloat(r) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D3740
int ClientScriptCommand::ACOS(int commandId, int argumentCount)
{
    float res;
    float v;
    int r = g_VirtualMachine->StackPopFloat(&v);
    if (r == 0)
        return VMError::StackUnderflow;
    res = (float)acos((double)v);
    r = g_VirtualMachine->StackPushFloat(res);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D37A0
int ClientScriptCommand::ASIN(int commandId, int nArgs)
{
    float a;
    float b;
    int r = g_VirtualMachine->StackPopFloat(&a);
    if (r == 0)
        return VMError::StackUnderflow;
    b = (float)(a * 0.017453279346227646);
    b = (float)asin((double)b);
    r = g_VirtualMachine->StackPushFloat(b);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D3810
int ClientScriptCommand::ATAN(int commandId, int nArgs)
{
    float a;
    float b;
    int r = g_VirtualMachine->StackPopFloat(&a);
    if (r == 0)
        return VMError::StackUnderflow;
    b = (float)(a * 0.017453279346227646);
    b = (float)atan((double)b);
    r = g_VirtualMachine->StackPushFloat(b);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D3880
int ClientScriptCommand::GETHASACHIEVEMENTBYID(int id, int nArgs)
{
    unsigned char value = 0;
    ECBase::ECString s;
    int arg;
    if (g_VirtualMachine->StackPopInteger(&arg) == 0)
        return VMError::StackUnderflow;
    if (EclipseGame::Get() != 0)
    {
        if (EclipseGame::Get()->GetOnlineFeatures()->HasAchievementByIndex(arg) != 0)
            value = 1;
    }
    if (g_VirtualMachine->StackPushInteger(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D3970
void ClientAIMaster::AppendCommaText(const ECBase::ECString &text)
{
    scriptNames = (scriptNames + text) + L",";
}

#pragma inline_depth()

// From
// src/Scripting/0x006D3A00_CClientVirtualMachineCommands_CClientVirtualMachineCommands.cpp
// FUNCTION: 0x006D3A00
CClientVirtualMachineCommands::CClientVirtualMachineCommands()
{
    waitUntilTimeout = 30000;
    waitUntilDone = 0;
}

// From
// src/Scripting/0x006D3A20_CClientVirtualMachineCommands_CClientVirtualMachineCommands.cpp
// FUNCTION: 0x006D3A20
CClientVirtualMachineCommands::~CClientVirtualMachineCommands()
{
    if (commandTable != 0)
    {
        operator delete(commandTable);
        commandTable = 0;
    }
}

// From
// src/Scripting/0x006D3A50_CVirtualMachineCommands_GetGameDefinedStructureDisplayName.cpp
// FUNCTION: 0x006D3A50
ECBase::ECString CVirtualMachineCommands::GetGameDefinedStructureDisplayName(int type)
{
    int id = 0;
    if (type == 0)
    {
        id = 0xbcb;
    }
    else if (type == 1)
    {
        id = 0xbca;
    }
    else if (type == 2)
    {
        id = 0x10600;
    }
    else if (type == 3)
    {
        id = 0xbe8;
    }
    else if (type == 4)
    {
        id = type + 0x28;
    }
    else if (type == 5)
    {
        id = 0xbc8;
    }
    else if (type == 6)
    {
        id = 0xbc9;
    }
    else if (type == 7)
    {
        id = 0x1899;
    }
    ECBase::ECString tmp;
    GetText(g_tlkTable, id, &tmp);
    ECBase::ECString ret(tmp);
    return ret;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CVirtualMachineCommands::vf64()
{
}

// From src/Scripting/0x006D3B70_CClientVirtualMachineCommands_WaitFor.cpp
// the world timer, read inline from CClientExoApp +0xD4 (WaitFor reads it
// before its float argument)
static __forceinline EC::WorldTimer *GetWorldTimerOf(CClientExoApp *app)
{
    return app->worldTimer;
}

// FUNCTION: 0x006D3B70
int CClientVirtualMachineCommands::WaitFor(void *state, float seconds)
{
    int days = GetWorldTimerOf(g_clientExoApp)->SecondsToDays(seconds);
    int ms = GetWorldTimerOf(g_clientExoApp)->SecondsToDayMilliseconds(seconds);
    int caller = selfId;
    g_clientExoApp->clientAIMaster->AddEventDeltaTime(days, ms, caller, caller, 0x1c, state);
    return 1;
}

// From src/Scripting/0x006D3BD0_CClientVirtualMachineCommands_WaitUntil.cpp
// FUNCTION: 0x006D3BD0
int CClientVirtualMachineCommands::WaitUntil(void *state, int delay)
{
    int ms = GetWaitUntilDelay();
    int timeout = GetWaitUntilTimeout();
    if (delay >= timeout)
    {
        waitUntilDone = 1;
        return 1;
    }
    else
    {
        int caller = selfId;
        g_clientExoApp->clientAIMaster->AddEventDeltaTime(0, ms, caller, caller, 0x1c, state);
        waitUntilDone = 0;
        return 1;
    }
}

// From
// src/Scripting/0x006DB420_CClientVirtualMachineCommands_InitializeCommands.cpp

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CClientVirtualMachineCommands::DestroyGameDefinedStructure(int, void *)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CClientVirtualMachineCommands::ReportError(void *, int)
{
}

// the exe folds this trivial body with Stub::ReturnZero_4 (0x009BD510)
void *CClientVirtualMachineCommands::CreateGameDefinedStructure(int)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
int CClientVirtualMachineCommands::ConnectDebugger()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CClientVirtualMachineCommands::DisconnectDebugger()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CClientVirtualMachineCommands::vf64()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CClientVirtualMachineCommands::SendToDebugger(void *, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CClientVirtualMachineCommands::DescribeObject(unsigned int, int *, void **, void **)
{
}

// folded in the exe with Stub::GetDword_0x10 (0x0041F050)
int CClientVirtualMachineCommands::GetWaitUntilTimeout()
{
    return waitUntilTimeout;
}

// folded in the exe with Stub::GetDword_0x14 (0x0041F060)
int CClientVirtualMachineCommands::vf40()
{
    return waitUntilDone;
}

// folded in the exe with Stub::SetDword_0x10 (0x00423EE0)
void CClientVirtualMachineCommands::vf3C(int value)
{
    waitUntilTimeout = value;
}

// folded in the exe with CVirtualMachineCommands::GetGameDefinedStructureDisplayName (0x006D3A50)
ECBase::ECString CClientVirtualMachineCommands::GetGameDefinedStructureDisplayName(int type)
{
    int id = 0;
    if (type == 0)
    {
        id = 0xbcb;
    }
    else if (type == 1)
    {
        id = 0xbca;
    }
    else if (type == 2)
    {
        id = 0x10600;
    }
    else if (type == 3)
    {
        id = 0xbe8;
    }
    else if (type == 4)
    {
        id = type + 0x28;
    }
    else if (type == 5)
    {
        id = 0xbc8;
    }
    else if (type == 6)
    {
        id = 0xbc9;
    }
    else if (type == 7)
    {
        id = 0x1899;
    }
    ECBase::ECString tmp;
    GetText(g_tlkTable, id, &tmp);
    ECBase::ECString ret(tmp);
    return ret;
}
