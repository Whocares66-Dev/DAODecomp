#include "CVirtualMachineCommands.h"
#include "CVirtualMachineCmdImplementer.h"
#include "CScriptEvent.h"
#include "CScriptLocation.h"
#include "Command.h"
#include "CResGFF.h"
#include "CGameEffect.h"
#include <CNetLayer.h>
#include "CClientExoApp.h"
#include "EclipseGame.h"
#include "Stub.h"
#include "CommandPool.h"
#include "CSCommandHandler.h"
#include "CTlkTable.h"
#include "AIMaster.h"
#include "ECBase/ECString.h"

void operator delete(void* p) throw();

class CNetLayer;

extern CClientExoApp* g_clientExoApp;

typedef int (__thiscall *ReceiveTcpSocketFn)(CNetLayer*, int*, void*, void*);

class GameObject {
public:
    virtual void Destroy(int flags);
};

extern CTlkTable* g_tlkTable;

extern unsigned char DAT_00AF1110;

__forceinline void GetText(CTlkTable* table, int id, ECBase::ECString* out)
{
    table->unk1C = DAT_00AF1110;
    table->GetString(id, static_cast<ECBase::ECString*>(out), 0);
}

__forceinline ECBase::ECString LookupText(int id)
{
    ECBase::ECString tmp;
    g_tlkTable->unk1C = DAT_00AF1110;
    g_tlkTable->GetString(id, static_cast<ECBase::ECString*>(&tmp), 0);
    return tmp;
}

struct ReportString {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
    __forceinline ECBase::ECString& value() { return *(ECBase::ECString*)storage; }
    __forceinline ReportString(const char* text) { value().ECString::ECString(text); }
    __forceinline ~ReportString() { value().~ECString(); }
};

// From src/Scripting/0x0064DD40_CVirtualMachineCommands_Register.cpp
// FUNCTION: 0x0064DD40
void CVirtualMachineCommands::Register(int index, void* handler, int unused)
{
    commandTable[index] = handler;
}

// From src/Scripting/0x0064DD60_CVirtualMachineCommands_ExecuteCommand.cpp
// FUNCTION: 0x0064DD60
int CVirtualMachineCommands::ExecuteCommand(int index, int arg)
{
    if (index < 0x35f && commandTable[index] != 0) {
        return ((int (__thiscall *)(void*, int, int))commandTable[index])(this, index, arg);
    }
    return -0x282;
}

// From src/Scripting/0x00652860_CVirtualMachineCommands_CVirtualMachineCommands.cpp
// FUNCTION: 0x00652860
CVirtualMachineCommands::~CVirtualMachineCommands() throw()
{
    if (commandTable != 0) {
        operator delete(commandTable);
        commandTable = 0;
    }
}

// From src/Scripting/0x00652940_CVirtualMachineCommands_SaveGameDefinedStructure.cpp
// FUNCTION: 0x00652940
int CVirtualMachineCommands::SaveGameDefinedStructure(int type, void* structure, void* gff, void* gffStruct)
{
    int kind = type;
    int buf[3];
    ((CResGFF*)gff)->AddStructField(&type, gffStruct, "GameDefinedStrct", kind);
    if (kind == 0) {
        return ((CScriptEvent*)structure)->WriteToResGFF(gff, (unsigned int)&type);
    }
    if (kind == 1) {
        return ((CScriptLocation*)structure)->WriteToGff(gff, &type);
    }
    if (kind == 2) {
        buf[0] = 0; buf[1] = 0; buf[2] = 0;
        return ((Command*)structure)->Write((CResGFF*)gff, &type, *(Gff4::BlockRef*)buf);
    }
    if (kind == 3) {
        buf[0] = 0; buf[1] = 0; buf[2] = 0;
        ((CGameEffect*)structure)->WriteToSave(gff, (unsigned int)&type, buf);
        return kind - 2;
    }
    if (kind == 4) {
        buf[0] = 0; buf[1] = 0; buf[2] = 0;
        ((CGameEffect*)structure)->WriteToSave(gff, (unsigned int)&type, buf);
        return kind - 3;
    }
    if (kind == 5) {
        ((CResGFF*)gff)->WriteFieldDWORD(gffStruct, (unsigned int)structure, "PlayerID");
        return kind - 4;
    }
    return 0;
}

