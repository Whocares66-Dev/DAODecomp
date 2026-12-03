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
        g_clientExoApp->clientAIMaster->AppendCommaText(text);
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
namespace ClientScriptCommand
{
void CONSOLECOMMAND();
void ISCAMPAIGNLOADED();
void PERFORMWALKTO();
void SHUTDOWN();
void VECTOR();
void EQUIPITEM();
void UNEQUIPITEM();
void GETITEMINEQUIPSLOT();
void PRINTTOLOG();
void PRINTTOLOGANDFLUSH();
void ASSERT();
void SETWAITTIMEOUT();
void GETSELECTEDCHARACTER();
void GETCONTROLLEDCHARACER();
void GETISOBJECTVALID();
void GETPOSITION();
void GETOBJECTBYTAG();
void GETDISTANCEBETWEENOBJECTS();
void GETCURRENTANIMATION();
void SETANIMATION();
void PLAYFIREANDFORGETANIMATION();
void GETANIMATIONLENGTH();
void GETANIMATIONEVENTTIME();
void PERFORMUSEOBJECT();
void EXIT();
void STRINGTOINT();
void PERFORMATTACK();
void GETCURRENTHEALTH();
void GETARMOUR();
void GETISDEAD();
void PERFORMABILITY();
void INTTOSTRING();
void PRINTTOCONSOLE();
void GETINTTOKEN();
void GETFLOATTOKEN();
void GETSTRINGTOKEN();
void SETINTTOKEN();
void SETFLOATTOKEN();
void SETSTRINGTOKEN();
void GETPARTYSIZE();
void PROBE();
void INTTOFLOAT();
void FLOATTOINT();
void PERFORMDIALOG();
void PRINTTOLOGWINDOW();
void SENDDIALOGREPLY();
void SETCOMBATSTATE();
void GETAREANAME();
void VECTORTOSTRING();
void ISINDIALOG();
void GETSTRINGLENGTH();
void SUBSTRING();
void GETCOMBATSTATE();
void GETWAITUNTILRESULT();
void GET2DARESOURCE();
void GET2DASTRING();
void GET2DAINT();
void GET2DAFLOAT();
void GET2DAROWS();
void GET2DACOLUMNS();
void FLOATTOSTRING();
void GETARRAYSIZE();
void RANDOM();
void GETISVISIBLE();
void SQRT();
void GETROOMID();
void GETROOMVISIBILITY();
void GETTIME();
void ISHOSTILETOPLAYER();
void GETOBJECTTAG();
void GETISLEVELLOADED();
void GETEFFECTS();
void GETACTIVEWEAPONSET();
void SWITCHWEAPONSET();
void PERFORMLOOTOBJECT();
void GUIPRINTHIERARCHY();
void GUIFINDELEMENT();
void GUICALLFUNCTION();
void GETITEMSININVENTORY();
void OBJECTTOSTRING();
void FINDSUBSTRING();
void GETMODULE();
void STRINGUPPERCASE();
void GETLOCALSTRING();
void SETLOCALSTRING();
void SENDTPMMESSAGE();
void GETOBJECTACTIVE();
void SETOBJECTACTIVE();
void GETPERCEIVEDCREATURELIST();
void CLEARPERCEPTIONLIST();
void ISPERCEIVING();
void GETCREATUREPROPERTY();
void SETCREATUREPROPERTY();
void GETM2DASTRING();
void GETM2DAROWS();
void GETM2DACOLUMNS();
void SETORIENTATION();
void GETCURRENTSCRIPTNAME();
void GETRESREF();
void GETATTACKTARGET();
void GETCOMMANDQUEUESIZE();
void COMMANDMOVETOOBJECT();
void RANDOMFLOAT();
void ISSTRINGEMPTY();
void SETSTEALTHENABLED();
void SETOBJECTTAG();
void SETPLACEABLESTATE();
void INTRIGGER();
void CHECKLINEOFSIGHTOBJECT();
void ADDABILITY();
void GETPLACEABLESTATE();
void GETEFFECTID();
void ISEFFECTVALID();
void GETREMAININGCOOLDOWN();
void GETCREATUREGORELEVEL();
void STRINGTOFLOAT();
void GETHERO();
void ENGINE_SETIMMORTAL();
void COS();
void SIN();
void TAN();
void ACOS();
void ASIN();
void ATAN();
void GETPARTYLIST();
void GETITEMMATERIALTYPE();
void DOAREATRANSITION();
void GETPLACEABLETREASURERANK();
void GETCREATURERANK();
void GETMONEY();
void GETNEARESTOBJECTBYTAG();
void GETOBJECTVISIBILITY();
void GETVISUALEFFECTID();
void FIREPROJECTILE();
void SETTACTICENTRY();
void SETNUMTACTICS();
void SETPRIMARYCONTROLLED();
void GETCREATUREBODYBAG();
void GETOBJECTSINAREA();
void GETOBJECTTYPE();
void GETPLACEABLEBASETYPE();
void GETBASEITEMTYPE();
void GETCREATURETREASURECATEGORY();
void GETPLACEABLETREASURECATEGORY();
void GETITEMVALUE();
void GETCREATURERACIALTYPE();
void GETHASACHIEVEMENTBYID();
} // namespace ClientScriptCommand
namespace ScriptCommand
{
void OPENITEMUPGRADEGUI();
}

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

    commandTable[0] = (void *)ClientScriptCommand::CONSOLECOMMAND;
    commandTable[1] = (void *)ClientScriptCommand::ISCAMPAIGNLOADED;
    commandTable[3] = (void *)ClientScriptCommand::PERFORMWALKTO;
    commandTable[2] = (void *)ClientScriptCommand::SHUTDOWN;
    commandTable[4] = (void *)ClientScriptCommand::VECTOR;
    commandTable[5] = (void *)ClientScriptCommand::EQUIPITEM;
    commandTable[6] = (void *)ClientScriptCommand::UNEQUIPITEM;
    commandTable[7] = (void *)ClientScriptCommand::GETITEMINEQUIPSLOT;
    commandTable[8] = (void *)ClientScriptCommand::PRINTTOLOG;
    commandTable[9] = (void *)ClientScriptCommand::ASSERT;
    commandTable[10] = (void *)ClientScriptCommand::SETWAITTIMEOUT;
    commandTable[0xb] = (void *)ClientScriptCommand::GETSELECTEDCHARACTER;
    commandTable[0xc] = (void *)ClientScriptCommand::GETCONTROLLEDCHARACER;
    commandTable[0xd] = (void *)ClientScriptCommand::GETISOBJECTVALID;
    commandTable[0xe] = (void *)ClientScriptCommand::GETPOSITION;
    commandTable[0xf] = (void *)ClientScriptCommand::GETOBJECTBYTAG;
    commandTable[0x10] = (void *)ClientScriptCommand::GETDISTANCEBETWEENOBJECTS;
    commandTable[0x11] = (void *)ClientScriptCommand::GETCURRENTANIMATION;
    commandTable[0x2b] = (void *)ClientScriptCommand::SETANIMATION;
    commandTable[0x2c] = (void *)ClientScriptCommand::PLAYFIREANDFORGETANIMATION;
    commandTable[0x2d] = (void *)ClientScriptCommand::GETANIMATIONLENGTH;
    commandTable[0x2e] = (void *)ClientScriptCommand::GETANIMATIONEVENTTIME;
    commandTable[0x12] = (void *)ClientScriptCommand::PERFORMUSEOBJECT;
    commandTable[0x13] = (void *)ClientScriptCommand::PRINTTOLOGANDFLUSH;
    commandTable[0x14] = (void *)ClientScriptCommand::EXIT;
    commandTable[0x15] = (void *)ClientScriptCommand::STRINGTOINT;
    commandTable[0x16] = (void *)ClientScriptCommand::PERFORMATTACK;
    commandTable[0x17] = (void *)ClientScriptCommand::GETCURRENTHEALTH;
    commandTable[0x18] = (void *)ClientScriptCommand::GETARMOUR;
    commandTable[0x19] = (void *)ClientScriptCommand::GETISDEAD;
    commandTable[0x1a] = (void *)ClientScriptCommand::PERFORMABILITY;
    commandTable[0x1b] = (void *)ClientScriptCommand::INTTOSTRING;
    commandTable[0x1c] = (void *)ClientScriptCommand::PRINTTOCONSOLE;
    commandTable[0x1d] = (void *)ClientScriptCommand::GETINTTOKEN;
    commandTable[0x1e] = (void *)ClientScriptCommand::GETFLOATTOKEN;
    commandTable[0x1f] = (void *)ClientScriptCommand::GETSTRINGTOKEN;
    commandTable[0x20] = (void *)ClientScriptCommand::SETINTTOKEN;
    commandTable[0x21] = (void *)ClientScriptCommand::SETFLOATTOKEN;
    commandTable[0x22] = (void *)ClientScriptCommand::SETSTRINGTOKEN;
    commandTable[0x23] = (void *)ClientScriptCommand::GETPARTYSIZE;
    commandTable[0x25] = (void *)ClientScriptCommand::PROBE;
    commandTable[0x26] = (void *)ClientScriptCommand::INTTOFLOAT;
    commandTable[0x27] = (void *)ClientScriptCommand::FLOATTOINT;
    commandTable[0x28] = (void *)ClientScriptCommand::PERFORMDIALOG;
    commandTable[0x29] = (void *)ClientScriptCommand::PRINTTOLOGWINDOW;
    commandTable[0x2a] = (void *)ClientScriptCommand::SENDDIALOGREPLY;
    commandTable[0x2f] = (void *)ClientScriptCommand::SETCOMBATSTATE;
    commandTable[0x30] = (void *)ClientScriptCommand::GETAREANAME;
    commandTable[0x31] = (void *)ClientScriptCommand::VECTORTOSTRING;
    commandTable[0x32] = (void *)ClientScriptCommand::ISINDIALOG;
    commandTable[0x33] = (void *)ClientScriptCommand::GETSTRINGLENGTH;
    commandTable[0x34] = (void *)ClientScriptCommand::SUBSTRING;
    commandTable[0x35] = (void *)ClientScriptCommand::GETCOMBATSTATE;
    commandTable[0x36] = (void *)ClientScriptCommand::GETWAITUNTILRESULT;
    commandTable[0x37] = (void *)ClientScriptCommand::GET2DARESOURCE;
    commandTable[0x38] = (void *)ClientScriptCommand::GET2DASTRING;
    commandTable[0x39] = (void *)ClientScriptCommand::GET2DAINT;
    commandTable[0x3a] = (void *)ClientScriptCommand::GET2DAFLOAT;
    commandTable[0x3b] = (void *)ClientScriptCommand::GET2DAROWS;
    commandTable[0x3c] = (void *)ClientScriptCommand::GET2DACOLUMNS;
    commandTable[0x3d] = (void *)ClientScriptCommand::FLOATTOSTRING;
    commandTable[0x3e] = (void *)ClientScriptCommand::GETARRAYSIZE;
    commandTable[0x3f] = (void *)ClientScriptCommand::RANDOM;
    commandTable[0x40] = (void *)ClientScriptCommand::GETISVISIBLE;
    commandTable[0x41] = (void *)ClientScriptCommand::SQRT;
    commandTable[0x42] = (void *)ClientScriptCommand::GETROOMID;
    commandTable[0x43] = (void *)ClientScriptCommand::GETROOMVISIBILITY;
    commandTable[0x44] = (void *)ClientScriptCommand::GETTIME;
    commandTable[0x47] = (void *)ClientScriptCommand::ISHOSTILETOPLAYER;
    commandTable[0x46] = (void *)ClientScriptCommand::GETOBJECTTAG;
    commandTable[0x48] = (void *)ClientScriptCommand::GETISLEVELLOADED;
    commandTable[0x49] = (void *)ClientScriptCommand::GETEFFECTS;
    commandTable[0x4a] = (void *)ClientScriptCommand::GETEFFECTS;
    commandTable[0x4b] = (void *)ClientScriptCommand::GETACTIVEWEAPONSET;
    commandTable[0x4c] = (void *)ClientScriptCommand::SWITCHWEAPONSET;
    commandTable[0x4d] = (void *)ClientScriptCommand::PERFORMLOOTOBJECT;
    commandTable[0x4e] = (void *)ClientScriptCommand::GUIPRINTHIERARCHY;
    commandTable[0x4f] = (void *)ClientScriptCommand::GUIFINDELEMENT;
    commandTable[0x50] = (void *)ClientScriptCommand::GUICALLFUNCTION;
    commandTable[0x51] = (void *)ClientScriptCommand::GETITEMSININVENTORY;
    commandTable[0x52] = (void *)ClientScriptCommand::OBJECTTOSTRING;
    commandTable[0x53] = (void *)ClientScriptCommand::FINDSUBSTRING;
    commandTable[0x54] = (void *)ClientScriptCommand::GETMODULE;
    commandTable[0x55] = (void *)ClientScriptCommand::STRINGUPPERCASE;
    commandTable[0x56] = (void *)ClientScriptCommand::STRINGUPPERCASE;
    commandTable[0x57] = (void *)ClientScriptCommand::GETLOCALSTRING;
    commandTable[0x58] = (void *)ClientScriptCommand::SETLOCALSTRING;
    commandTable[0x59] = (void *)ClientScriptCommand::GETLOCALSTRING;
    commandTable[0x5a] = (void *)ClientScriptCommand::SETLOCALSTRING;
    commandTable[0x5b] = (void *)ClientScriptCommand::GETLOCALSTRING;
    commandTable[0x5c] = (void *)ClientScriptCommand::SETLOCALSTRING;
    commandTable[0x5d] = (void *)ClientScriptCommand::SENDTPMMESSAGE;
    commandTable[0x5e] = (void *)ClientScriptCommand::GETOBJECTACTIVE;
    commandTable[0x5f] = (void *)ClientScriptCommand::SETOBJECTACTIVE;
    commandTable[0x60] = (void *)ClientScriptCommand::GETPERCEIVEDCREATURELIST;
    commandTable[0x69] = (void *)ClientScriptCommand::CLEARPERCEPTIONLIST;
    commandTable[0x6a] = (void *)ClientScriptCommand::ISPERCEIVING;
    commandTable[0x61] = (void *)ClientScriptCommand::GETCREATUREPROPERTY;
    commandTable[0x62] = (void *)ClientScriptCommand::SETCREATUREPROPERTY;
    commandTable[99] = (void *)ClientScriptCommand::GETM2DASTRING;
    commandTable[100] = (void *)ClientScriptCommand::GETM2DASTRING;
    commandTable[0x65] = (void *)ClientScriptCommand::GETM2DASTRING;
    commandTable[0x66] = (void *)ClientScriptCommand::GETM2DASTRING;
    commandTable[0x67] = (void *)ClientScriptCommand::GETM2DAROWS;
    commandTable[0x68] = (void *)ClientScriptCommand::GETM2DACOLUMNS;
    commandTable[0x6b] = (void *)ClientScriptCommand::SETORIENTATION;
    commandTable[0x6c] = (void *)ClientScriptCommand::GETPOSITION;
    commandTable[0x6d] = (void *)ClientScriptCommand::SETORIENTATION;
    commandTable[0x6e] = (void *)ClientScriptCommand::GETCURRENTSCRIPTNAME;
    commandTable[0x6f] = (void *)ClientScriptCommand::GETRESREF;
    commandTable[0x70] = (void *)ClientScriptCommand::GETATTACKTARGET;
    commandTable[0x71] = (void *)ClientScriptCommand::GETCOMMANDQUEUESIZE;
    commandTable[0x72] = (void *)CClientVirtualMachineCommands::AddCommand;
    commandTable[0x73] = (void *)ClientScriptCommand::COMMANDMOVETOOBJECT;
    commandTable[0x74] = (void *)ClientScriptCommand::RANDOMFLOAT;
    commandTable[0x75] = (void *)ClientScriptCommand::ISSTRINGEMPTY;
    commandTable[0x76] = (void *)ClientScriptCommand::GETOBJECTACTIVE;
    commandTable[0x77] = (void *)ClientScriptCommand::SETSTEALTHENABLED;
    commandTable[0x78] = (void *)ClientScriptCommand::SETOBJECTTAG;
    commandTable[0x79] = (void *)ClientScriptCommand::SETPLACEABLESTATE;
    commandTable[0x7a] = (void *)ClientScriptCommand::INTRIGGER;
    commandTable[0x7b] = (void *)ClientScriptCommand::CHECKLINEOFSIGHTOBJECT;
    commandTable[0x7c] = (void *)ClientScriptCommand::ADDABILITY;
    commandTable[0x7d] = (void *)ClientScriptCommand::ADDABILITY;
    commandTable[0x7e] = (void *)ClientScriptCommand::GETPLACEABLESTATE;
    commandTable[0x7f] = (void *)ClientScriptCommand::GETOBJECTACTIVE;
    commandTable[0x80] = (void *)ClientScriptCommand::GETEFFECTID;
    commandTable[0x81] = (void *)ClientScriptCommand::ISEFFECTVALID;
    commandTable[0x82] = (void *)ClientScriptCommand::GETREMAININGCOOLDOWN;
    commandTable[0x83] = (void *)ClientScriptCommand::GETCREATUREGORELEVEL;
    commandTable[0x84] = (void *)ClientScriptCommand::STRINGTOFLOAT;
    commandTable[0x85] = (void *)ClientScriptCommand::GETHERO;
    commandTable[0x86] = (void *)ClientScriptCommand::GETATTACKTARGET;
    commandTable[0x87] = (void *)ClientScriptCommand::ENGINE_SETIMMORTAL;
    commandTable[0x88] = (void *)ClientScriptCommand::COS;
    commandTable[0x89] = (void *)ClientScriptCommand::SIN;
    commandTable[0x8a] = (void *)ClientScriptCommand::TAN;
    commandTable[0x8b] = (void *)ClientScriptCommand::ACOS;
    commandTable[0x8c] = (void *)ClientScriptCommand::ASIN;
    commandTable[0x8d] = (void *)ClientScriptCommand::ATAN;
    commandTable[0x8e] = (void *)ClientScriptCommand::GETPARTYLIST;
    commandTable[0x8f] = (void *)ClientScriptCommand::GETITEMMATERIALTYPE;
    commandTable[0x90] = (void *)ClientScriptCommand::DOAREATRANSITION;
    commandTable[0x91] = (void *)ScriptCommand::OPENITEMUPGRADEGUI;
    commandTable[0x92] = (void *)ClientScriptCommand::GETPLACEABLETREASURERANK;
    commandTable[0x93] = (void *)ClientScriptCommand::GETCREATURERANK;
    commandTable[0x94] = (void *)ClientScriptCommand::GETMONEY;
    commandTable[0x95] = (void *)ClientScriptCommand::GETNEARESTOBJECTBYTAG;
    commandTable[0x96] = (void *)ClientScriptCommand::GETNEARESTOBJECTBYTAG;
    commandTable[0x97] = (void *)ClientScriptCommand::GETNEARESTOBJECTBYTAG;
    commandTable[0x98] = (void *)ClientScriptCommand::GETNEARESTOBJECTBYTAG;
    commandTable[0x99] = (void *)ClientScriptCommand::GETNEARESTOBJECTBYTAG;
    commandTable[0x9a] = (void *)ClientScriptCommand::GETOBJECTVISIBILITY;
    commandTable[0x9b] = (void *)ClientScriptCommand::GETVISUALEFFECTID;
    commandTable[0x9c] = (void *)ClientScriptCommand::FIREPROJECTILE;
    commandTable[0x9d] = (void *)ClientScriptCommand::FIREPROJECTILE;
    commandTable[0x9e] = (void *)ClientScriptCommand::SETTACTICENTRY;
    commandTable[0x9f] = (void *)ClientScriptCommand::SETNUMTACTICS;
    commandTable[0xa0] = (void *)ClientScriptCommand::SETPRIMARYCONTROLLED;
    commandTable[0xa1] = (void *)ClientScriptCommand::GETCREATUREBODYBAG;
    commandTable[0xa2] = (void *)ClientScriptCommand::GETOBJECTSINAREA;
    commandTable[0xa3] = (void *)ClientScriptCommand::GETOBJECTTYPE;
    commandTable[0xa4] = (void *)ClientScriptCommand::GETOBJECTACTIVE;
    commandTable[0xa5] = (void *)ClientScriptCommand::GETPLACEABLEBASETYPE;
    commandTable[0xa6] = (void *)ClientScriptCommand::GETBASEITEMTYPE;
    commandTable[0xa7] = (void *)ClientScriptCommand::GETCREATURETREASURECATEGORY;
    commandTable[0xa8] = (void *)ClientScriptCommand::GETPLACEABLETREASURECATEGORY;
    commandTable[0xa9] = (void *)ClientScriptCommand::GETITEMVALUE;
    commandTable[0xaa] = (void *)ClientScriptCommand::GETCREATURERACIALTYPE;
    commandTable[0xab] = (void *)ClientScriptCommand::GETHASACHIEVEMENTBYID;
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
