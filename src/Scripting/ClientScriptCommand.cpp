// The original translation unit of the object 0x006D2790..0x006DBDA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ScriptingPCH.h"
#include "ClientScriptCommand.h"
#include "MapWithDescriptor.h"
#include <string>
#include <vector>
#include "CVirtualMachine.h"
#include "CVirtualMachineStack.h"
#include <windows.h>
#include "ECBase/ECString.h"
#include "Animation/AnimationManager.h"
#include <stdlib.h>
#include <math.h>
#include "EclipseGame.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "CCCreature.h"
#include "CCObject.h"
#include "GameMode.h"
#include "CRules.h"
#include "C2DASource.h"
#include "Equipment.h"
#include "SmartData/Attribute.h"
#include "CCPlaceable.h"
#include "CCParty.h"
#include "CGameObject.h"
#include <xmmintrin.h>
#include "CProjectileManager.h"
#include "CProjectile.h"
#include "CCItem.h"
#include "CClientVirtualMachineCommands.h"
#include "CCCreatureStats.h"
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
#include "AIMaster.h"
#include "CSCommandHandler.h"
#include "Command.h"
#include "CGameEffect.h"
#include "CDataArrays.h"
#include "CGameObjectArray.h"
#include "CreatureProperties.h"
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
#include "SEffectsHolder.h"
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
#include "ECResMan.h"
#include "Diagnostics.h"
#include "Multithreading/Thread.h"
#include "ECResMan/ResMan.h"
#include "GraphicsStructures/Font.h"
#include "Multithreading/ScopedLock.h"
#include "Resources.h"
#include "Console/TemplateConsoleFunc.h"
#include "ClientAIMaster.h"
#include "EngineServices.h"
#include "ECLog.h"
#include "CScriptEvent.h"
#include "EC/WorldTimer.h"
#include "Clock.h"
#include "CTlkTable.h"
#include "CItem.h"
#include "CommandParameterBlock.h"
#include "CooldownEntry.h"
#include "CooldownManager.h"
#include "CreatureAbilities.h"
#include "GUI/GUILoading.h"
#include "QuickslotEntry.h"
#include "SetFullScreenGUIMessage.h"
#include "SlotItemLocation.h"
#include "WorldMap.h"
#include "dao_vc8_intrin.h"
#include "Resource.h"
#include <stddef.h>
#include <list>
#include "ObjectTimer.h"
#include "CAIEvent.h"
#include "VfxManager.h"
#include "CVirtualMachineCommands.h"
#include "CVirtualMachineCmdImplementer.h"
#include "CResGFF.h"
#include <string.h>
#include "LocString.h"

// GETTIME calls the import thunk directly.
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

extern CRules *g_rules;

extern CClientExoApp *g_clientExoApp;

CVirtualMachine *g_VirtualMachine;

extern const bool DAT_00B59409;

extern const unsigned char DAT_00B593FC;

extern const unsigned char DAT_00B59400;

extern const float g_lineOfSightEyeHeight;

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

#pragma inline_depth(0)

extern CTlkTable *g_tlkTable;

extern const bool DAT_00AF1110;

static __forceinline void GetText(CTlkTable *table, int id, ECBase::ECString *out)
{
    table->tlkFlag = DAT_00AF1110;
    table->GetString(id, out, 0);
}

// Called out of line in the exe (dev/compiler_tips.md, "Template members called out of line").
template __declspec(noinline) void std::vector<unsigned int>::resize(size_type); // 0x0063D330

extern template std::list<Command *>::size_type std::list<Command *>::size() const;

// ScriptCommand.cpp owns the command pool allocation (0x00674A90).
extern template Command *ChunkPool<Command>::AcquireAndInit();

// From
// src/Scripting/0x006D2790_CClientVirtualMachineCommands_ExecuteCommand.cpp
// FUNCTION: 0x006D2790
int CClientVirtualMachineCommands::ExecuteCommand(int commandId, int parameterCount)
{
    if (commandId < static_cast<int>(CLIENT_COMMAND_COUNT) && commandTable[commandId] != 0)
    {
        Clock::Microseconds();
        return (this->*commandTable[commandId])(commandId, parameterCount);
    }
    return VMError::InvalidCommand;
}

// FUNCTION: 0x006D27D0 CClientVirtualMachineCommands::SaveGameDefinedStructure

