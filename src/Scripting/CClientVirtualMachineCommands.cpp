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
#include "Stub.h"

#include "Clock.h"

// From
// src/Scripting/0x006D2790_CClientVirtualMachineCommands_ExecuteCommand.cpp
// FUNCTION: 0x006D2790
int CClientVirtualMachineCommands::ExecuteCommand(int commandId, int parameterCount)
{
    if (commandId < 0xac && commandTable[commandId] != 0)
    {
        Clock::Microseconds();
        return ((int(__thiscall *)(void *, int, int))commandTable[commandId])(this, commandId, parameterCount);
    }
    return -0x282;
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

// From src/Scripting/0x006D84B0_CClientVirtualMachineCommands_ReportMessage.cpp
// FUNCTION: 0x006D84B0
void CClientVirtualMachineCommands::ReportMessage(void *text)
{
    if (((ECBase::ECString *)text)->size() != 0)
    {
        g_clientExoApp->clientAIMaster->AppendCommaText(*(ECBase::ECString *)text);
    }
}

bool IsLogSuppressed();

// From
// src/Scripting/0x006D9900_CClientVirtualMachineCommands_LogScriptOutput.cpp
// FUNCTION: 0x006D9900
void CClientVirtualMachineCommands::LogScriptOutput(void *message, int logChannel)
{
    ECBase::ECString text;
    text = "Client Script Output \t";
    text.append(*(const ECBase::ECString *)message);
    IsLogSuppressed();
    if (EngineServices::Get() != 0)
    {
        ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\cvirtualmachinecommands.cpp", 0x55c, 0x13, L"%ls",
                   text.c_str());
    }
}

// From
// src/Scripting/0x006D9E10_CClientVirtualMachineCommands_PopCreaturePropertyValue.cpp
// FUNCTION: 0x006D9E10
int __stdcall CClientVirtualMachineCommands::PopCreaturePropertyValue(void *out)
{
    unsigned int objectId;
    int level;
    int type;
    if (!g_VirtualMachine->StackPopObject((int *)(&objectId)))
        return -0x27f;
    if (!g_VirtualMachine->StackPopInteger(&level))
        return -0x27f;
    type = 1;
    if (!g_VirtualMachine->StackPopInteger(&type))
        return -0x27f;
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
        *(float *)out = p->properties.GetTotal(level);
        return 0;
    }
    case 2: {
        CCCreatureStats *p = attr->Get();
        *(float *)out = p->properties.GetBase(level);
        return 0;
    }
    case 3: {
        CCCreatureStats *p = attr->Get();
        *(float *)out = p->properties.GetCurrent(level);
        return 0;
    }
    case 4: {
        CCCreatureStats *p = attr->Get();
        *(float *)out = p->properties.GetModifier(level);
        return 0;
    }
    }
    return 0;
}

// From src/Scripting/0x006DA1F0_CClientVirtualMachineCommands_AddCommand.cpp
// FUNCTION: 0x006DA1F0
int __stdcall CClientVirtualMachineCommands::AddCommand(int a, int paramCount)
{
    int value = 0;
    Command *local_14 = 0;
    int local_10 = -1;
    CSCommandHandler *pCVar1 = g_clientExoApp->aiMaster->commandHandler;
    unsigned int local_c;
    int local_8;
    int local_4;

    if (g_VirtualMachine->StackPopObject((int *)&local_c) == 0)
    {
        return -0x27f;
    }
    if (g_VirtualMachine->StackPopEngineStructure(2, (void **)(&local_14)) == 0)
    {
        return -0x27f;
    }
    if (g_VirtualMachine->StackPopInteger(&local_4) == 0)
    {
        return -0x27f;
    }
    if (g_VirtualMachine->StackPopInteger(&local_8) == 0)
    {
        return -0x27f;
    }
    if (paramCount > 4 && g_VirtualMachine->StackPopInteger(&local_10) == 0)
    {
        return -0x27f;
    }
    CCObject *obj = g_clientExoApp->GetObjectById(local_c);
    if (obj == 0 || local_14 == 0)
    {
        if (pCVar1 != 0 && local_14 != 0)
        {
            pCVar1->pool.Release(&local_14);
        }
    }
    else
    {
        local_14->isStatic = local_8;
        value = obj->AddCommand(local_14, local_4, local_10);
    }
    return (g_VirtualMachine->StackPushInteger(value) != 0) ? 0 : -0x27e;
}

