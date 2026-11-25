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

// Clock::Microseconds 0x004BFFF0 (no header declares Clock yet)
struct Clock {
    static unsigned __int64 Microseconds();
};

// From src/Scripting/0x006D2790_CClientVirtualMachineCommands_ExecuteCommand.cpp
// FUNCTION: 0x006D2790
int CClientVirtualMachineCommands::ExecuteCommand(int commandId, int parameterCount)
{
    if (commandId < 0xac && commandTable[commandId] != 0) {
        Clock::Microseconds();
        return ((int (__thiscall *)(void*, int, int))commandTable[commandId])(this, commandId, parameterCount);
    }
    return -0x282;
}

// From src/Scripting/0x006D27F0_CClientVirtualMachineCommands_GetGameDefinedStructureName.cpp
// FUNCTION: 0x006D27F0
ECBase::ECString CClientVirtualMachineCommands::GetGameDefinedStructureName(int type)
{
    return ECBase::ECString("");
}

// From src/Scripting/0x006D2820_CClientVirtualMachineCommands_DescribeGameDefinedStructure.cpp
// FUNCTION: 0x006D2820
int CClientVirtualMachineCommands::DescribeGameDefinedStructure(int a1, int a2, int *out, int a4, int a5)
{
    *out = 0;
    return (int)out;
}

// From src/Scripting/0x006D3A00_CClientVirtualMachineCommands_CClientVirtualMachineCommands.cpp
// FUNCTION: 0x006D3A00
CClientVirtualMachineCommands::CClientVirtualMachineCommands()
{
    waitUntilTimeout = 30000;
    waitUntilDone = 0;
}

// From src/Scripting/0x006D3A20_CClientVirtualMachineCommands_CClientVirtualMachineCommands.cpp
// FUNCTION: 0x006D3A20
CClientVirtualMachineCommands::~CClientVirtualMachineCommands()
{
    if (commandTable != 0) {
        operator delete(commandTable);
        commandTable = 0;
    }
}

// From src/Scripting/0x006D3B70_CClientVirtualMachineCommands_WaitFor.cpp
// the world timer, read inline from CClientExoApp +0xD4 (WaitFor reads it before its float argument)
static __forceinline EC::WorldTimer* GetWorldTimerOf(CClientExoApp* app) { return app->worldTimer; }
// FUNCTION: 0x006D3B70
int CClientVirtualMachineCommands::WaitFor(void* state, float seconds)
{
    int days = GetWorldTimerOf(g_clientExoApp)->SecondsToDays(seconds);
    int ms = GetWorldTimerOf(g_clientExoApp)->SecondsToDayMilliseconds(seconds);
    int caller = selfId;
    g_clientExoApp->clientAIMaster->AddEventDeltaTime(days, ms, caller, caller, 0x1c, state);
    return 1;
}

// From src/Scripting/0x006D3BD0_CClientVirtualMachineCommands_WaitUntil.cpp
// FUNCTION: 0x006D3BD0
int CClientVirtualMachineCommands::WaitUntil(void* state, int delay)
{
    int ms = GetWaitUntilDelay();
    int timeout = GetWaitUntilTimeout();
    if (delay >= timeout) {
        waitUntilDone = 1;
        return 1;
    } else {
        int caller = selfId;
        g_clientExoApp->clientAIMaster->AddEventDeltaTime(0, ms, caller, caller, 0x1c, state);
        waitUntilDone = 0;
        return 1;
    }
}

// From src/Scripting/0x006D84B0_CClientVirtualMachineCommands_ReportMessage.cpp
// FUNCTION: 0x006D84B0
void CClientVirtualMachineCommands::ReportMessage(void* text)
{
    if (((ECBase::ECString*)text)->size() != 0) {
        g_clientExoApp->clientAIMaster->AppendCommaText(text);
    }
}

// From src/Scripting/0x006D9900_CClientVirtualMachineCommands_LogScriptOutput.cpp
// FUNCTION: 0x006D9900
void CClientVirtualMachineCommands::LogScriptOutput(void* message, int logChannel)
{
    ECBase::ECString text;
    text = "Client Script Output \t";
    text.append(*(const ECBase::ECString*)message);
    Stub::ReturnFalse();
    if (EngineServices::Get() != 0) {
        ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\cvirtualmachinecommands.cpp", 0x55c, 0x13, L"%ls", text.c_str());
    }
}

// From src/Scripting/0x006D9E10_CClientVirtualMachineCommands_PopCreaturePropertyValue.cpp
// FUNCTION: 0x006D9E10
int __stdcall CClientVirtualMachineCommands::PopCreaturePropertyValue(void* out)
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
    CCCreature* creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature == 0)
        return 0;
    SmartData::Attribute<CCCreatureStats*>* attr = &creature->stats;
    if (attr->Get() == 0)
        return 0;
    switch (type) {
    case 1: {
        CCCreatureStats* p = attr->Get();
        *(float*)out = p->properties.GetTotal(level);
        return 0;
    }
    case 2: {
        CCCreatureStats* p = attr->Get();
        *(float*)out = p->properties.GetBase(level);
        return 0;
    }
    case 3: {
        CCCreatureStats* p = attr->Get();
        *(float*)out = p->properties.GetCurrent(level);
        return 0;
    }
    case 4: {
        CCCreatureStats* p = attr->Get();
        *(float*)out = p->properties.GetModifier(level);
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
    Command* local_14 = 0;
    int local_10 = -1;
    CSCommandHandler* pCVar1 = g_clientExoApp->aiMaster->commandHandler;
    unsigned int local_c;
    int local_8;
    int local_4;

    if (g_VirtualMachine->StackPopObject((int*)&local_c) == 0) {
        return -0x27f;
    }
    if (g_VirtualMachine->StackPopEngineStructure(2, (void **)(&local_14)) == 0) {
        return -0x27f;
    }
    if (g_VirtualMachine->StackPopInteger(&local_4) == 0) {
        return -0x27f;
    }
    if (g_VirtualMachine->StackPopInteger(&local_8) == 0) {
        return -0x27f;
    }
    if (paramCount > 4 && g_VirtualMachine->StackPopInteger(&local_10) == 0) {
        return -0x27f;
    }
    CCObject* obj = g_clientExoApp->GetObjectById(local_c);
    if (obj == 0 || local_14 == 0) {
        if (pCVar1 != 0 && local_14 != 0) {
            pCVar1->pool.Release(reinterpret_cast<unsigned int*>(&local_14));
        }
    } else {
        local_14->isStatic = local_8;
        value = obj->AddCommand(local_14, local_4, local_10);
    }
    return (g_VirtualMachine->StackPushInteger(value) != 0) ? 0 : -0x27e;
}

// From src/Scripting/0x006DBC50_CClientVirtualMachineCommands_CopyGameDefinedStructure.cpp
// FUNCTION: 0x006DBC50
void* CClientVirtualMachineCommands::CopyGameDefinedStructure(int structureType, void* source)
{
    if (structureType == 0) {
        if (source != 0) {
            return new CScriptEvent(*(CScriptEvent*)source);
        }
    }
    else if (structureType == 2) {
        if (source != 0) {
            CSCommandHandler* h = g_clientExoApp->aiMaster->commandHandler;
            if (h != 0) {
                Command* c = (Command*)h->pool.AllocateCommand();
                c->CopyFrom((const Command*)source);
                return c;
            }
        }
    }
    else {
        if (structureType != 3 && structureType != 4) {
            return (void*)((structureType != 5) - 1 & (unsigned)source);
        }
        if (source != 0) {
            return new CGameEffect(*(CGameEffect*)source);
        }
    }
    return 0;
}