int CClientVirtualMachineCommands::ReceiveFromDebugger(char **, int *)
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
void CClientVirtualMachineCommands::DescribeGameDefinedStructure(int a1, void *a2, int *out, ECBase::ECString **a4, ECBase::ECString **a5)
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
    Console::Console *console = Console::Console::Get();
    result = console->ExecuteCommand(popped, false);
    if (g_VirtualMachine->StackPushString(&result) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D2950
int ClientScriptCommand::UNEQUIPITEM(int commandId, int parameterCount)
{
    int obj;
    int r = g_VirtualMachine->StackPopObject(&obj);
    return r != 0 ? 0 : VMError::StackUnderflow;
}

// FUNCTION: 0x006D2980
int ClientScriptCommand::STRINGTOINT(int id, int nArgs)
{
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    int v = s.WideToLongSigned();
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
    int value;
    if (g_VirtualMachine->StackPopInteger(&value) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString s(static_cast<long>(value), 0);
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
    int obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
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
    if (id == CLIENT_COMMAND_STRINGUPPERCASE)
        src.ToUpperAscii(dst);
    else if (id == CLIENT_COMMAND_STRINGLOWERCASE)
        src.ToLowerAscii(dst);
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
    float f = s.WideToFloat();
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
        delete[] commandTable;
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

// FUNCTION: 0x006D3B70
int CClientVirtualMachineCommands::WaitFor(CVirtualMachineScript *state, float seconds)
{
    EC::WorldTimer *timer = g_clientExoApp->worldTimer;
    int days = timer->SecondsToDays(seconds);
    timer = g_clientExoApp->worldTimer;
    int ms = timer->SecondsToDayMilliseconds(seconds);
    int caller = selfId;
    g_clientExoApp->clientAIMaster->AddEventDeltaTime(days, ms, caller, caller, 0x1c, state);
    return 1;
}

// From src/Scripting/0x006D3BD0_CClientVirtualMachineCommands_WaitUntil.cpp
// FUNCTION: 0x006D3BD0
int CClientVirtualMachineCommands::WaitUntil(CVirtualMachineScript *state, int delay)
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
void CClientVirtualMachineCommands::ReportError(ECBase::ECString *, int)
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
void CClientVirtualMachineCommands::SendToDebugger(char *, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CClientVirtualMachineCommands::DescribeObject(unsigned int, int *, ECBase::ECString **, ECBase::ECString **)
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

#pragma inline_depth(0)
// FUNCTION: 0x006D3C30
int ClientScriptCommand::SHUTDOWN(int id, int nArgs)
{
    if (g_clientExoApp->GetModule() != 0)
    {
        CCModule *module = g_clientExoApp->GetModule();
        if (module->CurrentArea() != 0)
        {
            g_clientExoApp->ReturnToStartMenu(0);
        }
    }
    return 0;
}

#pragma inline_depth()

// FUNCTION: 0x006D3C70
int ClientScriptCommand::PERFORMWALKTO(int id, int nArgs)
{
    Math::Vector4f pos;
    float zero = 0.0f;
    pos.x = zero;
    pos.y = zero;
    pos.z = zero;
    if (g_VirtualMachine->StackPopVector(&pos.x) == 0)
        return VMError::StackUnderflow;
    if (g_clientExoApp->GetParty() != 0)
    {
        int cid;
        if (g_clientExoApp == 0)
            cid = -1;
        else
            cid = g_clientExoApp->GetControlledCreatureId();
        CCCreature *creature = g_clientExoApp->GetCreatureById(cid);
        if (creature != 0)
        {
            PlayerSteering *steer = creature->playerSteering;
            if (steer != 0)
                steer->MoveToPoint(&pos, -1);
        }
    }
    return 0;
}

// FUNCTION: 0x006D3D00
int ClientScriptCommand::VECTOR(int id, int nArgs)
{
    __declspec(align(16)) Vector3 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_VirtualMachine->StackPopFloat(&v.x) != 0)
    {
        if (g_VirtualMachine->StackPopFloat(&v.y) != 0)
        {
            if (g_VirtualMachine->StackPopFloat(&v.z) != 0)
                return g_VirtualMachine->StackPushVector(&v.x) != 0 ? 0 : VMError::StackOverflow;
        }
    }
    return VMError::StackUnderflow;
}

// FUNCTION: 0x006D3D80
int ClientScriptCommand::EQUIPITEM(int id, int nArgs)
{
    int creatureId;
    int itemId;
    int slot;
    if (g_VirtualMachine->StackPopObject(&creatureId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopObject(&itemId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&slot) == 0)
        return VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0)
    {
        CCItem *item = g_clientExoApp->GetItemById(itemId);
        if (item != 0)
            creature->Equip(item, slot, ScriptConst::INVALID_WEAPON_SET);
    }
    return 0;
}

// FUNCTION: 0x006D3E10
int ClientScriptCommand::GETISOBJECTVALID(int id, int nArgs)
{
    int obj;
    int found = 0;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_clientExoApp->GetGameObjectById(obj) != 0)
        found = 1;
    int r = g_VirtualMachine->StackPushInteger(found);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D3E70
int ClientScriptCommand::GETOBJECTBYTAG(int id, int nArgs)
{
    int value = -1;
    ECBase::ECString name;
    int tag;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&tag) == 0)
        return VMError::StackUnderflow;
    CCModule *module = g_clientExoApp->GetModule();
    if (module != 0)
        value = module->ForScript_GetObjectByTag(&name, tag);
    if (g_VirtualMachine->StackPushObject(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D3F60
int ClientScriptCommand::GETDISTANCEBETWEENOBJECTS(int id, int nArgs)
{
    float dist = -1.0f;
    int id1;
    if (g_VirtualMachine->StackPopObject(&id1) == 0)
        return VMError::StackUnderflow;
    int id2;
    if (g_VirtualMachine->StackPopObject(&id2) == 0)
        return VMError::StackUnderflow;
    CCObject *o1 = g_clientExoApp->GetObjectById(id1);
    CCObject *o2 = g_clientExoApp->GetObjectById(id2);
    if (o1 != 0 && o2 != 0)
    {
        Math::Vector4f diff;
        diff.v = _mm_sub_ps(o1->position.v, o2->position.v);
        dist = Vector3::Magnitude(diff);
    }
    return g_VirtualMachine->StackPushFloat(dist) ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D4030
int ClientScriptCommand::GETCURRENTANIMATION(int commandId, int argumentCount)
{
    int anim = 0;
    int obj = -1;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        anim = o->GetPlayingAnimation();
    int r = g_VirtualMachine->StackPushInteger(anim);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D40A0
int ClientScriptCommand::SETANIMATION(int id, int nArgs)
{
    int objId = -1;
    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return VMError::StackUnderflow;
    int anim;
    if (g_VirtualMachine->StackPopInteger(&anim) == 0)
        return VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0)
    {
        obj->Play(static_cast<unsigned short>(anim), 1.0f, -2.0f, 1);
    }
    return 0;
}

// FUNCTION: 0x006D4120
int ClientScriptCommand::PLAYFIREANDFORGETANIMATION(int id, int nArgs)
{
    int obj = -1;
    int anim;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&anim) == 0)
        return VMError::StackUnderflow;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        o->PlayOverlayAnimation(static_cast<unsigned short>(anim), 0, 5.0f);
    return 0;
}

// FUNCTION: 0x006D41A0
int ClientScriptCommand::PERFORMUSEOBJECT(int id, int nArgs)
{
    int a;
    int b;
    if (g_VirtualMachine->StackPopObject(&a) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopObject(&b) == 0)
        return VMError::StackUnderflow;
    if (g_clientExoApp->gameModeController != 0)
    {
        CCObject *obj = g_clientExoApp->GetObjectById(b);
        if (obj != 0)
        {
            Orders *orders = g_clientExoApp->gameModeController->orders;
            orders->UseObject(a, b, obj->GetAction(0));
        }
    }
    return 0;
}

// FUNCTION: 0x006D4230
int ClientScriptCommand::PRINTTOLOGWINDOW(int id, int nArgs)
{
    ECBase::ECString text;
    if (g_VirtualMachine->StackPopString(&text) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString logType;
    if (nArgs >= 2)
    {
        if (g_VirtualMachine->StackPopString(&logType) == 0)
            return VMError::StackUnderflow;
    }
    Messages::Send(&GUI::PrintToLogWindowMessage(text, logType, true), g_clientExoApp->GetGUISystem());
    return 0;
}

// FUNCTION: 0x006D4380
int ClientScriptCommand::EXIT(int commandId, int argumentCount)
{
    int local_8 = 0;
    int local_4 = 0;
    if (g_VirtualMachine->StackPopInteger(&local_8) == 0)
        return VMError::StackUnderflow;
    if (argumentCount > 1 && g_VirtualMachine->StackPopInteger(&local_4) == 0)
        return VMError::StackUnderflow;
    g_VirtualMachine->balancedRun = 0;
    if (local_8 != 0)
    {
        g_clientExoApp->ReturnToStartMenu(0);
        return 0;
    }
    GetEclipseGame()->RequestExit(local_4);
    GetEclipseGame()->Shutdown();
    return 0;
}

// FUNCTION: 0x006D4420
int ClientScriptCommand::PERFORMATTACK(int commandId, int argumentCount)
{
    int target;
    if (g_VirtualMachine->StackPopObject(&target) == 0)
        return VMError::StackUnderflow;
    GameModeController *gmc = g_clientExoApp->gameModeController;
    if (gmc != 0)
    {
        g_clientExoApp->GetParty();
        int id;
        if (g_clientExoApp == 0)
            id = -1;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        gmc->orders->Attack(id, target);
    }
    return 0;
}

// FUNCTION: 0x006D4480
int ClientScriptCommand::PERFORMABILITY(int commandId, int argumentCount)
{
    Math::Vector4f vec;
    vec.x = 0.0f;
    vec.y = 0.0f;
    vec.z = 0.0f;
    int id = 0;
    int creatureId = -1;
    int targetId = -1;
    if (g_VirtualMachine->StackPopObject(&creatureId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopObject(&targetId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopVector(&vec.x) == 0)
        return VMError::StackUnderflow;
    GameModeController *gmc = g_clientExoApp->gameModeController;
    if (gmc != 0)
    {
        if (gmc->GetGameMode() != 0)
        {
            g_clientExoApp->gameModeController->orders
                ->UseAbility(id, creatureId, -1, targetId, &vec);
        }
    }
    return 0;
}

// FUNCTION: 0x006D4560
int ClientScriptCommand::GETINTTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString name;
    int result = -1;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    SmartData::IAttribute *found = SmartData::TokenManager::Get()->Find(name, 0);
    if (found != 0)
    {
        result = found->GetText().WideToLongSigned();
    }
    if (g_VirtualMachine->StackPushInteger(result) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D4660
int ClientScriptCommand::GETFLOATTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString name;
    float value = -1.0f;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    SmartData::IAttribute *tok = SmartData::TokenManager::Get()->Find(name, 0);
    if (tok != 0)
    {
        value = tok->GetText().WideToFloat();
    }
    if (g_VirtualMachine->StackPushFloat(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D4770
int ClientScriptCommand::GETSTRINGTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString popped;
    ECBase::ECString result;
    if (g_VirtualMachine->StackPopString(&popped) == 0)
        return VMError::StackUnderflow;
    SmartData::IAttribute *tok = SmartData::TokenManager::Get()->Find(popped, 0);
    if (tok != 0)
        result = tok->GetText();
    if (g_VirtualMachine->StackPushString(&result) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D48B0
int ClientScriptCommand::SETFLOATTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString name;
    float value;
    int flag = 0;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    SmartData::IAttribute *token = SmartData::TokenManager::Get()->Find(name, 0);
    if (token != 0)
    {
        ECBase::ECString text;
        ECBase::ECString::Format(&text, L"%f", (double)value);
        token->SetFromText(&text);
        flag = 1;
    }
    int pushed = g_VirtualMachine->StackPushInteger(flag);
    if (pushed == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D49F0
int ClientScriptCommand::SETINTTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString name;
    int ok = 0;
    int value;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&value) == 0)
        return VMError::StackUnderflow;
    SmartData::IAttribute *token = SmartData::TokenManager::Get()->Find(name, 0);
    if (token != 0)
    {
        ECBase::ECString text;
        ECBase::ECString::Format(&text, L"%d", value);
        token->SetFromText(&text);
        ok = 1;
    }
    if (g_VirtualMachine->StackPushInteger(ok) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D4B30
int ClientScriptCommand::SETSTRINGTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString name;
    ECBase::ECString value;
    int found = 0;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&value) == 0)
        return VMError::StackUnderflow;
    SmartData::IAttribute *obj = SmartData::TokenManager::Get()->Find(name, 0);
    if (obj != 0)
    {
        obj->SetFromText(&value);
        found = 1;
    }
    if (g_VirtualMachine->StackPushInteger(found) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D4C70
int ClientScriptCommand::SENDDIALOGREPLY(int commandId, int argumentCount)
{
    int reply;
    int result = 0;
    if (g_VirtualMachine->StackPopInteger(&reply) == 0)
        return VMError::StackUnderflow;
    GameMode *mode = g_clientExoApp->gameModeController->currentModeObject;
    if (mode->modeNumber == ScriptConst::GM_DIALOG)
    {
        result = static_cast<GameModeDialog *>(mode)->TakeReply(reply);
    }
    int r = g_VirtualMachine->StackPushInteger(result);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D4CE0
int ClientScriptCommand::ISINDIALOG(int commandId, int argumentCount)
{
    int inDialog = 0;
    GameModeController *ctl = g_clientExoApp->gameModeController;
    if (ctl != 0)
    {
        GameMode *mode = ctl->currentModeObject;
        if (mode != 0 && mode->modeNumber == ScriptConst::GM_DIALOG)
            inDialog = 1;
    }
    int r = g_VirtualMachine->StackPushInteger(inDialog);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D4D20
int ClientScriptCommand::SETCOMBATSTATE(int commandId, int argumentCount)
{
    int obj;
    int state;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&state) == 0)
        return VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->SetCombatState(state == 1);
    return 0;
}

// FUNCTION: 0x006D4D90
int ClientScriptCommand::GETCOMBATSTATE(int commandId, int argumentCount)
{
    int value;
    int obj = -1;
    value = 0;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        value = c->combatData->combatState;
    int r = g_VirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D4E00
int ClientScriptCommand::GETAREANAME(int commandId, int argumentCount)
{
    ECBase::ECString result;
    CCObject *obj = g_clientExoApp->GetControlledCreature();
    if (obj != 0)
    {
        CCArea *area = obj->Area();
        if (area != 0)
        {
            ResRef ref;
            ref.CopyLowered(CResRef(area->ref68));
            char *text = ref.ToCString();
            result = text;
        }
        if (g_VirtualMachine->StackPushString(&result) == 0)
            return VMError::StackOverflow;
    }
    return 0;
}

// FUNCTION: 0x006D4F60
int ClientScriptCommand::VECTORTOSTRING(int commandId, int argumentCount)
{
    Math::Vector4f vec;
    vec.x = 0.0;
    vec.y = 0.0;
    vec.z = 0.0;
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopVector(&vec.x) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString::Format(&s, L"%f, %f, %f", vec.x, vec.y, vec.z);
    if (g_VirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D5060
int ClientScriptCommand::GETSTRINGLENGTH(int commandId, int argumentCount)
{
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPushInteger(s.size()) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D5120
int ClientScriptCommand::GET2DARESOURCE(int commandId, int argumentCount)
{
    ECBase::ECString name;
    CScriptEvent::ResourceName result;
    int tableId = -1;
    int rowId;
    if (!g_VirtualMachine->StackPopInteger(&tableId))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopString(&name))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopInteger(&rowId))
        return VMError::StackUnderflow;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(tableId);
    if (table)
    {
        unsigned int crc = name.Trim(L" \t").ToLowerAscii().Crc32();
        table->GetStringByRowId(rowId, crc, &result);
    }
    if (!g_VirtualMachine->StackPushResource(&result))
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D52F0
int ClientScriptCommand::GET2DASTRING(int commandId, int argumentCount)
{
    ECBase::ECString popped;
    ECBase::ECString result;
    int tableId;
    int rowId;
    tableId = -1;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&popped) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&rowId) == 0)
        return VMError::StackUnderflow;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(tableId);
    if (table != 0)
    {
        table->GetStringByRowId(rowId, popped.Trim(L" \t").ToLowerAscii().Crc32(), &result);
    }
    if (g_VirtualMachine->StackPushString(&result) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D54C0
int ClientScriptCommand::GET2DAINT(int commandId, int argumentCount)
{
    ECBase::ECString popped;
    int value = 0;
    int id = -1;
    int row;
    if (g_VirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&popped) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&row) == 0)
        return VMError::StackUnderflow;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(id);
    if (table != 0)
    {
        table->GetIntByRowId(
            row, popped.Trim(L" \t").ToLowerAscii().Crc32(), &value);
    }
    if (g_VirtualMachine->StackPushInteger(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D5650
int ClientScriptCommand::GET2DAFLOAT(int commandId, int argumentCount)
{
    ECBase::ECString popped;
    float value = 0.0f;
    int id = -1;
    int row;
    if (g_VirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&popped) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&row) == 0)
        return VMError::StackUnderflow;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(id);
    if (table != 0)
    {
        table->GetFloatByRowId(
            row, popped.Trim(L" \t").ToLowerAscii().Crc32(), &value);
    }
    if (g_VirtualMachine->StackPushFloat(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D57E0
int ClientScriptCommand::GET2DAROWS(int commandId, int argumentCount)
{
    int rows = 0;
    int tableId = -1;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return VMError::StackUnderflow;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(tableId);
    if (table != 0)
        rows = table->vf14();
    int r = g_VirtualMachine->StackPushInteger(rows);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D5850
int ClientScriptCommand::GET2DACOLUMNS(int commandId, int argumentCount)
{
    int columns = 0;
    int tableId = -1;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return VMError::StackUnderflow;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(tableId);
    if (table != 0)
        columns = table->GetColumnCount();
    int r = g_VirtualMachine->StackPushInteger(columns);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D58C0
int ClientScriptCommand::GETARRAYSIZE(int commandId, int argumentCount)
{
    int value = 0;
    ScriptStackValue local;
    if (g_VirtualMachine->StackPopValue(&local) == 0)
        return VMError::StackUnderflow;
    if ((local.tag == ScriptType::IntArray || local.tag == ScriptType::FloatArray ||
         local.tag == ScriptType::StringArray || local.tag == ScriptType::ObjectArray ||
         local.tag == ScriptType::EngineStructureArray || local.tag == ScriptType::EngineStructureArray + 1 ||
         local.tag == ScriptType::EngineStructureArray + 2 || local.tag == ScriptType::EngineStructureArray + 3 ||
         local.tag == ScriptType::EngineStructureArray + 4 || local.tag == ScriptType::EngineStructureArray + 5 ||
         local.tag == ScriptType::EngineStructureArray + 6 || local.tag == ScriptType::EngineStructureArray + 7 ||
         local.tag == ScriptType::EngineStructureArray + 8 || local.tag == ScriptType::EngineStructureArray + 9) &&
        local.value.p != 0)
    {
        value = local.value.array->Size();
    }
    if (g_VirtualMachine->StackPushInteger(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D59E0
int ClientScriptCommand::GETISVISIBLE(int commandId, int argumentCount)
{
    int obj;
    int visible = 0;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        visible = o->shownInRoom;
    int r = g_VirtualMachine->StackPushInteger(visible);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D5A40
int ClientScriptCommand::SQRT(int commandId, int argumentCount)
{
    float value;
    if (g_VirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float result;
    if (value > 0.0f)
        result = sqrt(value);
    else
        result = 0.0f;
    return g_VirtualMachine->StackPushFloat(result) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D5AB0
int ClientScriptCommand::GETROOMID(int commandId, int argumentCount)
{
    Math::Vector4f pos;
    int id;
    int value = -1;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    if (g_VirtualMachine->StackPopObject(&id) == 0)
        return VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        pos.v = obj->position.v;
        CCArea *area = g_clientExoApp->GetAreaById(id);
        if (area != 0)
            value = area->GetRoomIdAt(&pos);
    }
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D5B50
int ClientScriptCommand::GETROOMVISIBILITY(int commandId, int argumentCount)
{
    int roomId;
    int value = -1;
    if (g_VirtualMachine->StackPopInteger(&roomId) == 0)
        return VMError::StackUnderflow;
    unsigned int creatureId = g_clientExoApp->GetControlledCreatureId();
    CCArea *area = g_clientExoApp->GetAreaById(creatureId);
    if (area != 0)
    {
        CRoom *room = static_cast<CRoom *>(area->GetRoomById(roomId));
        if (room != 0)
            value = room->seenState;
    }
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D5BD0
int ClientScriptCommand::GETOBJECTTAG(int commandId, int argumentCount)
{
    int obj;
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCObject *p = g_clientExoApp->GetObjectById(obj);
    if (p != 0)
    {
        s = p->tagText;
    }
    if (g_VirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D5CB0
int ClientScriptCommand::GETTIME(int commandId, int argumentCount)
{
    DWORD t = 0;
    if (g_clientExoApp != 0 && g_clientExoApp->worldTimer != 0)
        t = GetTickCount();
    int r = g_VirtualMachine->StackPushInteger((int)t);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D5CF0
int ClientScriptCommand::GETISLEVELLOADED(int commandId, int argumentCount)
{
    int v = 0;
    if (g_clientExoApp != 0)
    {
        if (g_clientExoApp->GetModule() != 0)
        {
            v = g_clientExoApp->GetModule()->levelLoaded;
        }
    }
    int r = g_VirtualMachine->StackPushInteger(v);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D5D40
int ClientScriptCommand::GETACTIVEWEAPONSET(int commandId, int argumentCount)
{
    int weaponSet = 0;
    if (g_clientExoApp->gameModeController != 0)
    {
        g_clientExoApp->GetParty();
        int id;
        if (g_clientExoApp == 0)
            id = -1;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        CCCreature *c = (g_clientExoApp->GetCreatureById(id));
        if (c != 0)
        {
            Equipment *e = c->equipment.Get();
            weaponSet = e->GetActiveWeaponSet();
        }
    }
    int r = g_VirtualMachine->StackPushInteger(weaponSet);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D5DB0
int ClientScriptCommand::SWITCHWEAPONSET(int commandId, int argumentCount)
{
    int value;
    if (g_VirtualMachine->StackPopInteger(&value) == 0)
        return VMError::StackUnderflow;
    if (g_clientExoApp->gameModeController != 0)
    {
        g_clientExoApp->GetParty();
        int id;
        if (g_clientExoApp == 0)
            id = -1;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        CCCreature *c = g_clientExoApp->GetCreatureById(id);
        if (c != 0)
            c->ForScript_SwitchWeaponSet(value);
    }
    return 0;
}

// FUNCTION: 0x006D5E20
int ClientScriptCommand::PERFORMLOOTOBJECT(int commandId, int argumentCount)
{
    int obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_clientExoApp->gameModeController != 0)
    {
        g_clientExoApp->GetParty();
        unsigned int id;
        if (g_clientExoApp == 0)
            id = 0xffffffff;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        CCCreature *cr = g_clientExoApp->GetCreatureById(id);
        CCPlaceable *pl = g_clientExoApp->GetPlaceableById(obj);
        if (cr != 0 && pl != 0)
        {
            ItemLocation::MoveAllItems(pl->inventory.Get(), cr->inventory.Get());
        }
    }
    return 0;
}

// FUNCTION: 0x006D5ED0
int ClientScriptCommand::GUIPRINTHIERARCHY(int commandId, int argumentCount)
{
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
        gui->PrintMovieHierarchy(&s);
    return 0;
}

// FUNCTION: 0x006D5F90
int ClientScriptCommand::GUIFINDELEMENT(int commandId, int argumentCount)
{
    ECBase::ECString a;
    ECBase::ECString b;
    if (g_VirtualMachine->StackPopString(&a) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&b) == 0)
        return VMError::StackUnderflow;
    bool found = false;
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        found = gui->IsMovieOnStage(&a, &b);
    }
    if (g_VirtualMachine->StackPushInteger(found ? 1 : 0) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D60D0
int ClientScriptCommand::GUICALLFUNCTION(int commandId, int argumentCount)
{
    ECBase::ECString a;
    ECBase::ECString b;
    ECBase::ECString c;
    if (g_VirtualMachine->StackPopString(&a) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&b) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&c) == 0)
        return VMError::StackUnderflow;
    IGUISystem *gs = g_clientExoApp->guiSystem;
    if (gs != 0)
        gs->CallFunctionOnMovie(&a, &b, &c);
    return 0;
}

// FUNCTION: 0x006D6210
int ClientScriptCommand::GETLOCALSTRING(int commandId, int argumentCount)
{
    ECBase::ECString name;
    int ival = 0;
    float fval = 0.0f;
    int objectId;
    ECBase::ECString result("");
    if (!g_VirtualMachine->StackPopObject(&objectId))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopString(&name))
        return VMError::StackUnderflow;
    ScriptVariableTable *backend = 0;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objectId);
    if (obj != 0)
    {
        if (obj->objectType == 4)
        {
            CCArea *p = obj->AsArea();
            backend = &p->variableTable;
        }
        else if (obj->objectType == 3)
        {
            CCModule *p = obj->AsModule();
            backend = &p->variableTable;
        }
        else if (obj->AsObject() != 0)
        {
            CCObject *p = obj->AsObject();
            backend = &p->scriptVariables;
        }
    }
    if (commandId == CLIENT_COMMAND_GETLOCALINT)
    {
        if (backend != 0)
        {
            ScriptVariableKey key(g_VirtualMachine->GetDword_0x0(), &name, 1);
            ival = backend->ForScript_GetLocalInt(&key);
        }
        if (g_VirtualMachine->StackPushInteger(ival) == 0)
            return VMError::StackOverflow;
    }
    else if (commandId == CLIENT_COMMAND_GETLOCALFLOAT)
    {
        if (backend != 0)
        {
            ScriptVariableKey key(g_VirtualMachine->GetDword_0x0(), &name, 1);
            fval = backend->ForScript_GetLocalFloat(&key);
        }
        if (g_VirtualMachine->StackPushFloat(fval) == 0)
            return VMError::StackOverflow;
    }
    else
    {
        if (backend != 0)
        {
            ScriptVariableKey key(g_VirtualMachine->GetDword_0x0(), &name, 1);
            result = backend->ForScript_GetLocalString(&key);
        }
        if (g_VirtualMachine->StackPushString(&result) == 0)
            return VMError::StackOverflow;
    }
    return 0;
}

// FUNCTION: 0x006D6500
int ClientScriptCommand::SETLOCALSTRING(int commandId, int argumentCount)
{
    ECBase::ECString name;
    float f = 0.0f;
    int intVal = 0;
    int objId;
    ECBase::ECString value("");

    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    if (commandId == CLIENT_COMMAND_SETLOCALINT)
    {
        if (g_VirtualMachine->StackPopInteger(&intVal) == 0)
            return VMError::StackUnderflow;
    }
    else if (commandId == CLIENT_COMMAND_SETLOCALFLOAT)
    {
        if (g_VirtualMachine->StackPopFloat(&f) == 0)
            return VMError::StackUnderflow;
    }
    else
    {
        if (g_VirtualMachine->StackPopString(&value) == 0)
            return VMError::StackUnderflow;
    }

    ScriptVariableTable *backend = 0;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        if (obj->objectType == 4)
        {
            CCArea *target = obj->AsArea();
            backend = &target->variableTable;
        }
        else if (obj->objectType == 3)
        {
            CCModule *target = obj->AsModule();
            backend = &target->variableTable;
        }
        else if (obj->AsObject() != 0)
        {
            CCObject *target = obj->AsObject();
            backend = &target->scriptVariables;
        }
    }

    if (commandId == CLIENT_COMMAND_SETLOCALINT)
    {
        if (backend != 0)
        {
            ScriptVariableKey key(g_VirtualMachine->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalInt(&key, intVal, 1, true);
        }
    }
    else if (commandId == CLIENT_COMMAND_SETLOCALFLOAT)
    {
        if (backend != 0)
        {
            ScriptVariableKey key(g_VirtualMachine->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalFloat(&key, f, 1, true);
        }
    }
    else if (backend != 0)
    {
        ScriptVariableKey key(g_VirtualMachine->GetDword_0x0(), &name, 1);
        backend->ForScript_SetLocalString(&key, &value, 1, true);
    }
    return 0;
}

// FUNCTION: 0x006D67A0
int ClientScriptCommand::SETOBJECTACTIVE(int id, int nArgs)
{
    int objectId;
    if (!g_VirtualMachine->StackPopObject(&objectId))
        return VMError::StackUnderflow;
    int active = 0;
    if (nArgs >= 2 && !g_VirtualMachine->StackPopInteger(&active))
        return VMError::StackUnderflow;
    int animation = 0;
    if (nArgs >= 3 && !g_VirtualMachine->StackPopInteger(&animation))
        return VMError::StackUnderflow;
    int effect = 0;
    if (nArgs >= 4 && !g_VirtualMachine->StackPopInteger(&effect))
        return VMError::StackUnderflow;
    CCObject *object = g_clientExoApp->GetObjectById(objectId);
    if (object)
    {
        bool isActive = active != 0;
        SEffectsHolder *holder = static_cast<SEffectsHolder *>(object);
        int priority = holder->GetTopEffectAnimationPriority();
        if (isActive)
        {
            object->SetActive(1);
            if (animation && priority <= 0)
            {
                object->Play(animation, 1.0f, -1.0f, 1);
                AIMaster *ai = g_clientExoApp->aiMaster;
                Command *command = ai->commandHandler->NewCommand();
                int length = object->AnimationLength(animation);
                int delay = length - object->BlendLength(length, -2.0f);
                CDataArrays *data = new CDataArrays;
                data->SetInteger(0, delay);
                command->SetType(ScriptConst::COMMAND_TYPE_WAIT);
                command->data = data;
                command->isStatic = 1;
                object->AddCommand(command, 1, -1);
            }
        }
        else
        {
            if (animation && priority <= 0)
            {
                AIMaster *ai = g_clientExoApp->aiMaster;
                Command *command = ai->commandHandler->NewCommand();
                CDataArrays *data = new CDataArrays;
                data->SetInteger(0, animation);
                command->SetType(ScriptConst::COMMAND_TYPE_PLAY_ANIMATION);
                command->data = data;
                command->isStatic = 1;
                object->AddCommand(command, 1, -1);
                object->deactivationPending = 1;
                object->SetObjectInteractive(0);
            }
            else
                object->SetActive(0);
        }
        if (effect && animation && priority <= 0)
        {
            CGameEffect *e = new CGameEffect(4);
            if (e)
            {
                int length = 0;
                int type;
                if (animation)
                {
                    length = object->AnimationLength(animation);
                    type = ScriptConst::EFFECT_DURATION_TYPE_TEMPORARY;
                }
                else
                    type = ScriptConst::EFFECT_DURATION_TYPE_INSTANT;
                e->durationType = type;
                e->SetInteger(0, effect);
                e->duration = length;
                CGameEffect::SetCreatorFromObjectId(e, objectId);
                holder->AddEffect(e);
            }
        }
    }
    return 0;
}

// FUNCTION: 0x006D6AB0
int ClientScriptCommand::CLEARPERCEPTIONLIST(int commandId, int argumentCount)
{
    int obj;
    int r = g_VirtualMachine->StackPopObject(&obj);
    if (r == 0)
        return VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_ClearPerceptionList();
    return 0;
}

// FUNCTION: 0x006D6AF0
int ClientScriptCommand::GETM2DASTRING(int commandId, int argumentCount)
{
    int tableId = -1;
    ECBase::ECString name;
    ECBase::ECString value;
    ECBase::ECString resource;
    float fval = 0.0f;
    int row = 0;
    int ival = 0;
    ECBase::ECString tableName;
    if (!g_VirtualMachine->StackPopInteger(&tableId))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopString(&name))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopInteger(&row))
        return VMError::StackUnderflow;
    if (argumentCount > 3 && !g_VirtualMachine->StackPopString(&tableName))
        return VMError::StackUnderflow;
    C2DASource *src = 0;
    if (g_rules)
    {
        if (tableId != -1)
        {
            GdaStore *store = g_rules->gdaStore;
            src = store->FindTable(tableId);
        }
        else
        {
            GdaStore *store = g_rules->gdaStore;
            src = store->FindTableByName(&tableName);
        }
    }
    switch (commandId)
    {
    case CLIENT_COMMAND_GETM2DASTRING:
        if (src)
            src->GetStringByRowId(row, name.Trim(L" \t").ToLowerAscii().Crc32(), &value);
        if (!g_VirtualMachine->StackPushString(&value))
            return VMError::StackOverflow;
        break;
    case CLIENT_COMMAND_GETM2DARESOURCE:
        if (src)
        {
            unsigned crc = name.Trim(L" \t").ToLowerAscii().Crc32();
            src->GetStringByRowId(row, crc, &resource);
        }
        if (!g_VirtualMachine->StackPushResource(&resource))
            return VMError::StackOverflow;
        break;
    case CLIENT_COMMAND_GETM2DAINT:
        if (src)
            src->GetIntByRowId(row, name.Trim(L" \t").ToLowerAscii().Crc32(), &ival);
        if (!g_VirtualMachine->StackPushInteger(ival))
            return VMError::StackOverflow;
        break;
    case CLIENT_COMMAND_GETM2DAFLOAT:
        if (src)
            src->GetFloatByRowId(row, name.Trim(L" \t").ToLowerAscii().Crc32(), &fval);
        if (!g_VirtualMachine->StackPushFloat(fval))
            return VMError::StackOverflow;
        break;
    }
    return 0;
}

// FUNCTION: 0x006D6FD0
int ClientScriptCommand::GETM2DAROWS(int commandId, int argumentCount)
{
    int tableId = -1;
    int value = 0;
    ECBase::ECString name;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return VMError::StackUnderflow;
    if (argumentCount > 1)
    {
        if (g_VirtualMachine->StackPopString(&name) == 0)
            return VMError::StackUnderflow;
    }
    C2DASource *table;
    if (tableId != -1)
        table = g_rules->gdaStore->FindTable(tableId);
    else
    {
        CRules *rules = g_rules;
        GdaStore *store = rules->gdaStore;
        table = store->FindTableByName(&name);
    }
    if (table != 0)
        value = table->vf14();
    if (g_VirtualMachine->StackPushInteger(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D70E0
int ClientScriptCommand::GETM2DACOLUMNS(int commandId, int argumentCount)
{
    int tableId = -1;
    int count = 0;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return VMError::StackUnderflow;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable((unsigned int)tableId);
    if (table != 0)
        count = table->GetColumnCount();
    int r = g_VirtualMachine->StackPushInteger(count);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D7150
int ClientScriptCommand::GETPOSITION(int commandId, int argumentCount)
{
    int id;
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_VirtualMachine->StackPopObject(&id) == 0)
        return VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0)
    {
        if (obj->AsObject() != 0)
        {
            CCObject *o = obj->AsObject();
            if (o != 0)
            {
                if (o->AsObject() != 0)
                {
                    if (commandId != CLIENT_COMMAND_GETPOSITION)
                    {
                        if (commandId == CLIENT_COMMAND_GETORIENTATION)
                            v.v = o->orientation.v;
                    }
                    else
                        v.v = o->position.v;
                }
            }
        }
    }
    return g_VirtualMachine->StackPushVector(&v.x) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D7210
int ClientScriptCommand::SETORIENTATION(int commandId, int argumentCount)
{
    int obj;
    Math::Vector4f v;
    Math::Vector4f tmp;
    Math::Vector4f outPos;
    int reachable = 1;
    outPos.x = 0.0f;
    outPos.y = 0.0f;
    outPos.z = 0.0f;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopVector(&v.x) == 0)
        return VMError::StackUnderflow;
    if (commandId == CLIENT_COMMAND_SETPOSITION)
    {
        if (g_VirtualMachine->StackPopInteger(&reachable) == 0)
            return VMError::StackUnderflow;
    }
    CGameObject *o = g_clientExoApp->GetGameObjectById(obj);
    if (o != 0)
    {
        if (o->AsObject() != 0)
        {
            CCObject *p = o->AsObject();
            if (p != 0)
            {
                if (p->AsObject() != 0)
                {
                    switch (commandId)
                    {
                    case CLIENT_COMMAND_SETORIENTATION:
                        v.v = Vector3::Normalized(&tmp, &v)->v;
                        p->SetOrientation(&v);
                        break;
                    case CLIENT_COMMAND_SETPOSITION:
                        if (reachable == 0 || p->objectType != 6)
                        {
                            p->SetPosition(&v, false);
                            return 0;
                        }
                        {
                            CCCreature *c = p->GetCreature();
                            CCArea *area = p->Area();
                            if (area != 0 && c != 0)
                            {
                                float minRadius = 0.0f;
                                int ok = area->GetSafeLocation(&v, 5.0f, c->Movement(), 1, &outPos, true, 0, minRadius);
                                if (ok == 1)
                                {
                                    c->SetPosition(&outPos, false);
                                    return 0;
                                }
                            }
                        }
                        break;
                    }
                }
            }
        }
    }
    return 0;
}

// FUNCTION: 0x006D73C0
int ClientScriptCommand::GETCURRENTSCRIPTNAME(int commandId, int argumentCount)
{
    CVirtualMachine *vm = g_VirtualMachine;
    ECBase::ECString *n = &vm->scripts[vm->nestingLevel].name;
    int r = vm->StackPushString(n);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D73F0
int ClientScriptCommand::GETRESREF(int, int)
{
    ECBase::ECString result;
    int objId;
    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        if (obj->AsObject() != 0)
        {
            result = obj->AsObject()->wsA;
        }
        else
        {
            if (obj->objectType == 4)
            {
                result = obj->AsArea()->GetResRef().GetBuffer();
            }
            else if (obj->objectType == 3)
            {
                result = obj->AsModule()->GetResRef().GetBuffer();
            }
        }
    }
    if (g_VirtualMachine->StackPushString(&result) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D75B0
int ClientScriptCommand::GETATTACKTARGET(int commandId, int argumentCount)
{
    int id = 0xffffffff;
    int value = -1;
    if (g_VirtualMachine->StackPopObject(&id) == 0)
        return VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        if (commandId == CLIENT_COMMAND_GETAREA)
            value = obj->areaId;
        CCCreature *cd = obj->GetCreature();
        if (cd != 0 && commandId == CLIENT_COMMAND_GETATTACKTARGET && cd->combatData != 0)
            value = cd->combatData->attackTargetId;
    }
    return g_VirtualMachine->StackPushObject(value) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D7640
int ClientScriptCommand::RANDOMFLOAT(int commandId, int argumentCount)
{
    static unsigned int s_randomSeed;
    s_randomSeed = s_randomSeed * 0x343fd + 0x269ec3;
    int r = (int)((s_randomSeed >> 0x10) & 0x7fff);
    float f = (float)((double)r * 3.0518509447574615e-05);
    int ok = g_VirtualMachine->StackPushFloat(f);
    return ok != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D76A0
int ClientScriptCommand::ISSTRINGEMPTY(int commandId, int argumentCount)
{
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    CVirtualMachine *vm = g_VirtualMachine;
    int empty = s.size() == 0;
    if (vm->StackPushInteger(empty) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D7760
int ClientScriptCommand::GETOBJECTACTIVE(int commandId, int argumentCount)
{
    int skip;
    int objectId;
    int value;
    if (g_VirtualMachine->StackPopObject(&objectId) == 0)
        return VMError::StackUnderflow;
    skip = -1;
    if (argumentCount > 1)
    {
        if (g_VirtualMachine->StackPopInteger(&skip) == 0)
            return VMError::StackUnderflow;
    }
    value = 0;
    CCObject *obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0)
    {
        bool handled = true;
        switch (commandId)
        {
        case CLIENT_COMMAND_GETOBJECTACTIVE:
            value = (unsigned char)obj->IsActive() != 0;
            break;
        case CLIENT_COMMAND_GETOBJECTINTERACTIVE:
            value = obj->interactive != 0;
            break;
        default:
            handled = false;
            break;
        }
        if (!handled)
        {
            CCCreature *c = obj->GetCreature();
            if (c != 0)
            {
                if (commandId != CLIENT_COMMAND_GETWEAPONSTYLE)
                {
                    if (commandId == CLIENT_COMMAND_GETSTEALTHENABLED)
                        value = c->stealthMode;
                }
                else
                    value = c->GetWeaponStyle();
            }
        }
    }
    if (g_VirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return VMError::StackOverflow;
}

// FUNCTION: 0x006D7840
int ClientScriptCommand::SETSTEALTHENABLED(int commandId, int argumentCount)
{
    int value = 0;
    int id;
    if (g_VirtualMachine->StackPopObject(&id) == 0)
        return VMError::StackUnderflow;
    if (argumentCount > 1)
    {
        if (g_VirtualMachine->StackPopInteger(&value) == 0)
            return VMError::StackUnderflow;
    }
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        CCCreature *c = obj->GetCreature();
        if (c != 0 && commandId == CLIENT_COMMAND_SETSTEALTHENABLED)
            c->SetStealthEnabled(value);
    }
    return 0;
}

// FUNCTION: 0x006D78C0
int ClientScriptCommand::SETPLACEABLESTATE(int commandId, int argumentCount)
{
    int obj;
    int state;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&state) == 0)
        return VMError::StackUnderflow;
    CCPlaceable *p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        p->ForScript_SetPlaceableState(state, 0);
    return 0;
}

// FUNCTION: 0x006D7920
int ClientScriptCommand::GETPLACEABLESTATE(int commandId, int argumentCount)
{
    int obj;
    int result = -1;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCPlaceable *p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        result = p->state;
    return g_VirtualMachine->StackPushInteger(result) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D7980
int ClientScriptCommand::GETEFFECTID(int commandId, int argumentCount)
{
    void *structure;
    if (g_VirtualMachine->StackPopEngineStructure(ScriptType::Effect - ScriptType::EngineStructure, &structure) == 0)
        return VMError::StackUnderflow;
    CGameEffect *effect = static_cast<CGameEffect *>(structure);
    int effectId = -1;
    if (effect != 0)
        effectId = effect->id;
    if (g_VirtualMachine->StackPushInteger(effectId) == 0)
        return VMError::StackOverflow;
    delete static_cast<CGameEffect *>(structure);
    return 0;
}

// FUNCTION: 0x006D79E0
int ClientScriptCommand::ISEFFECTVALID(int commandId, int argumentCount)
{
    void *structure = 0;
    if (g_VirtualMachine->StackPopEngineStructure(ScriptType::Effect - ScriptType::EngineStructure, &structure) == 0)
        return VMError::StackUnderflow;
    CGameEffect *effect = static_cast<CGameEffect *>(structure);
    int result = 1;
    if (effect == 0 || effect->effectType == ScriptConst::EFFECT_TYPE_INVALID || effect->invalid == 1)
        result = 0;
    if (g_VirtualMachine->StackPushInteger(result) == 0)
        return VMError::StackOverflow;
    delete static_cast<CGameEffect *>(structure);
    return 0;
}

// FUNCTION: 0x006D7A50
int ClientScriptCommand::GETCREATUREGORELEVEL(int commandId, int argumentCount)
{
    int objId;
    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return VMError::StackUnderflow;
    float level = 0.0f;
    CCCreature *c = g_clientExoApp->GetCreatureById(objId);
    if (c != 0 && c->appearance != 0)
        level = c->appearance->ForScript_GetCreatureGoreLevel();
    return g_VirtualMachine->StackPushFloat(level) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D7AD0
int ClientScriptCommand::GETHERO(int commandId, int argumentCount)
{
    int hero = -1;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        hero = party->GetHero();
    }
    int r = g_VirtualMachine->StackPushObject(hero);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D7B10
int ClientScriptCommand::ENGINE_SETIMMORTAL(int commandId, int argumentCount)
{
    int obj;
    int val;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&val) == 0)
        return VMError::StackUnderflow;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
    {
        IsLogSuppressed();
        o->ForScript_Engine_SetImmortal(val);
    }
    return 0;
}

// FUNCTION: 0x006D7B80
int ClientScriptCommand::GETPLACEABLETREASURERANK(int commandId, int argumentCount)
{
    int value = 0;
    int obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCPlaceable *p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        value = p->treasureRank;
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D7BE0
int ClientScriptCommand::GETOBJECTVISIBILITY(int commandId, int argumentCount)
{
    int obj;
    int visible = 0;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        visible = o->GetShownInRoom();
    int r = g_VirtualMachine->StackPushInteger(visible);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D7C50
int ClientScriptCommand::GETVISUALEFFECTID(int commandId, int argumentCount)
{
    void *structure = 0;
    int effectId = 0;
    if (g_VirtualMachine->StackPopEngineStructure(ScriptType::Effect - ScriptType::EngineStructure, &structure) == 0)
        return VMError::StackUnderflow;
    CGameEffect *effect = static_cast<CGameEffect *>(structure);
    if (effect != 0 && effect->effectType == 4)
        effectId = effect->GetInteger(0);
    int r = g_VirtualMachine->StackPushInteger(effectId);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D7CB0
int ClientScriptCommand::SETTACTICENTRY(int commandId, int argumentCount)
{
    int idx;
    int obj;
    int b;
    int c;
    int d;
    int e;
    int f;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&idx) == 0)
        return VMError::StackUnderflow;
    idx = idx - 1;
    if (g_VirtualMachine->StackPopInteger(&b) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&c) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&d) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&e) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&f) == 0)
        return VMError::StackUnderflow;
    PartyTacticEntry *p = PartyTactics::EntryOf(obj, idx);
    if (p != 0)
    {
        p->enabled.Set(b != 0);

        p->target.Set(c);
        p->condition.Set(d);
        p->command.Set(e);
        p->commandParam.Set(f);
    }
    return 0;
}

// FUNCTION: 0x006D7DE0
int ClientScriptCommand::SETPRIMARYCONTROLLED(int commandId, int argumentCount)
{
    int obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById(obj);
        creature->ForScript_SetControllable(true);
        if (creature != 0 && creature->controllable)
        {
            int click = creature->IsDead();
            if (click == 0)
                party->SetSelection((unsigned int)obj, (unsigned char)click, 1);
        }
    }
    return 0;
}

// FUNCTION: 0x006D7E60
int ClientScriptCommand::GETCREATUREBODYBAG(int commandId, int argumentCount)
{
    int obj;
    unsigned int id = 0xffffffff;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        id = c->bodyBagId;
    int r = g_VirtualMachine->StackPushObject((int)id);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D7EC0
int ClientScriptCommand::GETOBJECTTYPE(int commandId, int argumentCount)
{
    int obj = -1;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    int result = ScriptConst::OBJECT_TYPE_INVALID;
    CGameObject *p = g_clientExoApp->GetGameObjectById(obj);
    if (p != 0)
    {
        unsigned char sh = p->objectType;
        result = 1 << (sh - 1);
    }
    return g_VirtualMachine->StackPushInteger(result) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D7F30
int ClientScriptCommand::GETPLACEABLEBASETYPE(int commandId, int argumentCount)
{
    int obj;
    unsigned int result = ScriptConst::PLACEABLE_TYPE_INVALID;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCPlaceable *p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        result = p->baseType;
    return g_VirtualMachine->StackPushInteger(result) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D7F90
int ClientScriptCommand::GETBASEITEMTYPE(int commandId, int argumentCount)
{
    int itemId = 0xffffffff;
    unsigned int value = 0;
    if (g_VirtualMachine->StackPopObject(&itemId) == 0)
        return VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(itemId);
    if (item != 0)
        value = item->baseItemRow;
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D8000
int ClientScriptCommand::GETCREATURETREASURECATEGORY(int commandId, int argumentCount)
{
    int obj;
    int value = 0;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0)
        value = creature->treasureCategory;
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D8060
int ClientScriptCommand::GETPLACEABLETREASURECATEGORY(int commandId, int argumentCount)
{
    int value = 0;
    int obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCPlaceable *placeable = g_clientExoApp->GetPlaceableById(obj);
    if (placeable != 0)
        value = placeable->treasureCategory;
    int r = g_VirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D80C0
int ClientScriptCommand::GETCREATURERACIALTYPE(int commandId, int argumentCount)
{
    int obj;
    int racial = -1;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CGameObject *go = g_clientExoApp->GetGameObjectById(obj);
    if (go != 0)
    {
        CCCreature *c = go->GetCreature();
        if (c != 0)
            racial = c->GetRacialType();
    }
    int pushed = g_VirtualMachine->StackPushInteger(racial);
    return pushed != 0 ? 0 : VMError::StackOverflow;
}

namespace Console
{
// FUNCTION: 0x006D8130
const wchar_t *__cdecl Command_RunScript(const wchar_t *commandLine)
{
    if (g_clientExoApp == 0 || g_clientExoApp->player == 0)
        return L"FAILURE";
    if (g_clientExoApp->GetModule() == 0)
        return L"FAILURE";
    if (g_clientExoApp->GetModule()->AsModule() == 0)
        return L"FAILURE";
    if (&g_clientExoApp->GetModule()->AsModule()->variableTable == 0)
        return L"FAILURE";
    {
        ECBase::ECString cmd(commandLine);
        ECBase::ECString script;
        unsigned firstSeparator = cmd.find_first_of(L" \t\n", 0);
        if (firstSeparator != ECBase::ECString::npos)
        {
            script = cmd.CheckedSubstring(0, firstSeparator);
        }
        else
        {
            script = cmd;
        }
        if (!ECResMan::Manager()->HasResource(script + L".ncs"))
        {
            return L"Failure: No such script";
        }
        ECBase::ECString args;
        ECBase::ECString spare;
        unsigned pos = cmd.find_first_of(L" \t\n", firstSeparator);
        if (pos != ECBase::ECString::npos)
        {
            script = cmd.CheckedSubstring(0, pos);
        }
        else
        {
            pos = 0;
            script = cmd;
        }
        unsigned argumentStart;
        if (pos < cmd.size() && (argumentStart = cmd.find_first_not_of(L" \t\n", pos)) != ECBase::ECString::npos)
        {
            args = cmd.CheckedSubstring(argumentStart, cmd.size() - argumentStart);
        }
        else
        {
            args.Assign(L"");
        }
        unsigned objectId = g_clientExoApp->player->controlledId;
        CCModule *module = g_clientExoApp->GetModule()->AsModule();
        ScriptVariableTable *variables = &module->variableTable;
        if (variables != 0)
        {
            ScriptVariableKey key;
            key.mode = 0xf;
            variables->ForScript_SetLocalString(&key, &args, 0, true);
        }
        g_pVirtualMachine->RunScript(&script, objectId, objectId != 0xffffffff, -1);
        return L"Success";
    }
}

} // namespace Console

// From src/Scripting/0x006D84B0_CClientVirtualMachineCommands_ReportMessage.cpp
// FUNCTION: 0x006D84B0
void CClientVirtualMachineCommands::ReportMessage(ECBase::ECString *text)
{
    if (text->size() != 0)
    {
        g_clientExoApp->clientAIMaster->AppendCommaText(*text);
    }
}

// FUNCTION: 0x006D84E0
int ClientScriptCommand::ISCAMPAIGNLOADED(int commandId, int argumentCount)
{
    int result = 0;
    if (g_clientExoApp->GetModule() != 0)
    {
        if (g_clientExoApp->GetModule()->CurrentArea() != 0)
        {
            CCParty *party = g_clientExoApp->GetParty();
            if (!party->activePartyIds.empty())
                result = 1;
        }
    }
    int ok = g_VirtualMachine->StackPushInteger(result);
    return ok != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D8560
int ClientScriptCommand::GETITEMINEQUIPSLOT(int, int)
{
    int type;
    int objId;
    int defaultSlot = ScriptConst::INVALID_WEAPON_SET;
    int slot = defaultSlot;
    CGameObject *gameObj = 0;
    int result = defaultSlot;
    if (!g_VirtualMachine->StackPopInteger(&type))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopObject(&objId))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopInteger(&slot))
        return VMError::StackUnderflow;
    if ((unsigned)type > ScriptConst::INVENTORY_SLOT_DOG_COLLAR)
        goto end;
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    bool ok = objects->GetGameObject(objId, &gameObj);
    if (ok != DAT_00B59409)
        goto end;
    {
        CCCreature *body = gameObj->GetCreature();
        if (!body)
            goto end;
        SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> *attr = &body->equipment;
        if (!attr->Get())
            goto end;
        if (slot >= attr->Get()->GetSetCount() || slot < 0)
            goto end;
        CCItem *item = 0;
        int slotAndSet[2];
        if (type == ScriptConst::INVENTORY_SLOT_MAIN)
        {
            slotAndSet[0] = ScriptConst::INVENTORY_SLOT_BITE;
            slotAndSet[1] = defaultSlot;
            ItemLocationKey key(slotAndSet);
            item = attr->Get()->GetItemAt(key);
        }
        if (!item)
        {
            slotAndSet[0] = type;
            slotAndSet[1] = slot;
            ItemLocationKey key(slotAndSet);
            item = attr->Get()->GetItemAt(key);
            if (!item)
                goto end;
        }
        if (item->defaultAmmo.Get())
            goto end;
        result = (int)item->CGameObject_data.Get();
    }
end:
    return g_VirtualMachine->StackPushObject(result) ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D86F0
int ClientScriptCommand::GETSELECTEDCHARACTER(int commandId, int argumentCount)
{
    unsigned value = 0xffffffff;
    int index;
    if (g_VirtualMachine->StackPopInteger(&index) == 0)
        return VMError::StackUnderflow;
    if (g_clientExoApp->GetParty() != 0)
    {
        CCParty *party = g_clientExoApp->GetParty();
        value = party->selectedIds[index];
    }
    int r = g_VirtualMachine->StackPushObject(value);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D8780
int ClientScriptCommand::GETCONTROLLEDCHARACER(int commandId, int argumentCount)
{
    unsigned value = 0xffffffff;
    int index;
    if (g_VirtualMachine->StackPopInteger(&index) == 0)
        return VMError::StackUnderflow;
    if (g_clientExoApp->GetParty() != 0)
    {
        CCParty *party = g_clientExoApp->GetParty();
        value = party->activePartyIds[index];
    }
    int r = g_VirtualMachine->StackPushObject(value);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D8810
int ClientScriptCommand::PERFORMDIALOG(int commandId, int argumentCount)
{
    int obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString text;
    if (g_VirtualMachine->StackPopString(&text) == 0)
        return VMError::StackUnderflow;
    GameModeController *gmc = g_clientExoApp->gameModeController;
    if (gmc != 0 && gmc->currentModeObject != 0)
    {
        CCCreature *creature = GetControlledCreature();
        if (creature != 0)
        {
            int v = (int)creature->CGameObject_data.Get();
            Orders *o = gmc->orders;
            o->Talk(v, (int)obj, &text);
        }
    }
    return 0;
}

// FUNCTION: 0x006D8900
int ClientScriptCommand::GETISDEAD(int commandId, int argumentCount)
{
    int value = 0;
    int obj = 0xffffffff;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCObject *object = g_clientExoApp->GetObjectById(obj);
    if (object != 0 && object->GetCreature() != 0)
    {
        CCCreature *creature = object->GetCreature();
        if (creature->stats.Get() != 0)
            value = creature->IsDead();
    }
    int r = g_VirtualMachine->StackPushInteger(value);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D89A0
int ClientScriptCommand::GETPARTYSIZE(int commandId, int argumentCount)
{
    int count = 0;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        int n = party->activePartyIds.InlineSize();
        count = n;
    }
    int r = g_VirtualMachine->StackPushInteger(count);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D89F0
int ClientScriptCommand::FLOATTOSTRING(int commandId, int argumentCount)
{
    float value = 0.0f;
    ECBase::ECString fmt;
    ECBase::ECString out;
    int width;
    int precision;
    if (g_VirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&width) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&precision) == 0)
        return VMError::StackUnderflow;
    if (width <= 18)
    {
        if (width < 0)
            width = 0;
    }
    else
    {
        width = 18;
    }
    if (precision <= 9)
    {
        if (precision < 0)
            precision = 0;
    }
    else
    {
        precision = 9;
    }
    if (width >= 10)
        ECBase::ECString::Format(&fmt, L"%%%2d.%02df", width, precision);
    else
        ECBase::ECString::Format(&fmt, L"%%%1d.%02df", width, precision);
    const wchar_t *format = fmt.c_str();
    ECBase::ECString::Format(&out, format, value);
    if (g_VirtualMachine->StackPushString(&out) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D8BA0
int ClientScriptCommand::ISHOSTILETOPLAYER(int commandId, int argumentCount)
{
    int value = 0;
    int obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0)
        value = creature->isHostile.Get();
    int r = g_VirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D8C10
int ClientScriptCommand::GETMODULE(int commandId, int argumentCount)
{
    int obj = -1;
    CCModule *m = g_clientExoApp->GetModule();
    if (m != 0)
    {
        obj = m->CGameObject_data.Get();
    }
    int r = g_VirtualMachine->StackPushObject(obj);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D8C50
int ClientScriptCommand::SETCREATUREPROPERTY(int commandId, int argumentCount)
{
    int objId;
    int value;
    float f;
    int mode;
    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&value) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopFloat(&f) == 0)
        return VMError::StackUnderflow;
    mode = ScriptConst::PROPERTY_VALUE_TOTAL;
    if (g_VirtualMachine->StackPopInteger(&mode) == 0)
        return VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(objId);
    if (c == 0)
        return 0;
    if (c->stats.Get() == 0)
        return 0;
    switch (mode)
    {
    case ScriptConst::PROPERTY_VALUE_TOTAL:
    case ScriptConst::PROPERTY_VALUE_BASE:
        c->stats.Get()->SetBase(value, f, 1);
        return 0;
    case ScriptConst::PROPERTY_VALUE_CURRENT:
        c->stats.Get()->SetCurrent(value, f, 1);
        return 0;
    case ScriptConst::PROPERTY_VALUE_MODIFIER:
        c->stats.Get()->SetModifier(value, f, 1);
    }
    return 0;
}

// FUNCTION: 0x006D8D80
int ClientScriptCommand::SETOBJECTTAG(int commandId, int argumentCount)
{
    int objId;
    ECBase::ECString tag;
    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&tag) == 0)
        return VMError::StackUnderflow;
    CCModule *module = g_clientExoApp->GetModule();
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (tag.size() > 0 && obj != 0 && module != 0)
    {
        if (obj->AsObject() != 0)
        {
            int value = obj->CGameObject_data.Get();
            CCObject *o = obj->AsObject();
            module->RemoveNamedSlot(&o->tagText, value);
            obj->AsObject()->SetTag(&tag);
            value = obj->CGameObject_data.Get();
            o = obj->AsObject();
            module->SetNamedSlot(&o->tagText, value);
        }
    }
    return 0;
}

// FUNCTION: 0x006D8EF0
int ClientScriptCommand::CHECKLINEOFSIGHTOBJECT(int commandId, int argumentCount)
{
    int idA;
    int idB;
    Math::Vector4f vB;
    Math::Vector4f vA;
    vA.x = 0;
    vA.y = 0;
    vA.z = 0;
    vB.x = 0;
    vB.y = 0;
    vB.z = 0;
    int los = 0;
    if (g_VirtualMachine->StackPopObject(&idA) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopObject(&idB) == 0)
        return VMError::StackUnderflow;
    CGameObject *a, *b;
    a = g_clientExoApp->GetGameObjectById(idA);
    b = g_clientExoApp->GetGameObjectById(idB);
    if (a != 0 && a->AsObject() != 0 && b != 0 && b->AsObject() != 0)
    {
        CCArea *area = a->AsObject()->Area();
        vA.v = a->AsObject()->position.v;
        if (area != 0 && area->CGameObject_data.Get() != b->AsObject()->areaId)
            return g_VirtualMachine->StackPushInteger(0) != 0 ? 0 : VMError::StackOverflow;
        {
            vB.v = b->AsObject()->position.v;
            if (area != 0)
            {
                vA.z = vA.z + g_lineOfSightEyeHeight;
                vB.z = vB.z + g_lineOfSightEyeHeight;
                los = area->LineOfSight(&vA, &vB, 0, -1, 0x24);
            }
        }
    }
    return g_VirtualMachine->StackPushInteger(los) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x006D9070_ClientScriptCommand_ADDABILITY.cpp

// FUNCTION: 0x006D9070
int ClientScriptCommand::ADDABILITY(int commandId, int argumentCount)
{
    int objectId = -1;
    if (g_VirtualMachine->StackPopObject(&objectId) == 0)
        return VMError::StackUnderflow;
    int abilityId = 0;
    if (g_VirtualMachine->StackPopInteger(&abilityId) == 0)
        return VMError::StackUnderflow;
    int notify = 0;
    if (argumentCount > 2 && g_VirtualMachine->StackPopInteger(&notify) == 0)
        return VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(objectId);
    int abilityType = 0;
    bool ok = g_rules->GetInt(1, abilityId, 0xe1a8f4ea, &abilityType);
    if (abilityId > 0 && creature != 0 && ok)
    {
        switch (commandId)
        {
        case CLIENT_COMMAND_ADDABILITY:
            if (abilityType == 4)
                break;
            creature->stats.Get()->AddAbility(abilityId, abilityType, -1);
            if (notify == 0)
                break;
            if (g_clientExoApp->GetParty()->IsInPartyPool(objectId) == 0)
                break;
            {
                CCParty *party = g_clientExoApp->GetParty();
                party->notifications.AddUberAbilityAlert(objectId, abilityType, abilityId);
                break;
            }
        case CLIENT_COMMAND_HASABILITY: {
            CCCreatureStats *stats = creature->stats.Get();
            int has = stats->HasAbility(abilityId, abilityType);
            if (g_VirtualMachine->StackPushInteger(has) == 0)
                return VMError::StackOverflow;
            break;
        }
        }
    }
    else if (commandId == CLIENT_COMMAND_HASABILITY)
    {
        if (g_VirtualMachine->StackPushInteger(0) == 0)
            return VMError::StackOverflow;
    }
    return 0;
}

// FUNCTION: 0x006D9200
int ClientScriptCommand::GETREMAININGCOOLDOWN(int commandId, int argumentCount)
{
    int objectId = 0xffffffff;
    int cooldownId;
    float remaining;

    if (g_VirtualMachine->StackPopObject(&objectId) == 0)
        return VMError::StackUnderflow;
    cooldownId = 0;
    if (g_VirtualMachine->StackPopInteger(&cooldownId) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString name;
    if (argumentCount >= 3)
    {
        if (g_VirtualMachine->StackPopString(&name) == 0)
            return VMError::StackUnderflow;
    }
    remaining = 0.0f;
    CCCreature *creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature != 0)
    {
        CCCreatureStats *sb = creature->stats.Get();
        remaining = sb->ForScript_GetRemainingCooldown(cooldownId, &name);
    }
    if (g_VirtualMachine->StackPushFloat(remaining) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D9330
int ClientScriptCommand::GETITEMMATERIALTYPE(int commandId, int argumentCount)
{
    int obj = 0xffffffff;
    int value = 0;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(obj);
    if (item != 0)
        value = item->materialType.Get();
    int r = g_VirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D93A0
int ClientScriptCommand::DOAREATRANSITION(int commandId, int argumentCount)
{
    ECBase::ECString areaTag;
    ECBase::ECString waypointTag;
    unsigned int result = 0;
    if (g_VirtualMachine->StackPopString(&areaTag) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&waypointTag) == 0)
        return VMError::StackUnderflow;
    ArrivalPoint arrival;
    arrival.areaTag = areaTag;
    arrival.waypointTag = waypointTag;
    arrival.flags7C = selfId;
    if (g_clientExoApp->GetModule() != 0)
        result = g_clientExoApp->GetModule()->ForScript_DoAreaTransition(&arrival);
    if (g_VirtualMachine->StackPushInteger(result) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D9570
int ClientScriptCommand::GETCREATURERANK(int commandId, int argumentCount)
{
    int obj = -1;
    int value = 0;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        value = c->rank.Get();
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D95E0
int ClientScriptCommand::GETMONEY(int commandId, int argumentCount)
{
    int obj;
    int value = 0;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CGameObject *go = g_clientExoApp->GetGameObjectById(obj);
    if (go == 0)
        goto push;
    if (go->objectType == 6)
    {
        CCCreature *p = go->GetCreature();
        if (p == 0)
            goto push;
        value = p->inventory.Get()->money.Get()->total.Get();
    }
    else
    {
        if (go->objectType != 0x0a)
            goto push;
        CCPlaceable *p = go->AsPlaceable();
        if (p == 0)
            goto push;
        CCItem *item = p->inventory.Get()->GetItemAt(ItemLocation::s_invalidLocation);
        if (item == 0 || item->baseItemRow != 0x11)
            goto push;
        value = item->stackSize.Get();
    }
push:
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D96B0
int ClientScriptCommand::FIREPROJECTILE(int commandId, int argumentCount)
{
    int a = 0;
    if (g_VirtualMachine->StackPopInteger(&a) == 0)
        return VMError::StackUnderflow;
    Math::Vector4f v1;
    v1.x = 0.0f;
    v1.y = 0.0f;
    v1.z = 0.0f;
    if (g_VirtualMachine->StackPopVector(&v1.x) == 0)
        return VMError::StackUnderflow;
    Math::Vector4f v2;
    v2.x = 0.0f;
    v2.y = 0.0f;
    v2.z = 0.0f;
    if (commandId == CLIENT_COMMAND_FIREPROJECTILETOPOSITION && g_VirtualMachine->StackPopVector(&v2.x) == 0)
        return VMError::StackUnderflow;
    int b = -1;
    if (commandId == CLIENT_COMMAND_FIREPROJECTILEATOBJECT && g_VirtualMachine->StackPopObject(&b) == 0)
        return VMError::StackUnderflow;
    int c = 0;
    if (g_VirtualMachine->StackPopInteger(&c) == 0)
        return VMError::StackUnderflow;
    int d = 0;
    if (commandId == CLIENT_COMMAND_FIREPROJECTILETOPOSITION && g_VirtualMachine->StackPopInteger(&d) == 0)
        return VMError::StackUnderflow;
    int e = -1;
    if (g_VirtualMachine->StackPopObject(&e) == 0)
        return VMError::StackUnderflow;
    int r = -1;
    if (a != 0)
    {
        CProjectileManager *mgr = g_clientExoApp->projectileManager;
        CProjectile *p = mgr->NewProjectile();
        r = p->CGameObject_data.Get();
        p->projectileRow = a;
        p->sourcePosition.v = v1.v;
        p->destination.v = v2.v;
        p->targetId = b;
        p->attachedVfxRow = c;
        p->wideAngle = d != 0;
        p->eventTargetId = e;
        CCItem *item = g_clientExoApp->GetItemById(b);
        if (item == 0 || item->GetArea() == 0)
            g_clientExoApp->GetControlledCreatureArea();
        mgr->AddProjectile(p, 0);
        p->state = 2;
    }
    return g_VirtualMachine->StackPushObject(r) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D9890
int ClientScriptCommand::GETITEMVALUE(int commandId, int argumentCount)
{
    int value = 0;
    int obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(obj);
    if (item != 0)
        value = item->cost.Get();
    int r = g_VirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// From
// src/Scripting/0x006D9900_CClientVirtualMachineCommands_LogScriptOutput.cpp
// FUNCTION: 0x006D9900
void CClientVirtualMachineCommands::LogScriptOutput(ECBase::ECString *message, int logChannel)
{
    ECBase::ECString text;
    text = "Client Script Output \t";
    text.append(*message);
    IsLogSuppressed();
    if (EngineServices::Get() != 0)
    {
        ECLog::Log(EngineServices::GetLog(), L".\\cvirtualmachinecommands.cpp", 0x55c, 0x13, L"%ls",
                   text.c_str());
    }
}

// FUNCTION: 0x006D99F0
int ClientScriptCommand::PRINTTOLOG(int commandId, int argumentCount)
{
    ECBase::ECString s;
    int n = 0;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&n) == 0)
        return VMError::StackUnderflow;
    LogScriptOutput(&s, n);
    return 0;
}

// The same code as PRINTTOLOG: the linker folded the two into 0x006D99F0.
int ClientScriptCommand::PRINTTOLOGANDFLUSH(int commandId, int argumentCount)
{
    ECBase::ECString s;
    int n = 0;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&n) == 0)
        return VMError::StackUnderflow;
    LogScriptOutput(&s, n);
    return 0;
}

// FUNCTION: 0x006D9AC0
int ClientScriptCommand::ASSERT(int commandId, int argumentCount)
{
    ECBase::ECString message;
    int line;
    if (g_VirtualMachine->StackPopInteger(&line) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&message) == 0)
        return VMError::StackUnderflow;
    CVirtualMachineScript *script = &g_VirtualMachine->scripts[g_VirtualMachine->nestingLevel];
    ECBase::ECString source(script != 0 ? script->name : ECBase::ECString(L""));
    ECBase::ECString::Format(&message, L"SCRIPT ASSERT (%s.nsc):%s", source.c_str(), message.c_str());
    return 0;
}

// FUNCTION: 0x006D9C30
int ClientScriptCommand::GETCURRENTHEALTH(int commandId, int argumentCount)
{
    int value = 0;
    int id = 0xffffffff;
    if (g_VirtualMachine->StackPopObject(&id) == 0)
        return VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0 && obj->GetCreature() != 0)
    {
        CCCreature *cr = obj->GetCreature();
        if (cr->stats.Get() != 0)
        {
            value =
                (int)LookupCreaturePropCurrent(cr->stats.Get()->properties, ScriptConst::PROPERTY_DEPLETABLE_HEALTH);
        }
    }
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D9D20
int ClientScriptCommand::GETARMOUR(int commandId, int argumentCount)
{
    int value = 0;
    int objectId = 0xffffffff;
    if (g_VirtualMachine->StackPopObject(&objectId) == 0)
        return VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0 && obj->GetCreature() != 0)
    {
        CCCreature *creature = obj->GetCreature();
        if (creature->GetStats() != 0)
        {
            value =
                (int)LookupCreaturePropTotal(creature->stats.Get()->properties, ScriptConst::PROPERTY_ATTRIBUTE_ARMOR);
        }
    }
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : VMError::StackOverflow;
}

// From
// src/Scripting/0x006D9E10_CClientVirtualMachineCommands_PopCreaturePropertyValue.cpp
// FUNCTION: 0x006D9E10
int __stdcall CClientVirtualMachineCommands::PopCreaturePropertyValue(float *out)
{
    int objectId;
    int level;
    int type;
    if (!g_VirtualMachine->StackPopObject(&objectId))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopInteger(&level))
        return VMError::StackUnderflow;
    type = 1;
    if (!g_VirtualMachine->StackPopInteger(&type))
        return VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature == 0)
        return 0;
    SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> *attr = &creature->stats;
    if (attr->Get() == 0)
        return 0;
    switch (type)
    {
    case 1: {
        CCCreatureStats *p = attr->Get();
        *out = p->properties.GetTotal(level);
        return 0;
    }
    case 2: {
        CCCreatureStats *p = attr->Get();
        *out = p->properties.GetBase(level);
        return 0;
    }
    case 3: {
        CCCreatureStats *p = attr->Get();
        *out = p->properties.GetCurrent(level);
        return 0;
    }
    case 4: {
        CCCreatureStats *p = attr->Get();
        *out = p->properties.GetModifier(level);
        return 0;
    }
    }
    return 0;
}

// FUNCTION: 0x006D9F50
int ClientScriptCommand::GETCREATUREPROPERTY(int commandId, int argumentCount)
{
    float value = -1.0f;
    int r = CClientVirtualMachineCommands::PopCreaturePropertyValue(&value);
    if (r != 0)
        return r;
    r = g_VirtualMachine->StackPushFloat(value);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D9F90
int ClientScriptCommand::GETCOMMANDQUEUESIZE(int commandId, int argumentCount)
{
    unsigned int value = 0;
    int obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCObject *target = g_clientExoApp->GetObjectById(obj);
    if (target != 0)
    {
        value = target->commandQueue.size();
    }
    int r = g_VirtualMachine->StackPushInteger((int)value);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006DA000
int ClientScriptCommand::SETNUMTACTICS(int commandId, int argumentCount)
{
    int obj;
    int count;
    int flag;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&count) == 0)
        return VMError::StackUnderflow;
    flag = 0;
    if (argumentCount > 2)
    {
        if (g_VirtualMachine->StackPopInteger(&flag) == 0)
            return VMError::StackUnderflow;
    }
    PartyTactics *tactics = PartyTactics::Of(obj);
    if (tactics != 0)
    {
        int oldCount = tactics->tacticsList.GetValueAddress()->size();
        int diff = count - oldCount;
        tactics->SetNumTactics(count);
        if (diff > 0 && flag != 0)
        {
            CCParty *party = g_clientExoApp->GetParty();
            party->notifications.AddTacticsSlotAlert(obj, diff);
        }
    }
    return 0;
}

// FUNCTION: 0x006DA0D0
int ClientScriptCommand::INTRIGGER(int commandId, int argumentCount)
{
    int creatureId;
    CVirtualMachineStack::Cell trigger;
    if (g_VirtualMachine->StackPopObject(&creatureId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopObject(&trigger.i) == 0)
        return VMError::StackUnderflow;
    int flag = 0;
    ECBase::ECDynArray<unsigned int> *list = 0;
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0)
    {
        list = &creature->triggerSet;
        if (list != 0)
            flag = list->VectorContains(trigger.u);
    }
    int r = g_VirtualMachine->StackPushInteger(flag);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006DA160
int ClientScriptCommand::ISPERCEIVING(int commandId, int argumentCount)
{
    int creatureId;
    int key;
    int value = 0;
    if (g_VirtualMachine->StackPopObject(&creatureId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopObject(&key) == 0)
        return VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0)
    {
        unsigned long k = key;
        value = creature->perceivedIds.Contains(&k);
    }
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x006DA1F0_CClientVirtualMachineCommands_AddCommand.cpp
// FUNCTION: 0x006DA1F0
int CClientVirtualMachineCommands::AddCommand(int commandId, int paramCount)
{
    int value = 0;
    Command *command = 0;
    int mode = -1;
    CSCommandHandler *handler = g_clientExoApp->aiMaster->commandHandler;
    int objectId;
    int isStatic;
    int where;

    if (g_VirtualMachine->StackPopObject(&objectId) == 0)
    {
        return VMError::StackUnderflow;
    }
    if (g_VirtualMachine->StackPopEngineStructure(ScriptType::Command - ScriptType::EngineStructure,
                                                  (void **)&command) == 0)
    {
        return VMError::StackUnderflow;
    }
    if (g_VirtualMachine->StackPopInteger(&where) == 0)
    {
        return VMError::StackUnderflow;
    }
    if (g_VirtualMachine->StackPopInteger(&isStatic) == 0)
    {
        return VMError::StackUnderflow;
    }
    if (paramCount > 4 && g_VirtualMachine->StackPopInteger(&mode) == 0)
    {
        return VMError::StackUnderflow;
    }
    CCObject *obj = g_clientExoApp->GetObjectById(objectId);
    if (obj == 0 || command == 0)
    {
        if (handler != 0 && command != 0)
        {
            handler->pool.Release(&command);
        }
    }
    else
    {
        command->isStatic = isStatic;
        value = obj->AddCommand(command, where, mode);
    }
    return (g_VirtualMachine->StackPushInteger(value) != 0) ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006DA300
int ClientScriptCommand::COMMANDMOVETOOBJECT(int commandId, int argumentCount)
{
    Command *command = 0;
    int targetId;
    int flag1;
    int flag5;
    float distance;
    if (g_VirtualMachine->StackPopObject(&targetId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&flag1) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopFloat(&distance) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&flag5) == 0)
        return VMError::StackUnderflow;

    AIMaster *ai = g_clientExoApp->aiMaster;
    CSCommandHandler *handler = ai->commandHandler;
    if (handler != 0)
    {
        command = handler->NewCommand();
        CDataArrays *data = new CDataArrays;
        data->SetObject(0, targetId);
        data->SetFlag(1, flag1);
        data->SetFloat(0, distance);
        data->SetFloat(1, distance);
        data->SetFlag(5, flag5);
        command->SetType(ScriptConst::COMMAND_TYPE_MOVE_TO_OBJECT);
        command->data = data;
    }
    if (!g_VirtualMachine->StackPushEngineStructure(ScriptType::Command - ScriptType::EngineStructure, command))
        return VMError::StackOverflow;
    ReleaseCommand(&command);
    return 0;
}

// FUNCTION: 0x006DA490
int ClientScriptCommand::GETITEMSININVENTORY(int commandId, int argumentCount)
{
    ECBase::ECDynArray<unsigned int> items;
    int filter = 0;
    int mode = 1;
    ECBase::ECString tag;
    int object = -1;
    if (!g_VirtualMachine->StackPopObject(&object))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopInteger(&mode))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopInteger(&filter))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopString(&tag))
        return VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(object);
    if (obj)
    {
        if (obj->objectType == DAT_00B593FC)
        {
            CCCreature *creature = obj->GetCreature();
            if (creature && creature->equipment.Get())
            {
                if (mode > 0)
                {
                    ItemIteratorHandle it(creature->equipment.Get());
                    for (;;)
                    {
                        if (!(it.handle ? (unsigned char)it.handle->IsValid() : false))
                            break;
                        if (IteratorCurrent(it))
                        {
                            if ((!filter || IteratorCurrent(it)->baseItemRow == filter) &&
                                (!tag.size() || IteratorCurrent(it)->tagText == tag))
                            {
                                unsigned int id = it.CurrentId();
                                items.push_back(id);
                            }
                        }
                        IteratorNext(it);
                    }
                }
                if (mode != 2)
                {
                    ItemIteratorHandle it(creature->inventory.Get());
                    for (;;)
                    {
                        if (!(it.handle ? (unsigned char)it.handle->IsValid() : false))
                            break;
                        if (IteratorCurrent(it))
                        {
                            if ((!filter || IteratorCurrent(it)->baseItemRow == filter) &&
                                (!tag.size() || IteratorCurrent(it)->tagText == tag))
                            {
                                unsigned int id = it.CurrentId();
                                items.push_back(id);
                            }
                        }
                        IteratorNext(it);
                    }
                }
            }
        }
        else if (obj->objectType == DAT_00B59400)
        {
            CCPlaceable *placeable = obj->AsPlaceable();
            if (placeable && placeable->inventory.Get())
            {
                ItemIteratorHandle it(placeable->inventory.Get());
                for (;;)
                {
                    if (!(it.handle ? (unsigned char)it.handle->IsValid() : false))
                        break;
                    if (IteratorCurrent(it))
                    {
                        unsigned int id = it.CurrentId();
                        items.push_back(id);
                    }
                    IteratorNext(it);
                }
            }
        }
    }
    ScriptArray *arr = new ScriptArray(&items);
    if (!g_VirtualMachine->StackPushArray(arr))
        return VMError::StackOverflow;
    delete arr;
    return 0;
}

// FUNCTION: 0x006DA8F0
int ClientScriptCommand::GETPERCEIVEDCREATURELIST(int commandId, int argumentCount)
{
    int objectId;
    int mode;
    if (g_VirtualMachine->StackPopObject(&objectId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&mode) == 0)
        return VMError::StackUnderflow;
    ECBase::ECDynArray<unsigned int> list;
    CCObject *obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0)
    {
        if (obj->GetCreature() != 0)
        {
            list = obj->GetCreature()->ForScript_GetPerceivedCreatureList(mode);
        }
    }
    ScriptArray *arr = new ScriptArray(&list);
    if (g_VirtualMachine->StackPushArray(arr) == 0)
        return VMError::StackOverflow;
    delete arr;
    return 0;
}

// FUNCTION: 0x006DAA60
int ClientScriptCommand::GETPARTYLIST(int commandId, int argumentCount)
{
    int popped;
    if (g_VirtualMachine->StackPopObject(&popped) == 0)
        return VMError::StackUnderflow;
    ECBase::ECDynArray<unsigned int> ids;
    CCPlayer *player = g_clientExoApp->player;
    if (player != 0)
    {
        CCParty *party = player->party;
        if (party != 0)
            ids = party->activePartyIds;
    }
    ScriptArray *p = new ScriptArray(&ids);
    if (g_VirtualMachine->StackPushArray(p) == 0)
        return VMError::StackOverflow;
    delete p;
    return 0;
}

// FUNCTION: 0x006DAB80
int ClientScriptCommand::GETNEARESTOBJECTBYTAG(int commandId, int argumentCount)
{
    int object = -1;
    ECBase::ECString tag;
    int type = -1;
    int filter = 0;
    ECBase::ECDynArray<unsigned int> objects;
    ECBase::ECDynArray<unsigned int> ids;
    Math::Vector4f position;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    void *structure = 0;
    if (commandId == CLIENT_COMMAND_GETNEARESTOBJECT || commandId == CLIENT_COMMAND_GETNEARESTOBJECTBYTAG ||
        commandId == CLIENT_COMMAND_GETNEARESTOBJECTBYGROUP || commandId == CLIENT_COMMAND_GETNEARESTOBJECTBYHOSTILITY)
    {
        if (!g_VirtualMachine->StackPopObject(&object))
            return VMError::StackUnderflow;
    }
    else if (commandId == CLIENT_COMMAND_GETNEARESTOBJECTTOLOCATION)
    {
        structure = new CScriptLocation;
        if (!g_VirtualMachine->StackPopEngineStructure(ScriptType::Location - ScriptType::EngineStructure, &structure))
            return VMError::StackUnderflow;
    }
    if (commandId == CLIENT_COMMAND_GETNEARESTOBJECTBYTAG)
    {
        if (!g_VirtualMachine->StackPopString(&tag))
            return VMError::StackUnderflow;
    }
    else if (commandId == CLIENT_COMMAND_GETNEARESTOBJECTBYGROUP)
    {
        if (!g_VirtualMachine->StackPopInteger(&type))
            return VMError::StackUnderflow;
    }
    else if (commandId == CLIENT_COMMAND_GETNEARESTOBJECTBYHOSTILITY)
    {
        if (!g_VirtualMachine->StackPopInteger(&filter))
            return VMError::StackUnderflow;
    }
    int mask;
    int count;
    if (!g_VirtualMachine->StackPopInteger(&mask))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopInteger(&count))
        return VMError::StackUnderflow;
    if (count <= 0)
        count = 1;
    if (commandId == CLIENT_COMMAND_GETNEARESTOBJECT || commandId == CLIENT_COMMAND_GETNEARESTOBJECTBYTAG ||
        commandId == CLIENT_COMMAND_GETNEARESTOBJECTBYGROUP || commandId == CLIENT_COMMAND_GETNEARESTOBJECTBYHOSTILITY)
    {
        int a = 0;
        if (!g_VirtualMachine->StackPopInteger(&a))
            return VMError::StackUnderflow;
        int b = 0;
        if (!g_VirtualMachine->StackPopInteger(&b))
            return VMError::StackUnderflow;
        int c = 0;
        if ((commandId == CLIENT_COMMAND_GETNEARESTOBJECT && argumentCount > 5) || argumentCount > 6)
            if (!g_VirtualMachine->StackPopInteger(&c))
                return VMError::StackUnderflow;
        CCObject *obj = g_clientExoApp->GetObjectById(object);
        if (obj)
        {
            CCArea *area = obj->Area();
            if (area)
                objects = area->GetNearestObjects(obj, mask, count, &tag, type, filter, a, b, c);
        }
    }
    else if (commandId == CLIENT_COMMAND_GETNEARESTOBJECTTOLOCATION)
    {
        CScriptLocation *location = static_cast<CScriptLocation *>(structure);
        CClientExoApp *app = g_clientExoApp;
        Math::Vector4f tmp;
        tmp.x = location->position.x;
        tmp.y = location->position.y;
        tmp.z = location->position.z;
        position.v = tmp.v;
        int areaId = location->area;
        CCArea *area = static_cast<CCArea *>(app->GetGameObjectById(areaId));
        if (area)
            objects = area->GetNearestObjectsToLocation(&position, mask, count);
    }
    int size = objects.size();
    int n;
    if (size < count)
    {
        size = objects.size();
        n = size;
    }
    else
    {
        n = count;
    }
    ids.resize(n);
    for (int i = 0; i < n; ++i)
        *ids.At(i) = *objects.At(i);
    ScriptArray *result = new ScriptArray(&ids);
    if (!g_VirtualMachine->StackPushArray(result))
        return VMError::StackOverflow;
    if (result)
        delete result;
    if (structure)
    {
        delete static_cast<CScriptLocation *>(structure);
        structure = 0;
    }
    return 0;
}

// FUNCTION: 0x006DB040
int ClientScriptCommand::GETOBJECTSINAREA(int commandId, int argumentCount)
{
    int areaId;
    if (g_VirtualMachine->StackPopObject(&areaId) == 0)
        return VMError::StackUnderflow;
    ECBase::ECDynArray<unsigned int> *target = 0;
    ECBase::ECDynArray<unsigned int> objects;
    if (commandId == CLIENT_COMMAND_GETOBJECTSINAREA)
    {
        ECBase::ECString tag;
        if (argumentCount > 1 && g_VirtualMachine->StackPopString(&tag) == 0)
            return VMError::StackUnderflow;
        CCArea *area = g_clientExoApp->GetAreaById(areaId);
        if (area != 0)
        {
            if (tag.empty())
                target = &area->objectIds;
            else
                g_clientExoApp->GetModule()->GetObjectsInAreaByTag(&tag, area, &objects);
        }
    }
    else
    {
        CCAreaOfEffectObject *aoe = g_clientExoApp->GetAreaOfEffectObjectById(areaId);
        if (aoe != 0)
            aoe->GetCreaturesInside(&objects);
    }
    if (target == 0)
        target = &objects;
    ScriptArray *arr = new ScriptArray(target);
    if (g_VirtualMachine->StackPushArray(arr) == 0)
        return VMError::StackOverflow;
    delete arr;
    return 0;
}

// FUNCTION: 0x006DB1F0
int ClientScriptCommand::GETEFFECTS(int effectType, int argc)
{
    int obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    int type;
    if (g_VirtualMachine->StackPopInteger(&type) == 0)
        return VMError::StackUnderflow;
    int flag;
    if (g_VirtualMachine->StackPopInteger(&flag) == 0)
        return VMError::StackUnderflow;
    if (flag == -1)
        flag = 0;
    int creator = -1;
    if (argc > 3)
    {
        if (g_VirtualMachine->StackPopObject(&creator) == 0)
            return VMError::StackUnderflow;
    }
    int durationType = ScriptConst::EFFECT_DURATION_TYPE_INVALID;
    if (argc > 4)
    {
        if (g_VirtualMachine->StackPopInteger(&durationType) == 0)
            return VMError::StackUnderflow;
    }
    int effectId = -1;
    if (argc > 5)
    {
        if (g_VirtualMachine->StackPopInteger(&effectId) == 0)
            return VMError::StackUnderflow;
    }
    CGameObject *go = g_clientExoApp->GetGameObjectById(obj);
    EffectsHolder *holder = 0;
    if (go != 0)
        holder = go->AsEffectsHolder();
    ScriptArray::StructureArray *vec = new ScriptArray::StructureArray();
    if (holder != 0)
        holder->CollectMatchingEffects(vec, type, creator, flag, effectId, durationType);
    if (effectType == CLIENT_COMMAND_GETEFFECTS)
    {
        ScriptArray *arr = new ScriptArray(ScriptType::Effect - ScriptType::EngineStructure, vec);
        if (g_VirtualMachine->StackPushArray(arr) == 0)
            return VMError::StackOverflow;
        delete arr;
    }
    else if (effectType == CLIENT_COMMAND_HASEFFECTS)
    {
        unsigned int n = vec->size();
        int r = 0u < n;
        if (g_VirtualMachine->StackPushInteger(r) == 0)
            return VMError::StackOverflow;
    }
    delete vec;
    return 0;
}

// FUNCTION: 0x006DB420
void CClientVirtualMachineCommands::InitializeCommands()
{
    commandTable = new CommandHandler[CLIENT_COMMAND_COUNT];
    for (int i = 0; i < static_cast<int>(CLIENT_COMMAND_COUNT); ++i)
    {
        commandTable[i] = 0;
    }

    commandTable[CLIENT_COMMAND_CONSOLECOMMAND] = static_cast<CommandHandler>(&ClientScriptCommand::CONSOLECOMMAND);
    commandTable[CLIENT_COMMAND_ISCAMPAIGNLOADED] = static_cast<CommandHandler>(&ClientScriptCommand::ISCAMPAIGNLOADED);
    commandTable[CLIENT_COMMAND_PERFORMWALKTO] = static_cast<CommandHandler>(&ClientScriptCommand::PERFORMWALKTO);
    commandTable[CLIENT_COMMAND_SHUTDOWN] = static_cast<CommandHandler>(&ClientScriptCommand::SHUTDOWN);
    commandTable[CLIENT_COMMAND_VECTOR] = static_cast<CommandHandler>(&ClientScriptCommand::VECTOR);
    commandTable[CLIENT_COMMAND_EQUIPITEM] = static_cast<CommandHandler>(&ClientScriptCommand::EQUIPITEM);
    commandTable[CLIENT_COMMAND_UNEQUIPITEM] = static_cast<CommandHandler>(&ClientScriptCommand::UNEQUIPITEM);
    commandTable[CLIENT_COMMAND_GETITEMINEQUIPSLOT] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETITEMINEQUIPSLOT);
    commandTable[CLIENT_COMMAND_PRINTTOLOG] = static_cast<CommandHandler>(&ClientScriptCommand::PRINTTOLOG);
    commandTable[CLIENT_COMMAND_ASSERT] = static_cast<CommandHandler>(&ClientScriptCommand::ASSERT);
    commandTable[CLIENT_COMMAND_SETWAITTIMEOUT] = static_cast<CommandHandler>(&ClientScriptCommand::SETWAITTIMEOUT);
    commandTable[CLIENT_COMMAND_GETSELECTEDCHARACTER] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETSELECTEDCHARACTER);
    commandTable[CLIENT_COMMAND_GETCONTROLLEDCHARACTER] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETCONTROLLEDCHARACER);
    commandTable[CLIENT_COMMAND_GETISOBJECTVALID] = static_cast<CommandHandler>(&ClientScriptCommand::GETISOBJECTVALID);
    commandTable[CLIENT_COMMAND_GETPOSITION] = static_cast<CommandHandler>(&ClientScriptCommand::GETPOSITION);
    commandTable[CLIENT_COMMAND_GETOBJECTBYTAG] = static_cast<CommandHandler>(&ClientScriptCommand::GETOBJECTBYTAG);
    commandTable[CLIENT_COMMAND_GETDISTANCEBETWEENOBJECTS] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETDISTANCEBETWEENOBJECTS);
    commandTable[CLIENT_COMMAND_GETCURRENTANIMATION] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETCURRENTANIMATION);
    commandTable[CLIENT_COMMAND_SETANIMATION] = static_cast<CommandHandler>(&ClientScriptCommand::SETANIMATION);
    commandTable[CLIENT_COMMAND_PLAYFIREANDFORGETANIMATION] =
        static_cast<CommandHandler>(&ClientScriptCommand::PLAYFIREANDFORGETANIMATION);
    commandTable[CLIENT_COMMAND_GETANIMATIONLENGTH] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETANIMATIONLENGTH);
    commandTable[CLIENT_COMMAND_GETANIMATIONEVENTTIME] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETANIMATIONEVENTTIME);
    commandTable[CLIENT_COMMAND_PERFORMUSEOBJECT] = static_cast<CommandHandler>(&ClientScriptCommand::PERFORMUSEOBJECT);
    commandTable[CLIENT_COMMAND_PRINTTOLOGANDFLUSH] =
        static_cast<CommandHandler>(&ClientScriptCommand::PRINTTOLOGANDFLUSH);
    commandTable[CLIENT_COMMAND_EXIT] = static_cast<CommandHandler>(&ClientScriptCommand::EXIT);
    commandTable[CLIENT_COMMAND_STRINGTOINT] = static_cast<CommandHandler>(&ClientScriptCommand::STRINGTOINT);
    commandTable[CLIENT_COMMAND_PERFORMATTACK] = static_cast<CommandHandler>(&ClientScriptCommand::PERFORMATTACK);
    commandTable[CLIENT_COMMAND_GETCURRENTHEALTH] = static_cast<CommandHandler>(&ClientScriptCommand::GETCURRENTHEALTH);
    commandTable[CLIENT_COMMAND_GETARMOUR] = static_cast<CommandHandler>(&ClientScriptCommand::GETARMOUR);
    commandTable[CLIENT_COMMAND_GETISDEAD] = static_cast<CommandHandler>(&ClientScriptCommand::GETISDEAD);
    commandTable[CLIENT_COMMAND_PERFORMABILITY] = static_cast<CommandHandler>(&ClientScriptCommand::PERFORMABILITY);
    commandTable[CLIENT_COMMAND_INTTOSTRING] = static_cast<CommandHandler>(&ClientScriptCommand::INTTOSTRING);
    commandTable[CLIENT_COMMAND_PRINTTOCONSOLE] = static_cast<CommandHandler>(&ClientScriptCommand::PRINTTOCONSOLE);
    commandTable[CLIENT_COMMAND_GETINTTOKEN] = static_cast<CommandHandler>(&ClientScriptCommand::GETINTTOKEN);
    commandTable[CLIENT_COMMAND_GETFLOATTOKEN] = static_cast<CommandHandler>(&ClientScriptCommand::GETFLOATTOKEN);
    commandTable[CLIENT_COMMAND_GETSTRINGTOKEN] = static_cast<CommandHandler>(&ClientScriptCommand::GETSTRINGTOKEN);
    commandTable[CLIENT_COMMAND_SETINTTOKEN] = static_cast<CommandHandler>(&ClientScriptCommand::SETINTTOKEN);
    commandTable[CLIENT_COMMAND_SETFLOATTOKEN] = static_cast<CommandHandler>(&ClientScriptCommand::SETFLOATTOKEN);
    commandTable[CLIENT_COMMAND_SETSTRINGTOKEN] = static_cast<CommandHandler>(&ClientScriptCommand::SETSTRINGTOKEN);
    commandTable[CLIENT_COMMAND_GETPARTYSIZE] = static_cast<CommandHandler>(&ClientScriptCommand::GETPARTYSIZE);
    commandTable[CLIENT_COMMAND_PROBE] = static_cast<CommandHandler>(&ClientScriptCommand::PROBE);
    commandTable[CLIENT_COMMAND_INTTOFLOAT] = static_cast<CommandHandler>(&ClientScriptCommand::INTTOFLOAT);
    commandTable[CLIENT_COMMAND_FLOATTOINT] = static_cast<CommandHandler>(&ClientScriptCommand::FLOATTOINT);
    commandTable[CLIENT_COMMAND_PERFORMDIALOG] = static_cast<CommandHandler>(&ClientScriptCommand::PERFORMDIALOG);
    commandTable[CLIENT_COMMAND_PRINTTOLOGWINDOW] = static_cast<CommandHandler>(&ClientScriptCommand::PRINTTOLOGWINDOW);
    commandTable[CLIENT_COMMAND_SENDDIALOGREPLY] = static_cast<CommandHandler>(&ClientScriptCommand::SENDDIALOGREPLY);
    commandTable[CLIENT_COMMAND_SETCOMBATSTATE] = static_cast<CommandHandler>(&ClientScriptCommand::SETCOMBATSTATE);
    commandTable[CLIENT_COMMAND_GETAREANAME] = static_cast<CommandHandler>(&ClientScriptCommand::GETAREANAME);
    commandTable[CLIENT_COMMAND_VECTORTOSTRING] = static_cast<CommandHandler>(&ClientScriptCommand::VECTORTOSTRING);
    commandTable[CLIENT_COMMAND_ISINDIALOG] = static_cast<CommandHandler>(&ClientScriptCommand::ISINDIALOG);
    commandTable[CLIENT_COMMAND_GETSTRINGLENGTH] = static_cast<CommandHandler>(&ClientScriptCommand::GETSTRINGLENGTH);
    commandTable[CLIENT_COMMAND_SUBSTRING] = static_cast<CommandHandler>(&ClientScriptCommand::SUBSTRING);
    commandTable[CLIENT_COMMAND_GETCOMBATSTATE] = static_cast<CommandHandler>(&ClientScriptCommand::GETCOMBATSTATE);
    commandTable[CLIENT_COMMAND_GETWAITUNTILRESULT] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETWAITUNTILRESULT);
    commandTable[CLIENT_COMMAND_GET2DARESOURCE] = static_cast<CommandHandler>(&ClientScriptCommand::GET2DARESOURCE);
    commandTable[CLIENT_COMMAND_GET2DASTRING] = static_cast<CommandHandler>(&ClientScriptCommand::GET2DASTRING);
    commandTable[CLIENT_COMMAND_GET2DAINT] = static_cast<CommandHandler>(&ClientScriptCommand::GET2DAINT);
    commandTable[CLIENT_COMMAND_GET2DAFLOAT] = static_cast<CommandHandler>(&ClientScriptCommand::GET2DAFLOAT);
    commandTable[CLIENT_COMMAND_GET2DAROWS] = static_cast<CommandHandler>(&ClientScriptCommand::GET2DAROWS);
    commandTable[CLIENT_COMMAND_GET2DACOLUMNS] = static_cast<CommandHandler>(&ClientScriptCommand::GET2DACOLUMNS);
    commandTable[CLIENT_COMMAND_FLOATTOSTRING] = static_cast<CommandHandler>(&ClientScriptCommand::FLOATTOSTRING);
    commandTable[CLIENT_COMMAND_GETARRAYSIZE] = static_cast<CommandHandler>(&ClientScriptCommand::GETARRAYSIZE);
    commandTable[CLIENT_COMMAND_RANDOM] = static_cast<CommandHandler>(&ClientScriptCommand::RANDOM);
    commandTable[CLIENT_COMMAND_GETISVISIBLE] = static_cast<CommandHandler>(&ClientScriptCommand::GETISVISIBLE);
    commandTable[CLIENT_COMMAND_SQRT] = static_cast<CommandHandler>(&ClientScriptCommand::SQRT);
    commandTable[CLIENT_COMMAND_GETROOMID] = static_cast<CommandHandler>(&ClientScriptCommand::GETROOMID);
    commandTable[CLIENT_COMMAND_GETROOMVISIBILITY] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETROOMVISIBILITY);
    commandTable[CLIENT_COMMAND_GETTIME] = static_cast<CommandHandler>(&ClientScriptCommand::GETTIME);
    commandTable[CLIENT_COMMAND_ISHOSTILETOPLAYER] =
        static_cast<CommandHandler>(&ClientScriptCommand::ISHOSTILETOPLAYER);
    commandTable[CLIENT_COMMAND_GETOBJECTTAG] = static_cast<CommandHandler>(&ClientScriptCommand::GETOBJECTTAG);
    commandTable[CLIENT_COMMAND_GETISLEVELLOADED] = static_cast<CommandHandler>(&ClientScriptCommand::GETISLEVELLOADED);
    commandTable[CLIENT_COMMAND_GETEFFECTS] = static_cast<CommandHandler>(&ClientScriptCommand::GETEFFECTS);
    commandTable[CLIENT_COMMAND_HASEFFECTS] = static_cast<CommandHandler>(&ClientScriptCommand::GETEFFECTS);
    commandTable[CLIENT_COMMAND_GETACTIVEWEAPONSET] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETACTIVEWEAPONSET);
    commandTable[CLIENT_COMMAND_SWITCHWEAPONSET] = static_cast<CommandHandler>(&ClientScriptCommand::SWITCHWEAPONSET);
    commandTable[CLIENT_COMMAND_PERFORMLOOTOBJECT] =
        static_cast<CommandHandler>(&ClientScriptCommand::PERFORMLOOTOBJECT);
    commandTable[CLIENT_COMMAND_GUIPRINTHIERARCHY] =
        static_cast<CommandHandler>(&ClientScriptCommand::GUIPRINTHIERARCHY);
    commandTable[CLIENT_COMMAND_GUIFINDELEMENT] = static_cast<CommandHandler>(&ClientScriptCommand::GUIFINDELEMENT);
    commandTable[CLIENT_COMMAND_GUICALLFUNCTION] = static_cast<CommandHandler>(&ClientScriptCommand::GUICALLFUNCTION);
    commandTable[CLIENT_COMMAND_GETITEMSININVENTORY] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETITEMSININVENTORY);
    commandTable[CLIENT_COMMAND_OBJECTTOSTRING] = static_cast<CommandHandler>(&ClientScriptCommand::OBJECTTOSTRING);
    commandTable[CLIENT_COMMAND_FINDSUBSTRING] = static_cast<CommandHandler>(&ClientScriptCommand::FINDSUBSTRING);
    commandTable[CLIENT_COMMAND_GETMODULE] = static_cast<CommandHandler>(&ClientScriptCommand::GETMODULE);
    commandTable[CLIENT_COMMAND_STRINGUPPERCASE] = static_cast<CommandHandler>(&ClientScriptCommand::STRINGUPPERCASE);
    commandTable[CLIENT_COMMAND_STRINGLOWERCASE] = static_cast<CommandHandler>(&ClientScriptCommand::STRINGUPPERCASE);
    commandTable[CLIENT_COMMAND_GETLOCALSTRING] = static_cast<CommandHandler>(&ClientScriptCommand::GETLOCALSTRING);
    commandTable[CLIENT_COMMAND_SETLOCALSTRING] = static_cast<CommandHandler>(&ClientScriptCommand::SETLOCALSTRING);
    commandTable[CLIENT_COMMAND_GETLOCALINT] = static_cast<CommandHandler>(&ClientScriptCommand::GETLOCALSTRING);
    commandTable[CLIENT_COMMAND_SETLOCALINT] = static_cast<CommandHandler>(&ClientScriptCommand::SETLOCALSTRING);
    commandTable[CLIENT_COMMAND_GETLOCALFLOAT] = static_cast<CommandHandler>(&ClientScriptCommand::GETLOCALSTRING);
    commandTable[CLIENT_COMMAND_SETLOCALFLOAT] = static_cast<CommandHandler>(&ClientScriptCommand::SETLOCALSTRING);
    commandTable[CLIENT_COMMAND_SENDTPMMESSAGE] = static_cast<CommandHandler>(&ClientScriptCommand::SENDTPMMESSAGE);
    commandTable[CLIENT_COMMAND_GETOBJECTACTIVE] = static_cast<CommandHandler>(&ClientScriptCommand::GETOBJECTACTIVE);
    commandTable[CLIENT_COMMAND_SETOBJECTACTIVE] = static_cast<CommandHandler>(&ClientScriptCommand::SETOBJECTACTIVE);
    commandTable[CLIENT_COMMAND_GETPERCEIVEDCREATURELIST] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETPERCEIVEDCREATURELIST);
    commandTable[CLIENT_COMMAND_CLEARPERCEPTIONLIST] =
        static_cast<CommandHandler>(&ClientScriptCommand::CLEARPERCEPTIONLIST);
    commandTable[CLIENT_COMMAND_ISPERCEIVING] = static_cast<CommandHandler>(&ClientScriptCommand::ISPERCEIVING);
    commandTable[CLIENT_COMMAND_GETCREATUREPROPERTY] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETCREATUREPROPERTY);
    commandTable[CLIENT_COMMAND_SETCREATUREPROPERTY] =
        static_cast<CommandHandler>(&ClientScriptCommand::SETCREATUREPROPERTY);
    commandTable[CLIENT_COMMAND_GETM2DASTRING] = static_cast<CommandHandler>(&ClientScriptCommand::GETM2DASTRING);
    commandTable[CLIENT_COMMAND_GETM2DARESOURCE] = static_cast<CommandHandler>(&ClientScriptCommand::GETM2DASTRING);
    commandTable[CLIENT_COMMAND_GETM2DAINT] = static_cast<CommandHandler>(&ClientScriptCommand::GETM2DASTRING);
    commandTable[CLIENT_COMMAND_GETM2DAFLOAT] = static_cast<CommandHandler>(&ClientScriptCommand::GETM2DASTRING);
    commandTable[CLIENT_COMMAND_GETM2DAROWS] = static_cast<CommandHandler>(&ClientScriptCommand::GETM2DAROWS);
    commandTable[CLIENT_COMMAND_GETM2DACOLUMNS] = static_cast<CommandHandler>(&ClientScriptCommand::GETM2DACOLUMNS);
    commandTable[CLIENT_COMMAND_SETORIENTATION] = static_cast<CommandHandler>(&ClientScriptCommand::SETORIENTATION);
    commandTable[CLIENT_COMMAND_GETORIENTATION] = static_cast<CommandHandler>(&ClientScriptCommand::GETPOSITION);
    commandTable[CLIENT_COMMAND_SETPOSITION] = static_cast<CommandHandler>(&ClientScriptCommand::SETORIENTATION);
    commandTable[CLIENT_COMMAND_GETCURRENTSCRIPTNAME] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETCURRENTSCRIPTNAME);
    commandTable[CLIENT_COMMAND_GETRESREF] = static_cast<CommandHandler>(&ClientScriptCommand::GETRESREF);
    commandTable[CLIENT_COMMAND_GETATTACKTARGET] = static_cast<CommandHandler>(&ClientScriptCommand::GETATTACKTARGET);
    commandTable[CLIENT_COMMAND_GETCOMMANDQUEUESIZE] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETCOMMANDQUEUESIZE);
    commandTable[CLIENT_COMMAND_ADDCOMMAND] = &CClientVirtualMachineCommands::AddCommand;
    commandTable[CLIENT_COMMAND_COMMANDMOVETOOBJECT] =
        static_cast<CommandHandler>(&ClientScriptCommand::COMMANDMOVETOOBJECT);
    commandTable[CLIENT_COMMAND_RANDOMFLOAT] = static_cast<CommandHandler>(&ClientScriptCommand::RANDOMFLOAT);
    commandTable[CLIENT_COMMAND_ISSTRINGEMPTY] = static_cast<CommandHandler>(&ClientScriptCommand::ISSTRINGEMPTY);
    commandTable[CLIENT_COMMAND_GETWEAPONSTYLE] = static_cast<CommandHandler>(&ClientScriptCommand::GETOBJECTACTIVE);
    commandTable[CLIENT_COMMAND_SETSTEALTHENABLED] =
        static_cast<CommandHandler>(&ClientScriptCommand::SETSTEALTHENABLED);
    commandTable[CLIENT_COMMAND_SETOBJECTTAG] = static_cast<CommandHandler>(&ClientScriptCommand::SETOBJECTTAG);
    commandTable[CLIENT_COMMAND_SETPLACEABLESTATE] =
        static_cast<CommandHandler>(&ClientScriptCommand::SETPLACEABLESTATE);
    commandTable[CLIENT_COMMAND_INTRIGGER] = static_cast<CommandHandler>(&ClientScriptCommand::INTRIGGER);
    commandTable[CLIENT_COMMAND_CHECKLINEOFSIGHTOBJECT] =
        static_cast<CommandHandler>(&ClientScriptCommand::CHECKLINEOFSIGHTOBJECT);
    commandTable[CLIENT_COMMAND_ADDABILITY] = static_cast<CommandHandler>(&ClientScriptCommand::ADDABILITY);
    commandTable[CLIENT_COMMAND_HASABILITY] = static_cast<CommandHandler>(&ClientScriptCommand::ADDABILITY);
    commandTable[CLIENT_COMMAND_GETPLACEABLESTATE] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETPLACEABLESTATE);
    commandTable[CLIENT_COMMAND_GETSTEALTHENABLED] = static_cast<CommandHandler>(&ClientScriptCommand::GETOBJECTACTIVE);
    commandTable[CLIENT_COMMAND_GETEFFECTID] = static_cast<CommandHandler>(&ClientScriptCommand::GETEFFECTID);
    commandTable[CLIENT_COMMAND_ISEFFECTVALID] = static_cast<CommandHandler>(&ClientScriptCommand::ISEFFECTVALID);
    commandTable[CLIENT_COMMAND_GETREMAININGCOOLDOWN] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETREMAININGCOOLDOWN);
    commandTable[CLIENT_COMMAND_GETCREATUREGORELEVEL] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETCREATUREGORELEVEL);
    commandTable[CLIENT_COMMAND_STRINGTOFLOAT] = static_cast<CommandHandler>(&ClientScriptCommand::STRINGTOFLOAT);
    commandTable[CLIENT_COMMAND_GETHERO] = static_cast<CommandHandler>(&ClientScriptCommand::GETHERO);
    commandTable[CLIENT_COMMAND_GETAREA] = static_cast<CommandHandler>(&ClientScriptCommand::GETATTACKTARGET);
    commandTable[CLIENT_COMMAND_ENGINE_SETIMMORTAL] =
        static_cast<CommandHandler>(&ClientScriptCommand::ENGINE_SETIMMORTAL);
    commandTable[CLIENT_COMMAND_COS] = static_cast<CommandHandler>(&ClientScriptCommand::COS);
    commandTable[CLIENT_COMMAND_SIN] = static_cast<CommandHandler>(&ClientScriptCommand::SIN);
    commandTable[CLIENT_COMMAND_TAN] = static_cast<CommandHandler>(&ClientScriptCommand::TAN);
    commandTable[CLIENT_COMMAND_ACOS] = static_cast<CommandHandler>(&ClientScriptCommand::ACOS);
    commandTable[CLIENT_COMMAND_ASIN] = static_cast<CommandHandler>(&ClientScriptCommand::ASIN);
    commandTable[CLIENT_COMMAND_ATAN] = static_cast<CommandHandler>(&ClientScriptCommand::ATAN);
    commandTable[CLIENT_COMMAND_GETPARTYLIST] = static_cast<CommandHandler>(&ClientScriptCommand::GETPARTYLIST);
    commandTable[CLIENT_COMMAND_GETITEMMATERIALTYPE] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETITEMMATERIALTYPE);
    commandTable[CLIENT_COMMAND_DOAREATRANSITION] = static_cast<CommandHandler>(&ClientScriptCommand::DOAREATRANSITION);
    commandTable[CLIENT_COMMAND_OPENITEMUPGRADEGUI] = &CVirtualMachineCmdImplementer::OPENITEMUPGRADEGUI;
    commandTable[CLIENT_COMMAND_GETPLACEABLETREASURERANK] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETPLACEABLETREASURERANK);
    commandTable[CLIENT_COMMAND_GETCREATURERANK] = static_cast<CommandHandler>(&ClientScriptCommand::GETCREATURERANK);
    commandTable[CLIENT_COMMAND_GETMONEY] = static_cast<CommandHandler>(&ClientScriptCommand::GETMONEY);
    commandTable[CLIENT_COMMAND_GETNEARESTOBJECTBYTAG] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETNEARESTOBJECTBYTAG);
    commandTable[CLIENT_COMMAND_GETNEARESTOBJECT] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETNEARESTOBJECTBYTAG);
    commandTable[CLIENT_COMMAND_GETNEARESTOBJECTBYGROUP] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETNEARESTOBJECTBYTAG);
    commandTable[CLIENT_COMMAND_GETNEARESTOBJECTBYHOSTILITY] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETNEARESTOBJECTBYTAG);
    commandTable[CLIENT_COMMAND_GETNEARESTOBJECTTOLOCATION] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETNEARESTOBJECTBYTAG);
    commandTable[CLIENT_COMMAND_GETOBJECTVISIBILITY] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETOBJECTVISIBILITY);
    commandTable[CLIENT_COMMAND_GETVISUALEFFECTID] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETVISUALEFFECTID);
    commandTable[CLIENT_COMMAND_FIREPROJECTILETOPOSITION] =
        static_cast<CommandHandler>(&ClientScriptCommand::FIREPROJECTILE);
    commandTable[CLIENT_COMMAND_FIREPROJECTILEATOBJECT] =
        static_cast<CommandHandler>(&ClientScriptCommand::FIREPROJECTILE);
    commandTable[CLIENT_COMMAND_SETTACTICENTRY] = static_cast<CommandHandler>(&ClientScriptCommand::SETTACTICENTRY);
    commandTable[CLIENT_COMMAND_SETNUMTACTICS] = static_cast<CommandHandler>(&ClientScriptCommand::SETNUMTACTICS);
    commandTable[CLIENT_COMMAND_SETPRIMARYCONTROLLED] =
        static_cast<CommandHandler>(&ClientScriptCommand::SETPRIMARYCONTROLLED);
    commandTable[CLIENT_COMMAND_GETCREATUREBODYBAG] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETCREATUREBODYBAG);
    commandTable[CLIENT_COMMAND_GETOBJECTSINAREA] = static_cast<CommandHandler>(&ClientScriptCommand::GETOBJECTSINAREA);
    commandTable[CLIENT_COMMAND_GETOBJECTTYPE] = static_cast<CommandHandler>(&ClientScriptCommand::GETOBJECTTYPE);
    commandTable[CLIENT_COMMAND_GETOBJECTINTERACTIVE] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETOBJECTACTIVE);
    commandTable[CLIENT_COMMAND_GETPLACEABLEBASETYPE] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETPLACEABLEBASETYPE);
    commandTable[CLIENT_COMMAND_GETBASEITEMTYPE] = static_cast<CommandHandler>(&ClientScriptCommand::GETBASEITEMTYPE);
    commandTable[CLIENT_COMMAND_GETCREATURETREASURECATEGORY] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETCREATURETREASURECATEGORY);
    commandTable[CLIENT_COMMAND_GETPLACEABLETREASURECATEGORY] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETPLACEABLETREASURECATEGORY);
    commandTable[CLIENT_COMMAND_GETITEMVALUE] = static_cast<CommandHandler>(&ClientScriptCommand::GETITEMVALUE);
    commandTable[CLIENT_COMMAND_GETCREATURERACIALTYPE] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETCREATURERACIALTYPE);
    commandTable[CLIENT_COMMAND_GETHASACHIEVEMENTBYID] =
        static_cast<CommandHandler>(&ClientScriptCommand::GETHASACHIEVEMENTBYID);
}

