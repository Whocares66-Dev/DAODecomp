#include "../../include/CClientVirtualMachineCommands.h"
#include "EC/WorldTimer.h"  // verified class header (tools/adopt.py)
// These standalone headers carry incompatible copies of auxiliary declarations.
#define vector CommandPoolHeaderVector
#define Command CommandPoolHeaderCommand
#include "CommandPool.h"  // verified class header (tools/adopt.py)
#undef Command
#undef vector
#pragma push_macro("small")
#undef small
#define vector CommandHeaderVector
#define wstring CommandHeaderWstring
#define Template CommandHeaderTemplate
#define RootedFile CommandHeaderRootedFile
#include "Command.h"  // verified class header (tools/adopt.py)
#pragma pop_macro("small")
#undef RootedFile
#undef Template
#undef wstring
#undef vector
#define vector CommandHandlerHeaderVector
#define CommandPool CommandHandlerHeaderPool
#define C2DASource CommandHandlerHeader2DASource
#include "CSCommandHandler.h"  // verified class header (tools/adopt.py)
#undef C2DASource
#undef CommandPool
#undef vector

struct Clock {
    static unsigned __int64 Microseconds();
};

void __cdecl FUN_004136c0(void* p) throw();

namespace EC {

}

class ClientAIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int caller, int target, int kind, void* state);
void AppendCommaText(void* text);
};

class CClientAIMaster;
class CCObject;
class CClientExoApp {
public:
    int pad0[0x31];
    ClientAIMaster* clientAIMaster;
    int pad1[3];
    EC::WorldTimer* worldTimer;
    char pad2[0xd4];
    CClientAIMaster* aiMaster;
    EC::WorldTimer* GetWorldTimer() { return worldTimer; }
    int GetCreatureById(unsigned int id);
    CCObject* GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

struct Stub {
    static bool ReturnFalse();
};

struct EngineServices {
    static void* Get();
    static void* GetLog();
};

class ECLog {
public:
    static void Log(ECLog* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...);
};

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPopInteger(void* out);
int StackPopObject(unsigned int* out);
int StackPopEngineStructure(int a, int* out);
int StackPopInteger(int* out);
int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class CreatureProperties {
public:
    float GetTotal(int id);
    float GetBase(int id);
    float GetCurrent(int id);
    float GetModifier(int id);
};



class CClientAIMaster {
public:
    char pad0[0x6c];
    CSCommandHandler* commandHandler;
};

class CCObject {
public:
    int AddCommand(int a, int b, int c);
};


class CScriptEvent {
public:
    CScriptEvent(const CScriptEvent& other);
    int pad[0x50 / 4];
};

class CGameEffect {
public:
    CGameEffect(const CGameEffect& other);
    int pad[0x7c / 4];
};


class CAIMaster {
public:
    char pad0[0x6c];
    CSCommandHandler* commandHandler;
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
std::wstring CClientVirtualMachineCommands::GetGameDefinedStructureName(int type)
{
    return std::wstring("");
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
        FUN_004136c0(commandTable);
        commandTable = 0;
    }
}

// From src/Scripting/0x006D3B70_CClientVirtualMachineCommands_WaitFor.cpp
// FUNCTION: 0x006D3B70
int CClientVirtualMachineCommands::WaitFor(void* state, float seconds)
{
    int days = g_clientExoApp->GetWorldTimer()->SecondsToDays(seconds);
    int ms = g_clientExoApp->GetWorldTimer()->SecondsToDayMilliseconds(seconds);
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
    int* t = (int*)text;
    if (t[5] != 0) {
        g_clientExoApp->clientAIMaster->AppendCommaText(text);
    }
}

// From src/Scripting/0x006D9900_CClientVirtualMachineCommands_LogScriptOutput.cpp
// FUNCTION: 0x006D9900
void CClientVirtualMachineCommands::LogScriptOutput(void* message, int logChannel)
{
    std::wstring text;
    text = "Client Script Output \t";
    text.append(message);
    Stub::ReturnFalse();
    if (EngineServices::Get() != 0) {
        const wchar_t* s = text.storage.ptr;
        if (text.capacity < 8)
            s = text.storage.buf;
        ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\cvirtualmachinecommands.cpp", 0x55c, 0x13, L"%ls", s);
    }
}

// From src/Scripting/0x006D9E10_CClientVirtualMachineCommands_PopCreaturePropertyValue.cpp
// FUNCTION: 0x006D9E10
int __stdcall CClientVirtualMachineCommands::PopCreaturePropertyValue(void* out)
{
    unsigned int objectId;
    int level;
    int type;
    if (!g_VirtualMachine->StackPopObject(&objectId))
        return -0x27f;
    if (!g_VirtualMachine->StackPopInteger(&level))
        return -0x27f;
    type = 1;
    if (!g_VirtualMachine->StackPopInteger(&type))
        return -0x27f;
    int creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature == 0)
        return 0;
    SmartData::Attribute* attr = (SmartData::Attribute*)(creature + 0x7c4);
    if (attr->Get() == 0)
        return 0;
    switch (type) {
    case 1: {
        void* p = attr->Get();
        *(float*)out = ((CreatureProperties*)((char*)p + 0x190))->GetTotal(level);
        return 0;
    }
    case 2: {
        void* p = attr->Get();
        *(float*)out = ((CreatureProperties*)((char*)p + 0x190))->GetBase(level);
        return 0;
    }
    case 3: {
        void* p = attr->Get();
        *(float*)out = ((CreatureProperties*)((char*)p + 0x190))->GetCurrent(level);
        return 0;
    }
    case 4: {
        void* p = attr->Get();
        *(float*)out = ((CreatureProperties*)((char*)p + 0x190))->GetModifier(level);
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
    int local_14 = 0;
    int local_10 = -1;
    CSCommandHandler* pCVar1 = g_clientExoApp->aiMaster->commandHandler;
    unsigned int local_c;
    int local_8;
    int local_4;

    if (g_VirtualMachine->StackPopObject(&local_c) == 0) {
        return -0x27f;
    }
    if (g_VirtualMachine->StackPopEngineStructure(2, &local_14) == 0) {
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
            reinterpret_cast<CommandPool*>(&pCVar1->pool)->Release(reinterpret_cast<unsigned int*>(&local_14));
        }
    } else {
        *(int*)(local_14 + 0xc) = local_8;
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
                Command* c = (Command*)reinterpret_cast<CommandPool*>(&h->pool)->AllocateCommand();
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