// From src/Scripting/0x00652CF0_CVirtualMachineCommands_CompareGameDefinedStructure.cpp
// FUNCTION: 0x00652CF0
int CVirtualMachineCommands::CompareGameDefinedStructure(int type, void* a, void* b)
{
    if (a != 0 && b != 0) {
        if (type == 0) {
            return ((CScriptEvent*)a)->Equals(b);
        }
        if (type == 1) {
            return (unsigned char)((CScriptLocation*)a)->Equals((const CScriptLocation*)b);
        }
        if (type == 2) {
            return ((Command*)a)->operator==(*(const Command*)b);
        }
        if (type == 3) {
            return *(int*)((char*)a + 0x20) == *(int*)((char*)b + 0x20);
        }
        if (type == 4) {
            return *(int*)((char*)a + 0x20) == *(int*)((char*)b + 0x20);
        }
        if (type == 5) {
            return a == b;
        }
    }
    return 0;
}

// From src/Scripting/0x00653590_CVirtualMachineCommands_DisconnectDebugger.cpp
// FUNCTION: 0x00653590
void CVirtualMachineCommands::DisconnectDebugger()
{
    g_clientExoApp->netLayer->CloseTcpSocket(0);
    ((Stub*)EclipseGame::Get())->NoOp();
}

// From src/Scripting/0x006535C0_CVirtualMachineCommands_SendToDebugger.cpp
// FUNCTION: 0x006535C0
int CVirtualMachineCommands::SendToDebugger(void* buffer, int length)
{
    return g_clientExoApp->netLayer->SendTcpSocket(0, buffer, length);
}

// From src/Scripting/0x006535F0_CVirtualMachineCommands_ReceiveFromDebugger.cpp
// FUNCTION: 0x006535F0
int CVirtualMachineCommands::ReceiveFromDebugger(void* buffer, void* length)
{
    int local = 0;
    CNetLayer* net = g_clientExoApp->netLayer;
    int result = ((ReceiveTcpSocketFn)((void**)*(void**)net)[0x11c / 4])(net, &local, buffer, length);
    if (result != 0 && result != 1) {
        *(int*)length = 4;
        **(char**)buffer = 0x44;
        (*(char**)buffer)[1] = 0x30;
        (*(char**)buffer)[2] = 0x58;
        (*(char**)buffer)[3] = 0x65;
        result = 1;
    }
    return result;
}

// From src/Scripting/0x0066DFB0_CVirtualMachineCommands_DestroyGameDefinedStructure.cpp
// FUNCTION: 0x0066DFB0
void CVirtualMachineCommands::DestroyGameDefinedStructure(int type, void* obj)
{
    if (type == 0) {
        if (obj != 0) {
            static_cast<GameObject*>(obj)->Destroy(1);
            return;
        }
        return;
    }
    else if (type == 1) {
        if (obj != 0) {
            reinterpret_cast<Stub*>(obj)->NoOp();
            ::operator delete(obj);
        }
        return;
    }
    else if (type == 2) {
        CSCommandHandler* h = g_clientExoApp->aiMaster->commandHandler;
        if (h != 0) {
            void* local = obj;
            reinterpret_cast<CommandPool*>(&h->pool)->Release(&local);
            return;
        }
        return;
    }
    else if (type == 3 || type == 4) {
        if (obj != 0) {
            static_cast<GameObject*>(obj)->Destroy(1);
            return;
        }
        return;
    }
}

// FUNCTION: 0x00670940
void CVirtualMachineCommands::ReportMessage(void* text)
{
    AIMaster* master = g_clientExoApp->aiMaster;
    bool differs;
    {
        ReportString empty("");
        differs = ((ECBase::ECString*)text)->operator!=(&empty.value());
    }
    if (differs) {
        master->AppendCommaText((const wchar_t *)(text));
    }
}

// From src/Scripting/0x006D3A50_CVirtualMachineCommands_GetGameDefinedStructureDisplayName.cpp
// FUNCTION: 0x006D3A50
ECBase::ECString CVirtualMachineCommands::GetGameDefinedStructureDisplayName(int type)
{
    int id = 0;
    if (type == 0) {
        id = 0xbcb;
    } else if (type == 1) {
        id = 0xbca;
    } else if (type == 2) {
        id = 0x10600;
    } else if (type == 3) {
        id = 0xbe8;
    } else if (type == 4) {
        id = type + 0x28;
    } else if (type == 5) {
        id = 0xbc8;
    } else if (type == 6) {
        id = 0xbc9;
    } else if (type == 7) {
        id = 0x1899;
    }
    ECBase::ECString tmp;
    GetText(g_tlkTable, id, &tmp);
    ECBase::ECString ret(tmp);
    return ret;
}