// From
// src/Scripting/0x006DBC50_CClientVirtualMachineCommands_CopyGameDefinedStructure.cpp
// Client VM counterpart of CVirtualMachineCommands::CopyGameDefinedStructure (0x00674AF0),
// omitting the Location (type 1) branch; type 5 (Player) returns source unchanged.
// FUNCTION: 0x006DBC50
void *CClientVirtualMachineCommands::CopyGameDefinedStructure(int structureType, void *source)
{
    if (structureType == 0)
    {
        if (source != 0)
        {
            return new CScriptEvent(*static_cast<CScriptEvent *>(source));
        }
    }
    else if (structureType == 2)
    {
        if (source != 0)
        {
            CSCommandHandler *h = g_clientExoApp->aiMaster->commandHandler;
            if (h != 0)
            {
                Command *c = h->pool.AcquireAndInit();
                c->CopyFrom(static_cast<const Command *>(source));
                return c;
            }
        }
    }
    else
    {
        if (structureType != 3 && structureType != 4)
        {
            return structureType == 5 ? source : 0;
        }
        if (source != 0)
        {
            return new CGameEffect(*static_cast<CGameEffect *>(source));
        }
    }
    return 0;
}

// FUNCTION: 0x00AD15D0 `dynamic initializer for 's_registerRunScript''
static Console::TemplateFunctionRegistrar s_registerRunScript(Console::Command_RunScript, L"runscript");

// FUNCTION: 0x00AD1640 `dynamic initializer for 'DAT_00c35868''
MapWithDescriptor DAT_00c35868((LocString()));
// FUNCTION: 0x00AD1670 `dynamic initializer for 'DAT_00c358a0''
MapWithDescriptor DAT_00c358a0((LocString()));
// FUNCTION: 0x00AD16A0 `dynamic initializer for 'DAT_00c358d8''
MapWithDescriptor DAT_00c358d8((LocString()));
// FUNCTION: 0x00AD16D0 `dynamic initializer for 'DAT_00c35910''
MapWithDescriptor DAT_00c35910((LocString()));

// FUNCTION: 0x00AD7240 `dynamic atexit destructor for 'DAT_00c35868''
// FUNCTION: 0x00AD7250 `dynamic atexit destructor for 'DAT_00c358a0''
// FUNCTION: 0x00AD7260 `dynamic atexit destructor for 'DAT_00c358d8''
// FUNCTION: 0x00AD7270 `dynamic atexit destructor for 'DAT_00c35910''
