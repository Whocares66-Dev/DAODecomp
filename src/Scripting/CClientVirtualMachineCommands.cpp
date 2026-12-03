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
        return (this->*commandTable[commandId])(commandId, parameterCount);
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

// From
// src/Scripting/0x006D9900_CClientVirtualMachineCommands_LogScriptOutput.cpp
// FUNCTION: 0x006D9900
void CClientVirtualMachineCommands::LogScriptOutput(void *message, int logChannel)
{
    ECBase::ECString text;
    text = "Client Script Output \t";
    text.append(*(const ECBase::ECString *)message);
    Stub::ReturnFalse();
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
int CClientVirtualMachineCommands::AddCommand(int commandId, int paramCount)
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
            pCVar1->pool.Release(reinterpret_cast<unsigned int *>(&local_14));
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
                Command *c = (Command *)h->pool.AllocateCommand();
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
    commandTable = (CommandHandler *)::operator new(0x2b0);
    int i = 0;
    do
    {
        *(int *)(reinterpret_cast<char *>(commandTable) + i) = 0;
        i += 4;
    } while (i < 0x2b0);

    commandTable[0] = static_cast<CommandHandler>(&ClientScriptCommand::CONSOLECOMMAND);
    commandTable[1] = static_cast<CommandHandler>(&ClientScriptCommand::ISCAMPAIGNLOADED);
    commandTable[3] = static_cast<CommandHandler>(&ClientScriptCommand::PERFORMWALKTO);
    commandTable[2] = static_cast<CommandHandler>(&ClientScriptCommand::SHUTDOWN);
    commandTable[4] = static_cast<CommandHandler>(&ClientScriptCommand::VECTOR);
    commandTable[5] = static_cast<CommandHandler>(&ClientScriptCommand::EQUIPITEM);
    commandTable[6] = static_cast<CommandHandler>(&ClientScriptCommand::UNEQUIPITEM);
    commandTable[7] = static_cast<CommandHandler>(&ClientScriptCommand::GETITEMINEQUIPSLOT);
    commandTable[8] = static_cast<CommandHandler>(&ClientScriptCommand::PRINTTOLOG);
    commandTable[9] = static_cast<CommandHandler>(&ClientScriptCommand::ASSERT);
    commandTable[10] = static_cast<CommandHandler>(&ClientScriptCommand::SETWAITTIMEOUT);
    commandTable[0xb] = static_cast<CommandHandler>(&ClientScriptCommand::GETSELECTEDCHARACTER);
    commandTable[0xc] = static_cast<CommandHandler>(&ClientScriptCommand::GETCONTROLLEDCHARACER);
    commandTable[0xd] = static_cast<CommandHandler>(&ClientScriptCommand::GETISOBJECTVALID);
    commandTable[0xe] = static_cast<CommandHandler>(&ClientScriptCommand::GETPOSITION);
    commandTable[0xf] = static_cast<CommandHandler>(&ClientScriptCommand::GETOBJECTBYTAG);
    commandTable[0x10] = static_cast<CommandHandler>(&ClientScriptCommand::GETDISTANCEBETWEENOBJECTS);
    commandTable[0x11] = static_cast<CommandHandler>(&ClientScriptCommand::GETCURRENTANIMATION);
    commandTable[0x2b] = static_cast<CommandHandler>(&ClientScriptCommand::SETANIMATION);
    commandTable[0x2c] = static_cast<CommandHandler>(&ClientScriptCommand::PLAYFIREANDFORGETANIMATION);
    commandTable[0x2d] = static_cast<CommandHandler>(&ClientScriptCommand::GETANIMATIONLENGTH);
    commandTable[0x2e] = static_cast<CommandHandler>(&ClientScriptCommand::GETANIMATIONEVENTTIME);
    commandTable[0x12] = static_cast<CommandHandler>(&ClientScriptCommand::PERFORMUSEOBJECT);
    commandTable[0x13] = static_cast<CommandHandler>(&ClientScriptCommand::PRINTTOLOGANDFLUSH);
    commandTable[0x14] = static_cast<CommandHandler>(&ClientScriptCommand::EXIT);
    commandTable[0x15] = static_cast<CommandHandler>(&ClientScriptCommand::STRINGTOINT);
    commandTable[0x16] = static_cast<CommandHandler>(&ClientScriptCommand::PERFORMATTACK);
    commandTable[0x17] = static_cast<CommandHandler>(&ClientScriptCommand::GETCURRENTHEALTH);
    commandTable[0x18] = static_cast<CommandHandler>(&ClientScriptCommand::GETARMOUR);
    commandTable[0x19] = static_cast<CommandHandler>(&ClientScriptCommand::GETISDEAD);
    commandTable[0x1a] = static_cast<CommandHandler>(&ClientScriptCommand::PERFORMABILITY);
    commandTable[0x1b] = static_cast<CommandHandler>(&ClientScriptCommand::INTTOSTRING);
    commandTable[0x1c] = static_cast<CommandHandler>(&ClientScriptCommand::PRINTTOCONSOLE);
    commandTable[0x1d] = static_cast<CommandHandler>(&ClientScriptCommand::GETINTTOKEN);
    commandTable[0x1e] = static_cast<CommandHandler>(&ClientScriptCommand::GETFLOATTOKEN);
    commandTable[0x1f] = static_cast<CommandHandler>(&ClientScriptCommand::GETSTRINGTOKEN);
    commandTable[0x20] = static_cast<CommandHandler>(&ClientScriptCommand::SETINTTOKEN);
    commandTable[0x21] = static_cast<CommandHandler>(&ClientScriptCommand::SETFLOATTOKEN);
    commandTable[0x22] = static_cast<CommandHandler>(&ClientScriptCommand::SETSTRINGTOKEN);
    commandTable[0x23] = static_cast<CommandHandler>(&ClientScriptCommand::GETPARTYSIZE);
    commandTable[0x25] = static_cast<CommandHandler>(&ClientScriptCommand::PROBE);
    commandTable[0x26] = static_cast<CommandHandler>(&ClientScriptCommand::INTTOFLOAT);
    commandTable[0x27] = static_cast<CommandHandler>(&ClientScriptCommand::FLOATTOINT);
    commandTable[0x28] = static_cast<CommandHandler>(&ClientScriptCommand::PERFORMDIALOG);
    commandTable[0x29] = static_cast<CommandHandler>(&ClientScriptCommand::PRINTTOLOGWINDOW);
    commandTable[0x2a] = static_cast<CommandHandler>(&ClientScriptCommand::SENDDIALOGREPLY);
    commandTable[0x2f] = static_cast<CommandHandler>(&ClientScriptCommand::SETCOMBATSTATE);
    commandTable[0x30] = static_cast<CommandHandler>(&ClientScriptCommand::GETAREANAME);
    commandTable[0x31] = static_cast<CommandHandler>(&ClientScriptCommand::VECTORTOSTRING);
    commandTable[0x32] = static_cast<CommandHandler>(&ClientScriptCommand::ISINDIALOG);
    commandTable[0x33] = static_cast<CommandHandler>(&ClientScriptCommand::GETSTRINGLENGTH);
    commandTable[0x34] = static_cast<CommandHandler>(&ClientScriptCommand::SUBSTRING);
    commandTable[0x35] = static_cast<CommandHandler>(&ClientScriptCommand::GETCOMBATSTATE);
    commandTable[0x36] = static_cast<CommandHandler>(&ClientScriptCommand::GETWAITUNTILRESULT);
    commandTable[0x37] = static_cast<CommandHandler>(&ClientScriptCommand::GET2DARESOURCE);
    commandTable[0x38] = static_cast<CommandHandler>(&ClientScriptCommand::GET2DASTRING);
    commandTable[0x39] = static_cast<CommandHandler>(&ClientScriptCommand::GET2DAINT);
    commandTable[0x3a] = static_cast<CommandHandler>(&ClientScriptCommand::GET2DAFLOAT);
    commandTable[0x3b] = static_cast<CommandHandler>(&ClientScriptCommand::GET2DAROWS);
    commandTable[0x3c] = static_cast<CommandHandler>(&ClientScriptCommand::GET2DACOLUMNS);
    commandTable[0x3d] = static_cast<CommandHandler>(&ClientScriptCommand::FLOATTOSTRING);
    commandTable[0x3e] = static_cast<CommandHandler>(&ClientScriptCommand::GETARRAYSIZE);
    commandTable[0x3f] = static_cast<CommandHandler>(&ClientScriptCommand::RANDOM);
    commandTable[0x40] = static_cast<CommandHandler>(&ClientScriptCommand::GETISVISIBLE);
    commandTable[0x41] = static_cast<CommandHandler>(&ClientScriptCommand::SQRT);
    commandTable[0x42] = static_cast<CommandHandler>(&ClientScriptCommand::GETROOMID);
    commandTable[0x43] = static_cast<CommandHandler>(&ClientScriptCommand::GETROOMVISIBILITY);
    commandTable[0x44] = static_cast<CommandHandler>(&ClientScriptCommand::GETTIME);
    commandTable[0x47] = static_cast<CommandHandler>(&ClientScriptCommand::ISHOSTILETOPLAYER);
    commandTable[0x46] = static_cast<CommandHandler>(&ClientScriptCommand::GETOBJECTTAG);
    commandTable[0x48] = static_cast<CommandHandler>(&ClientScriptCommand::GETISLEVELLOADED);
    commandTable[0x49] = static_cast<CommandHandler>(&ClientScriptCommand::GETEFFECTS);
    commandTable[0x4a] = static_cast<CommandHandler>(&ClientScriptCommand::GETEFFECTS);
    commandTable[0x4b] = static_cast<CommandHandler>(&ClientScriptCommand::GETACTIVEWEAPONSET);
    commandTable[0x4c] = static_cast<CommandHandler>(&ClientScriptCommand::SWITCHWEAPONSET);
    commandTable[0x4d] = static_cast<CommandHandler>(&ClientScriptCommand::PERFORMLOOTOBJECT);
    commandTable[0x4e] = static_cast<CommandHandler>(&ClientScriptCommand::GUIPRINTHIERARCHY);
    commandTable[0x4f] = static_cast<CommandHandler>(&ClientScriptCommand::GUIFINDELEMENT);
    commandTable[0x50] = static_cast<CommandHandler>(&ClientScriptCommand::GUICALLFUNCTION);
    commandTable[0x51] = static_cast<CommandHandler>(&ClientScriptCommand::GETITEMSININVENTORY);
    commandTable[0x52] = static_cast<CommandHandler>(&ClientScriptCommand::OBJECTTOSTRING);
    commandTable[0x53] = static_cast<CommandHandler>(&ClientScriptCommand::FINDSUBSTRING);
    commandTable[0x54] = static_cast<CommandHandler>(&ClientScriptCommand::GETMODULE);
    commandTable[0x55] = static_cast<CommandHandler>(&ClientScriptCommand::STRINGUPPERCASE);
    commandTable[0x56] = static_cast<CommandHandler>(&ClientScriptCommand::STRINGUPPERCASE);
    commandTable[0x57] = static_cast<CommandHandler>(&ClientScriptCommand::GETLOCALSTRING);
    commandTable[0x58] = static_cast<CommandHandler>(&ClientScriptCommand::SETLOCALSTRING);
    commandTable[0x59] = static_cast<CommandHandler>(&ClientScriptCommand::GETLOCALSTRING);
    commandTable[0x5a] = static_cast<CommandHandler>(&ClientScriptCommand::SETLOCALSTRING);
    commandTable[0x5b] = static_cast<CommandHandler>(&ClientScriptCommand::GETLOCALSTRING);
    commandTable[0x5c] = static_cast<CommandHandler>(&ClientScriptCommand::SETLOCALSTRING);
    commandTable[0x5d] = static_cast<CommandHandler>(&ClientScriptCommand::SENDTPMMESSAGE);
    commandTable[0x5e] = static_cast<CommandHandler>(&ClientScriptCommand::GETOBJECTACTIVE);
    commandTable[0x5f] = static_cast<CommandHandler>(&ClientScriptCommand::SETOBJECTACTIVE);
    commandTable[0x60] = static_cast<CommandHandler>(&ClientScriptCommand::GETPERCEIVEDCREATURELIST);
    commandTable[0x69] = static_cast<CommandHandler>(&ClientScriptCommand::CLEARPERCEPTIONLIST);
    commandTable[0x6a] = static_cast<CommandHandler>(&ClientScriptCommand::ISPERCEIVING);
    commandTable[0x61] = static_cast<CommandHandler>(&ClientScriptCommand::GETCREATUREPROPERTY);
    commandTable[0x62] = static_cast<CommandHandler>(&ClientScriptCommand::SETCREATUREPROPERTY);
    commandTable[99] = static_cast<CommandHandler>(&ClientScriptCommand::GETM2DASTRING);
    commandTable[100] = static_cast<CommandHandler>(&ClientScriptCommand::GETM2DASTRING);
    commandTable[0x65] = static_cast<CommandHandler>(&ClientScriptCommand::GETM2DASTRING);
    commandTable[0x66] = static_cast<CommandHandler>(&ClientScriptCommand::GETM2DASTRING);
    commandTable[0x67] = static_cast<CommandHandler>(&ClientScriptCommand::GETM2DAROWS);
    commandTable[0x68] = static_cast<CommandHandler>(&ClientScriptCommand::GETM2DACOLUMNS);
    commandTable[0x6b] = static_cast<CommandHandler>(&ClientScriptCommand::SETORIENTATION);
    commandTable[0x6c] = static_cast<CommandHandler>(&ClientScriptCommand::GETPOSITION);
    commandTable[0x6d] = static_cast<CommandHandler>(&ClientScriptCommand::SETORIENTATION);
    commandTable[0x6e] = static_cast<CommandHandler>(&ClientScriptCommand::GETCURRENTSCRIPTNAME);
    commandTable[0x6f] = static_cast<CommandHandler>(&ClientScriptCommand::GETRESREF);
    commandTable[0x70] = static_cast<CommandHandler>(&ClientScriptCommand::GETATTACKTARGET);
    commandTable[0x71] = static_cast<CommandHandler>(&ClientScriptCommand::GETCOMMANDQUEUESIZE);
    commandTable[0x72] = &CClientVirtualMachineCommands::AddCommand;
    commandTable[0x73] = static_cast<CommandHandler>(&ClientScriptCommand::COMMANDMOVETOOBJECT);
    commandTable[0x74] = static_cast<CommandHandler>(&ClientScriptCommand::RANDOMFLOAT);
    commandTable[0x75] = static_cast<CommandHandler>(&ClientScriptCommand::ISSTRINGEMPTY);
    commandTable[0x76] = static_cast<CommandHandler>(&ClientScriptCommand::GETOBJECTACTIVE);
    commandTable[0x77] = static_cast<CommandHandler>(&ClientScriptCommand::SETSTEALTHENABLED);
    commandTable[0x78] = static_cast<CommandHandler>(&ClientScriptCommand::SETOBJECTTAG);
    commandTable[0x79] = static_cast<CommandHandler>(&ClientScriptCommand::SETPLACEABLESTATE);
    commandTable[0x7a] = static_cast<CommandHandler>(&ClientScriptCommand::INTRIGGER);
    commandTable[0x7b] = static_cast<CommandHandler>(&ClientScriptCommand::CHECKLINEOFSIGHTOBJECT);
    commandTable[0x7c] = static_cast<CommandHandler>(&ClientScriptCommand::ADDABILITY);
    commandTable[0x7d] = static_cast<CommandHandler>(&ClientScriptCommand::ADDABILITY);
    commandTable[0x7e] = static_cast<CommandHandler>(&ClientScriptCommand::GETPLACEABLESTATE);
    commandTable[0x7f] = static_cast<CommandHandler>(&ClientScriptCommand::GETOBJECTACTIVE);
    commandTable[0x80] = static_cast<CommandHandler>(&ClientScriptCommand::GETEFFECTID);
    commandTable[0x81] = static_cast<CommandHandler>(&ClientScriptCommand::ISEFFECTVALID);
    commandTable[0x82] = static_cast<CommandHandler>(&ClientScriptCommand::GETREMAININGCOOLDOWN);
    commandTable[0x83] = static_cast<CommandHandler>(&ClientScriptCommand::GETCREATUREGORELEVEL);
    commandTable[0x84] = static_cast<CommandHandler>(&ClientScriptCommand::STRINGTOFLOAT);
    commandTable[0x85] = static_cast<CommandHandler>(&ClientScriptCommand::GETHERO);
    commandTable[0x86] = static_cast<CommandHandler>(&ClientScriptCommand::GETATTACKTARGET);
    commandTable[0x87] = static_cast<CommandHandler>(&ClientScriptCommand::ENGINE_SETIMMORTAL);
    commandTable[0x88] = static_cast<CommandHandler>(&ClientScriptCommand::COS);
    commandTable[0x89] = static_cast<CommandHandler>(&ClientScriptCommand::SIN);
    commandTable[0x8a] = static_cast<CommandHandler>(&ClientScriptCommand::TAN);
    commandTable[0x8b] = static_cast<CommandHandler>(&ClientScriptCommand::ACOS);
    commandTable[0x8c] = static_cast<CommandHandler>(&ClientScriptCommand::ASIN);
    commandTable[0x8d] = static_cast<CommandHandler>(&ClientScriptCommand::ATAN);
    commandTable[0x8e] = static_cast<CommandHandler>(&ClientScriptCommand::GETPARTYLIST);
    commandTable[0x8f] = static_cast<CommandHandler>(&ClientScriptCommand::GETITEMMATERIALTYPE);
    commandTable[0x90] = static_cast<CommandHandler>(&ClientScriptCommand::DOAREATRANSITION);
    commandTable[0x91] = reinterpret_cast<CommandHandler>(&ScriptCommand::OPENITEMUPGRADEGUI);
    commandTable[0x92] = static_cast<CommandHandler>(&ClientScriptCommand::GETPLACEABLETREASURERANK);
    commandTable[0x93] = static_cast<CommandHandler>(&ClientScriptCommand::GETCREATURERANK);
    commandTable[0x94] = static_cast<CommandHandler>(&ClientScriptCommand::GETMONEY);
    commandTable[0x95] = static_cast<CommandHandler>(&ClientScriptCommand::GETNEARESTOBJECTBYTAG);
    commandTable[0x96] = static_cast<CommandHandler>(&ClientScriptCommand::GETNEARESTOBJECTBYTAG);
    commandTable[0x97] = static_cast<CommandHandler>(&ClientScriptCommand::GETNEARESTOBJECTBYTAG);
    commandTable[0x98] = static_cast<CommandHandler>(&ClientScriptCommand::GETNEARESTOBJECTBYTAG);
    commandTable[0x99] = static_cast<CommandHandler>(&ClientScriptCommand::GETNEARESTOBJECTBYTAG);
    commandTable[0x9a] = static_cast<CommandHandler>(&ClientScriptCommand::GETOBJECTVISIBILITY);
    commandTable[0x9b] = static_cast<CommandHandler>(&ClientScriptCommand::GETVISUALEFFECTID);
    commandTable[0x9c] = static_cast<CommandHandler>(&ClientScriptCommand::FIREPROJECTILE);
    commandTable[0x9d] = static_cast<CommandHandler>(&ClientScriptCommand::FIREPROJECTILE);
    commandTable[0x9e] = static_cast<CommandHandler>(&ClientScriptCommand::SETTACTICENTRY);
    commandTable[0x9f] = static_cast<CommandHandler>(&ClientScriptCommand::SETNUMTACTICS);
    commandTable[0xa0] = static_cast<CommandHandler>(&ClientScriptCommand::SETPRIMARYCONTROLLED);
    commandTable[0xa1] = static_cast<CommandHandler>(&ClientScriptCommand::GETCREATUREBODYBAG);
    commandTable[0xa2] = static_cast<CommandHandler>(&ClientScriptCommand::GETOBJECTSINAREA);
    commandTable[0xa3] = static_cast<CommandHandler>(&ClientScriptCommand::GETOBJECTTYPE);
    commandTable[0xa4] = static_cast<CommandHandler>(&ClientScriptCommand::GETOBJECTACTIVE);
    commandTable[0xa5] = static_cast<CommandHandler>(&ClientScriptCommand::GETPLACEABLEBASETYPE);
    commandTable[0xa6] = static_cast<CommandHandler>(&ClientScriptCommand::GETBASEITEMTYPE);
    commandTable[0xa7] = static_cast<CommandHandler>(&ClientScriptCommand::GETCREATURETREASURECATEGORY);
    commandTable[0xa8] = static_cast<CommandHandler>(&ClientScriptCommand::GETPLACEABLETREASURECATEGORY);
    commandTable[0xa9] = static_cast<CommandHandler>(&ClientScriptCommand::GETITEMVALUE);
    commandTable[0xaa] = static_cast<CommandHandler>(&ClientScriptCommand::GETCREATURERACIALTYPE);
    commandTable[0xab] = static_cast<CommandHandler>(&ClientScriptCommand::GETHASACHIEVEMENTBYID);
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