// From
// src/Scripting/0x006DBC50_CClientVirtualMachineCommands_CopyGameDefinedStructure.cpp
// FUNCTION: 0x006DBC50
void *CClientVirtualMachineCommands::CopyGameDefinedStructure(int structureType, void *source)
{
    if (structureType == 0)
    {
        if (source != 0)
        {
            return new CScriptEvent(*(CScriptEvent *)source);
        }
    }
    else if (structureType == 2)
    {
        if (source != 0)
        {
            CSCommandHandler *h = g_clientExoApp->aiMaster->commandHandler;
            if (h != 0)
            {
                Command *c = static_cast<CommandPool *>(&h->pool)->AllocateCommand();
                c->CopyFrom((const Command *)source);
                return c;
            }
        }
    }
    else
    {
        if (structureType != 3 && structureType != 4)
        {
            return (void *)((structureType != 5) - 1 & (unsigned)source);
        }
        if (source != 0)
        {
            return new CGameEffect(*(CGameEffect *)source);
        }
    }
    return 0;
}

// From
// src/Scripting/0x006DB420_CClientVirtualMachineCommands_InitializeCommands.cpp

// FUNCTION: 0x006DB420
void CClientVirtualMachineCommands::InitializeCommands()
{
    commandTable = (void **)::operator new(0x2b0);
    int i = 0;
    do
    {
        *(int *)(reinterpret_cast<char *>(commandTable) + i) = 0;
        i += 4;
    } while (i < 0x2b0);

    commandTable[0] = HandlerAddress(&ClientScriptCommand::CONSOLECOMMAND);
    commandTable[1] = HandlerAddress(&ClientScriptCommand::ISCAMPAIGNLOADED);
    commandTable[3] = HandlerAddress(&ClientScriptCommand::PERFORMWALKTO);
    commandTable[2] = HandlerAddress(&ClientScriptCommand::SHUTDOWN);
    commandTable[4] = HandlerAddress(&ClientScriptCommand::VECTOR);
    commandTable[5] = HandlerAddress(&ClientScriptCommand::EQUIPITEM);
    commandTable[6] = HandlerAddress(&ClientScriptCommand::UNEQUIPITEM);
    commandTable[7] = HandlerAddress(&ClientScriptCommand::GETITEMINEQUIPSLOT);
    commandTable[8] = HandlerAddress(&ClientScriptCommand::PRINTTOLOG);
    commandTable[9] = HandlerAddress(&ClientScriptCommand::ASSERT);
    commandTable[10] = HandlerAddress(&ClientScriptCommand::SETWAITTIMEOUT);
    commandTable[0xb] = HandlerAddress(&ClientScriptCommand::GETSELECTEDCHARACTER);
    commandTable[0xc] = HandlerAddress(&ClientScriptCommand::GETCONTROLLEDCHARACER);
    commandTable[0xd] = HandlerAddress(&ClientScriptCommand::GETISOBJECTVALID);
    commandTable[0xe] = HandlerAddress(&ClientScriptCommand::GETPOSITION);
    commandTable[0xf] = HandlerAddress(&ClientScriptCommand::GETOBJECTBYTAG);
    commandTable[0x10] = HandlerAddress(&ClientScriptCommand::GETDISTANCEBETWEENOBJECTS);
    commandTable[0x11] = HandlerAddress(&ClientScriptCommand::GETCURRENTANIMATION);
    commandTable[0x2b] = HandlerAddress(&ClientScriptCommand::SETANIMATION);
    commandTable[0x2c] = HandlerAddress(&ClientScriptCommand::PLAYFIREANDFORGETANIMATION);
    commandTable[0x2d] = HandlerAddress(&ClientScriptCommand::GETANIMATIONLENGTH);
    commandTable[0x2e] = HandlerAddress(&ClientScriptCommand::GETANIMATIONEVENTTIME);
    commandTable[0x12] = HandlerAddress(&ClientScriptCommand::PERFORMUSEOBJECT);
    commandTable[0x13] = HandlerAddress(&ClientScriptCommand::PRINTTOLOGANDFLUSH);
    commandTable[0x14] = HandlerAddress(&ClientScriptCommand::EXIT);
    commandTable[0x15] = HandlerAddress(&ClientScriptCommand::STRINGTOINT);
    commandTable[0x16] = HandlerAddress(&ClientScriptCommand::PERFORMATTACK);
    commandTable[0x17] = HandlerAddress(&ClientScriptCommand::GETCURRENTHEALTH);
    commandTable[0x18] = HandlerAddress(&ClientScriptCommand::GETARMOUR);
    commandTable[0x19] = HandlerAddress(&ClientScriptCommand::GETISDEAD);
    commandTable[0x1a] = HandlerAddress(&ClientScriptCommand::PERFORMABILITY);
    commandTable[0x1b] = HandlerAddress(&ClientScriptCommand::INTTOSTRING);
    commandTable[0x1c] = HandlerAddress(&ClientScriptCommand::PRINTTOCONSOLE);
    commandTable[0x1d] = HandlerAddress(&ClientScriptCommand::GETINTTOKEN);
    commandTable[0x1e] = HandlerAddress(&ClientScriptCommand::GETFLOATTOKEN);
    commandTable[0x1f] = HandlerAddress(&ClientScriptCommand::GETSTRINGTOKEN);
    commandTable[0x20] = HandlerAddress(&ClientScriptCommand::SETINTTOKEN);
    commandTable[0x21] = HandlerAddress(&ClientScriptCommand::SETFLOATTOKEN);
    commandTable[0x22] = HandlerAddress(&ClientScriptCommand::SETSTRINGTOKEN);
    commandTable[0x23] = HandlerAddress(&ClientScriptCommand::GETPARTYSIZE);
    commandTable[0x25] = HandlerAddress(&ClientScriptCommand::PROBE);
    commandTable[0x26] = HandlerAddress(&ClientScriptCommand::INTTOFLOAT);
    commandTable[0x27] = HandlerAddress(&ClientScriptCommand::FLOATTOINT);
    commandTable[0x28] = HandlerAddress(&ClientScriptCommand::PERFORMDIALOG);
    commandTable[0x29] = HandlerAddress(&ClientScriptCommand::PRINTTOLOGWINDOW);
    commandTable[0x2a] = HandlerAddress(&ClientScriptCommand::SENDDIALOGREPLY);
    commandTable[0x2f] = HandlerAddress(&ClientScriptCommand::SETCOMBATSTATE);
    commandTable[0x30] = HandlerAddress(&ClientScriptCommand::GETAREANAME);
    commandTable[0x31] = HandlerAddress(&ClientScriptCommand::VECTORTOSTRING);
    commandTable[0x32] = HandlerAddress(&ClientScriptCommand::ISINDIALOG);
    commandTable[0x33] = HandlerAddress(&ClientScriptCommand::GETSTRINGLENGTH);
    commandTable[0x34] = HandlerAddress(&ClientScriptCommand::SUBSTRING);
    commandTable[0x35] = HandlerAddress(&ClientScriptCommand::GETCOMBATSTATE);
    commandTable[0x36] = HandlerAddress(&ClientScriptCommand::GETWAITUNTILRESULT);
    commandTable[0x37] = HandlerAddress(&ClientScriptCommand::GET2DARESOURCE);
    commandTable[0x38] = HandlerAddress(&ClientScriptCommand::GET2DASTRING);
    commandTable[0x39] = HandlerAddress(&ClientScriptCommand::GET2DAINT);
    commandTable[0x3a] = HandlerAddress(&ClientScriptCommand::GET2DAFLOAT);
    commandTable[0x3b] = HandlerAddress(&ClientScriptCommand::GET2DAROWS);
    commandTable[0x3c] = HandlerAddress(&ClientScriptCommand::GET2DACOLUMNS);
    commandTable[0x3d] = HandlerAddress(&ClientScriptCommand::FLOATTOSTRING);
    commandTable[0x3e] = HandlerAddress(&ClientScriptCommand::GETARRAYSIZE);
    commandTable[0x3f] = HandlerAddress(&ClientScriptCommand::RANDOM);
    commandTable[0x40] = HandlerAddress(&ClientScriptCommand::GETISVISIBLE);
    commandTable[0x41] = HandlerAddress(&ClientScriptCommand::SQRT);
    commandTable[0x42] = HandlerAddress(&ClientScriptCommand::GETROOMID);
    commandTable[0x43] = HandlerAddress(&ClientScriptCommand::GETROOMVISIBILITY);
    commandTable[0x44] = HandlerAddress(&ClientScriptCommand::GETTIME);
    commandTable[0x47] = HandlerAddress(&ClientScriptCommand::ISHOSTILETOPLAYER);
    commandTable[0x46] = HandlerAddress(&ClientScriptCommand::GETOBJECTTAG);
    commandTable[0x48] = HandlerAddress(&ClientScriptCommand::GETISLEVELLOADED);
    commandTable[0x49] = HandlerAddress(&ClientScriptCommand::GETEFFECTS);
    commandTable[0x4a] = HandlerAddress(&ClientScriptCommand::GETEFFECTS);
    commandTable[0x4b] = HandlerAddress(&ClientScriptCommand::GETACTIVEWEAPONSET);
    commandTable[0x4c] = HandlerAddress(&ClientScriptCommand::SWITCHWEAPONSET);
    commandTable[0x4d] = HandlerAddress(&ClientScriptCommand::PERFORMLOOTOBJECT);
    commandTable[0x4e] = HandlerAddress(&ClientScriptCommand::GUIPRINTHIERARCHY);
    commandTable[0x4f] = HandlerAddress(&ClientScriptCommand::GUIFINDELEMENT);
    commandTable[0x50] = HandlerAddress(&ClientScriptCommand::GUICALLFUNCTION);
    commandTable[0x51] = HandlerAddress(&ClientScriptCommand::GETITEMSININVENTORY);
    commandTable[0x52] = HandlerAddress(&ClientScriptCommand::OBJECTTOSTRING);
    commandTable[0x53] = HandlerAddress(&ClientScriptCommand::FINDSUBSTRING);
    commandTable[0x54] = HandlerAddress(&ClientScriptCommand::GETMODULE);
    commandTable[0x55] = HandlerAddress(&ClientScriptCommand::STRINGUPPERCASE);
    commandTable[0x56] = HandlerAddress(&ClientScriptCommand::STRINGUPPERCASE);
    commandTable[0x57] = HandlerAddress(&ClientScriptCommand::GETLOCALSTRING);
    commandTable[0x58] = HandlerAddress(&ClientScriptCommand::SETLOCALSTRING);
    commandTable[0x59] = HandlerAddress(&ClientScriptCommand::GETLOCALSTRING);
    commandTable[0x5a] = HandlerAddress(&ClientScriptCommand::SETLOCALSTRING);
    commandTable[0x5b] = HandlerAddress(&ClientScriptCommand::GETLOCALSTRING);
    commandTable[0x5c] = HandlerAddress(&ClientScriptCommand::SETLOCALSTRING);
    commandTable[0x5d] = HandlerAddress(&ClientScriptCommand::SENDTPMMESSAGE);
    commandTable[0x5e] = HandlerAddress(&ClientScriptCommand::GETOBJECTACTIVE);
    commandTable[0x5f] = HandlerAddress(&ClientScriptCommand::SETOBJECTACTIVE);
    commandTable[0x60] = HandlerAddress(&ClientScriptCommand::GETPERCEIVEDCREATURELIST);
    commandTable[0x69] = HandlerAddress(&ClientScriptCommand::CLEARPERCEPTIONLIST);
    commandTable[0x6a] = HandlerAddress(&ClientScriptCommand::ISPERCEIVING);
    commandTable[0x61] = HandlerAddress(&ClientScriptCommand::GETCREATUREPROPERTY);
    commandTable[0x62] = HandlerAddress(&ClientScriptCommand::SETCREATUREPROPERTY);
    commandTable[99] = HandlerAddress(&ClientScriptCommand::GETM2DASTRING);
    commandTable[100] = HandlerAddress(&ClientScriptCommand::GETM2DASTRING);
    commandTable[0x65] = HandlerAddress(&ClientScriptCommand::GETM2DASTRING);
    commandTable[0x66] = HandlerAddress(&ClientScriptCommand::GETM2DASTRING);
    commandTable[0x67] = HandlerAddress(&ClientScriptCommand::GETM2DAROWS);
    commandTable[0x68] = HandlerAddress(&ClientScriptCommand::GETM2DACOLUMNS);
    commandTable[0x6b] = HandlerAddress(&ClientScriptCommand::SETORIENTATION);
    commandTable[0x6c] = HandlerAddress(&ClientScriptCommand::GETPOSITION);
    commandTable[0x6d] = HandlerAddress(&ClientScriptCommand::SETORIENTATION);
    commandTable[0x6e] = HandlerAddress(&ClientScriptCommand::GETCURRENTSCRIPTNAME);
    commandTable[0x6f] = HandlerAddress(&ClientScriptCommand::GETRESREF);
    commandTable[0x70] = HandlerAddress(&ClientScriptCommand::GETATTACKTARGET);
    commandTable[0x71] = HandlerAddress(&ClientScriptCommand::GETCOMMANDQUEUESIZE);
    commandTable[0x72] = (void *)CClientVirtualMachineCommands::AddCommand;
    commandTable[0x73] = HandlerAddress(&ClientScriptCommand::COMMANDMOVETOOBJECT);
    commandTable[0x74] = HandlerAddress(&ClientScriptCommand::RANDOMFLOAT);
    commandTable[0x75] = HandlerAddress(&ClientScriptCommand::ISSTRINGEMPTY);
    commandTable[0x76] = HandlerAddress(&ClientScriptCommand::GETOBJECTACTIVE);
    commandTable[0x77] = HandlerAddress(&ClientScriptCommand::SETSTEALTHENABLED);
    commandTable[0x78] = HandlerAddress(&ClientScriptCommand::SETOBJECTTAG);
    commandTable[0x79] = HandlerAddress(&ClientScriptCommand::SETPLACEABLESTATE);
    commandTable[0x7a] = HandlerAddress(&ClientScriptCommand::INTRIGGER);
    commandTable[0x7b] = HandlerAddress(&ClientScriptCommand::CHECKLINEOFSIGHTOBJECT);
    commandTable[0x7c] = HandlerAddress(&ClientScriptCommand::ADDABILITY);
    commandTable[0x7d] = HandlerAddress(&ClientScriptCommand::ADDABILITY);
    commandTable[0x7e] = HandlerAddress(&ClientScriptCommand::GETPLACEABLESTATE);
    commandTable[0x7f] = HandlerAddress(&ClientScriptCommand::GETOBJECTACTIVE);
    commandTable[0x80] = HandlerAddress(&ClientScriptCommand::GETEFFECTID);
    commandTable[0x81] = HandlerAddress(&ClientScriptCommand::ISEFFECTVALID);
    commandTable[0x82] = HandlerAddress(&ClientScriptCommand::GETREMAININGCOOLDOWN);
    commandTable[0x83] = HandlerAddress(&ClientScriptCommand::GETCREATUREGORELEVEL);
    commandTable[0x84] = HandlerAddress(&ClientScriptCommand::STRINGTOFLOAT);
    commandTable[0x85] = HandlerAddress(&ClientScriptCommand::GETHERO);
    commandTable[0x86] = HandlerAddress(&ClientScriptCommand::GETATTACKTARGET);
    commandTable[0x87] = HandlerAddress(&ClientScriptCommand::ENGINE_SETIMMORTAL);
    commandTable[0x88] = HandlerAddress(&ClientScriptCommand::COS);
    commandTable[0x89] = HandlerAddress(&ClientScriptCommand::SIN);
    commandTable[0x8a] = HandlerAddress(&ClientScriptCommand::TAN);
    commandTable[0x8b] = HandlerAddress(&ClientScriptCommand::ACOS);
    commandTable[0x8c] = HandlerAddress(&ClientScriptCommand::ASIN);
    commandTable[0x8d] = HandlerAddress(&ClientScriptCommand::ATAN);
    commandTable[0x8e] = HandlerAddress(&ClientScriptCommand::GETPARTYLIST);
    commandTable[0x8f] = HandlerAddress(&ClientScriptCommand::GETITEMMATERIALTYPE);
    commandTable[0x90] = HandlerAddress(&ClientScriptCommand::DOAREATRANSITION);
    commandTable[0x91] = HandlerAddress(&ScriptCommand::OPENITEMUPGRADEGUI);
    commandTable[0x92] = HandlerAddress(&ClientScriptCommand::GETPLACEABLETREASURERANK);
    commandTable[0x93] = HandlerAddress(&ClientScriptCommand::GETCREATURERANK);
    commandTable[0x94] = HandlerAddress(&ClientScriptCommand::GETMONEY);
    commandTable[0x95] = HandlerAddress(&ClientScriptCommand::GETNEARESTOBJECTBYTAG);
    commandTable[0x96] = HandlerAddress(&ClientScriptCommand::GETNEARESTOBJECTBYTAG);
    commandTable[0x97] = HandlerAddress(&ClientScriptCommand::GETNEARESTOBJECTBYTAG);
    commandTable[0x98] = HandlerAddress(&ClientScriptCommand::GETNEARESTOBJECTBYTAG);
    commandTable[0x99] = HandlerAddress(&ClientScriptCommand::GETNEARESTOBJECTBYTAG);
    commandTable[0x9a] = HandlerAddress(&ClientScriptCommand::GETOBJECTVISIBILITY);
    commandTable[0x9b] = HandlerAddress(&ClientScriptCommand::GETVISUALEFFECTID);
    commandTable[0x9c] = HandlerAddress(&ClientScriptCommand::FIREPROJECTILE);
    commandTable[0x9d] = HandlerAddress(&ClientScriptCommand::FIREPROJECTILE);
    commandTable[0x9e] = HandlerAddress(&ClientScriptCommand::SETTACTICENTRY);
    commandTable[0x9f] = HandlerAddress(&ClientScriptCommand::SETNUMTACTICS);
    commandTable[0xa0] = HandlerAddress(&ClientScriptCommand::SETPRIMARYCONTROLLED);
    commandTable[0xa1] = HandlerAddress(&ClientScriptCommand::GETCREATUREBODYBAG);
    commandTable[0xa2] = HandlerAddress(&ClientScriptCommand::GETOBJECTSINAREA);
    commandTable[0xa3] = HandlerAddress(&ClientScriptCommand::GETOBJECTTYPE);
    commandTable[0xa4] = HandlerAddress(&ClientScriptCommand::GETOBJECTACTIVE);
    commandTable[0xa5] = HandlerAddress(&ClientScriptCommand::GETPLACEABLEBASETYPE);
    commandTable[0xa6] = HandlerAddress(&ClientScriptCommand::GETBASEITEMTYPE);
    commandTable[0xa7] = HandlerAddress(&ClientScriptCommand::GETCREATURETREASURECATEGORY);
    commandTable[0xa8] = HandlerAddress(&ClientScriptCommand::GETPLACEABLETREASURECATEGORY);
    commandTable[0xa9] = HandlerAddress(&ClientScriptCommand::GETITEMVALUE);
    commandTable[0xaa] = HandlerAddress(&ClientScriptCommand::GETCREATURERACIALTYPE);
    commandTable[0xab] = HandlerAddress(&ClientScriptCommand::GETHASACHIEVEMENTBYID);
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

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
int CClientVirtualMachineCommands::SendToDebugger(void *, int)
{
}
#pragma warning(pop)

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

#include "CTlkTable.h"
extern CTlkTable *g_tlkTable;
extern const bool DAT_00AF1110;

static __forceinline void GetText(CTlkTable *table, int id, ECBase::ECString *out)
{
    table->tlkFlag = DAT_00AF1110;
    table->GetString(id, out, 0);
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
