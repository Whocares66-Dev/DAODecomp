#include "CVirtualMachineCommands.h"
#include "ScriptCommand.h"
#include "EngineServices.h"
#include "CVirtualMachineCmdImplementer.h"
#include "CScriptEvent.h"
#include "CScriptLocation.h"
#include "Command.h"
#include "CResGFF.h"
#include "CGameEffect.h"
#include <CNetLayer.h>
#include <string.h>
#include "CClientExoApp.h"
#include "EclipseGame.h"
#include "CommandPool.h"
#include "CSCommandHandler.h"
#include "CTlkTable.h"
#include "AIMaster.h"
#include "ECBase/ECString.h"
#include "CGameObject.h"
#include "CCObject.h"

void operator delete(void *p) throw();

class CNetLayer;

extern CClientExoApp *g_clientExoApp;

#include "VMCommandHandler.h"
#include "ECBase/ECDynArray.h"
#include "CCArea.h"
#include "CCModule.h"
#include "CDataArrays.h"
#include "LocString.h"

CTlkTable *g_tlkTable;

extern const bool DAT_00AF1110;

static __forceinline void GetText(CTlkTable *table, int id, ECBase::ECString *out)
{
    table->tlkFlag = DAT_00AF1110;
    table->GetString(id, out, 0);
}

__forceinline ECBase::ECString LookupText(int id)
{
    ECBase::ECString tmp;
    g_tlkTable->tlkFlag = DAT_00AF1110;
    g_tlkTable->GetString(id, static_cast<ECBase::ECString *>(&tmp), 0);
    return tmp;
}

struct ReportString
{
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
    __forceinline ECBase::ECString &value()
    {
        return *(ECBase::ECString *)storage;
    }
    __forceinline ReportString(const char *text)
    {
        value().ECString::ECString(text);
    }
    __forceinline ~ReportString()
    {
        value().~ECString();
    }
};

// From src/Scripting/0x0064DD40_CVirtualMachineCommands_Register.cpp
// FUNCTION: 0x0064DD40
void CVirtualMachineCommands::Register(int index, void *handler, const char *name)
{
    commandTable[index] = handler;
}

// From src/Scripting/0x0064DD60_CVirtualMachineCommands_ExecuteCommand.cpp
// FUNCTION: 0x0064DD60
int CVirtualMachineCommands::ExecuteCommand(int index, int arg)
{
    if (index < 0x35f && commandTable[index] != 0)
    {
        return ((int(__thiscall *)(void *, int, int))commandTable[index])(this, index, arg);
    }
    return -0x282;
}

// FUNCTION: 0x0064DDD0
ECBase::ECString CVirtualMachineCommands::GetGameDefinedStructureName(int type)
{
    if (type == 0)
    {
        return "event";
    }
    if (type == 1)
    {
        return "location";
    }
    if (type == 2)
    {
        return "command";
    }
    if (type == 3)
    {
        return "effect";
    }
    if (type == 4)
    {
        return "itemproperty";
    }
    if (type == 5)
    {
        return "player";
    }
    return "";
}

// From
// src/Scripting/0x00652860_CVirtualMachineCommands_CVirtualMachineCommands.cpp
// FUNCTION: 0x00652860
CVirtualMachineCommands::~CVirtualMachineCommands() throw()
{
    if (commandTable != 0)
    {
        operator delete(commandTable);
        commandTable = 0;
    }
}

// FUNCTION: 0x00652890
void CVirtualMachineCommands::ReportError(void *scriptName, int error)
{
    ECBase::ECString unused;
    ECBase::ECString name;
    CCObject *obj = g_clientExoApp->GetObjectById(selfId);
    if (obj != 0)
    {
        name = obj->tagText;
    }
}

// From
// src/Scripting/0x00652940_CVirtualMachineCommands_SaveGameDefinedStructure.cpp
// FUNCTION: 0x00652940
int CVirtualMachineCommands::SaveGameDefinedStructure(int type, void *structure, void *gff, void *gffStruct)
{
    int kind = type;
    int buf[3];
    ((CResGFF *)gff)->AddStructField(&type, gffStruct, "GameDefinedStrct", kind);
    if (kind == 0)
    {
        return ((CScriptEvent *)structure)->WriteToResGFF(gff, (unsigned int)&type);
    }
    if (kind == 1)
    {
        return ((CScriptLocation *)structure)->WriteToGff(gff, &type);
    }
    if (kind == 2)
    {
        buf[0] = 0;
        buf[1] = 0;
        buf[2] = 0;
        return ((Command *)structure)->Write((CResGFF *)gff, &type, *(Gff4::BlockRef *)buf);
    }
    if (kind == 3)
    {
        buf[0] = 0;
        buf[1] = 0;
        buf[2] = 0;
        ((CGameEffect *)structure)->WriteToSave(gff, (unsigned int)&type, buf);
        return kind - 2;
    }
    if (kind == 4)
    {
        buf[0] = 0;
        buf[1] = 0;
        buf[2] = 0;
        ((CGameEffect *)structure)->WriteToSave(gff, (unsigned int)&type, buf);
        return kind - 3;
    }
    if (kind == 5)
    {
        ((CResGFF *)gff)->WriteFieldDWORD(gffStruct, (unsigned int)structure, "PlayerID");
        return kind - 4;
    }
    return 0;
}

// FUNCTION: 0x00652A60
int CVirtualMachineCommands::LoadGameDefinedStructure(int type, void **out, void *reader, int fieldId)
{
    Gff4::BlockRef b;
    int parent = (volatile int &)fieldId;
    CResGFF *gff = (CResGFF *)(void *volatile &)reader;
    gff->GetStruct(&fieldId, (unsigned int *)parent, "GameDefinedStrct");
    if (type == 0)
    {
        CScriptEvent *p = new CScriptEvent();
        *out = p;
        return p->ReadFromResGFF(gff, (unsigned int)&fieldId);
    }
    if (type == 1)
    {
        CScriptLocation *p = new CScriptLocation();
        *out = p;
        return p->ReadFromGff(gff, (unsigned int)&fieldId);
    }
    if (type == 2)
    {
        CSCommandHandler *handler = g_clientExoApp->aiMaster->commandHandler;
        reader = 0;
        if (handler != 0)
        {
            Command *c = handler->NewCommand();
            *out = c;
            b.block = 0;
            b.blockOffset = 0;
            b.offset = 0;
            reader = (void *)c->Read(gff, (int)&fieldId, b);
        }
        return (int)reader;
    }
    else if (type == 3)
    {
        CGameEffect *p = new CGameEffect(0);
        *out = p;
        b.block = 0;
        b.blockOffset = 0;
        b.offset = 0;
        p->ReadFromSave(gff, (unsigned int)&fieldId, &b);
        return 1;
    }
    else if (type == 4)
    {
        CGameEffect *p = new CGameEffect(0);
        *out = p;
        Gff4::BlockRef b;
        b.block = 0;
        b.blockOffset = 0;
        b.offset = 0;
        p->ReadFromSave(gff, (unsigned int)&fieldId, &b);
        return 1;
    }
    else if (type == 5)
    {
        *out = (void *)gff->ReadFieldDWORD((void *)parent, "PlayerID", (int *)&reader, 0);
        return 1;
    }
    return 0;
}

// From
// src/Scripting/0x00652CF0_CVirtualMachineCommands_CompareGameDefinedStructure.cpp
// FUNCTION: 0x00652CF0
int CVirtualMachineCommands::CompareGameDefinedStructure(int type, void *a, void *b)
{
    if (a != 0 && b != 0)
    {
        if (type == 0)
        {
            return ((CScriptEvent *)a)->Equals(b);
        }
        if (type == 1)
        {
            return (unsigned char)((CScriptLocation *)a)->Equals((const CScriptLocation *)b);
        }
        if (type == 2)
        {
            return ((Command *)a)->operator==(*(const Command *)b);
        }
        if (type == 3)
        {
            return ((CGameEffect *)a)->id == ((CGameEffect *)b)->id;
        }
        if (type == 4)
        {
            return ((CGameEffect *)a)->id == ((CGameEffect *)b)->id;
        }
        if (type == 5)
        {
            return a == b;
        }
    }
    return 0;
}

// FUNCTION: 0x00652D60
void *CVirtualMachineCommands::CreateGameDefinedStructure(int type)
{
    if (type == 0)
    {
        return new CScriptEvent();
    }
    if (type == 1)
    {
        return new CScriptLocation();
    }
    if (type == 2)
    {
        void *result = 0;
        CSCommandHandler *handler = g_clientExoApp->aiMaster->commandHandler;
        if (handler != 0)
        {
            result = handler->NewCommand();
        }
        return result;
    }
    if (type == 3)
    {
        return new CGameEffect(0);
    }
    if (type == 4)
    {
        return new CGameEffect(0);
    }
    return 0;
}

// FUNCTION: 0x00652EA0
void CVirtualMachineCommands::DescribeObject(unsigned int objectId, int *status, void **outLabel, void **outValue)
{
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objectId);
    ECBase::ECString *fourth;
    ECBase::ECString *third;
    ECBase::ECString *second = 0;
    ECBase::ECString *first;
    if (obj == 0)
    {
        *status = 0;
        return;
    }
    first = new ECBase::ECString;
    second = new ECBase::ECString;
    third = new ECBase::ECString;
    fourth = new ECBase::ECString;
    ECBase::ECString s1;
    GetText(g_tlkTable, 0x3c6, &s1);
    *first = s1;
    ECBase::ECString s2;
    GetText(g_tlkTable, 0x1bd3, &s2);
    *third = s2;
    if (obj->AsModule())
    {
        ECBase::ECString t;
        GetText(g_tlkTable, 0xbe9, &t);
        *second = t;
        *status = 1;
        *outLabel = first;
        *outValue = second;
        delete third;
        delete fourth;
    }
    else if (obj->AsArea())
    {
        ECBase::ECString t;
        GetText(g_tlkTable, 0x1ccd, &t);
        *second = t;
        *status = 1;
        *outLabel = first;
        *outValue = second;
        delete third;
        delete fourth;
    }
    else if (obj->AsObject() != 0)
    {
        *fourth = obj->AsObject()->tagText;
        *status = 2;
        if (obj->GetCreature())
        {
            ECBase::ECString t;
            GetText(g_tlkTable, 0x1c49, &t);
            *second = t;
        }
        else if (obj->AsItem())
        {
            ECBase::ECString t;
            GetText(g_tlkTable, 0x19ba, &t);
            *second = t;
        }
        else if (obj->AsWayPoint())
        {
            ECBase::ECString t;
            GetText(g_tlkTable, 0x19bc, &t);
            *second = t;
        }
        else if (obj->AsTrigger())
        {
            ECBase::ECString t;
            GetText(g_tlkTable, 0x1bff, &t);
            *second = t;
        }
        else if (obj->AsPlaceable())
        {
            ECBase::ECString t;
            GetText(g_tlkTable, 0xbea, &t);
            *second = t;
        }
        else if (obj->AsAreaOfEffectObject())
        {
            ECBase::ECString t;
            GetText(g_tlkTable, 0xbeb, &t);
            *second = t;
        }
        else
        {
            ECBase::ECString t;
            GetText(g_tlkTable, 0xbec, &t);
            *second = t;
        }
        outLabel[0] = first;
        outValue[0] = second;
        outLabel[1] = third;
        outValue[1] = fourth;
    }
    else
    {
        ECBase::ECString t;
        GetText(g_tlkTable, 0xbec, &t);
        *second = t;
        *status = 1;
        *outLabel = first;
        *outValue = second;
        delete third;
        delete fourth;
    }
}

// FUNCTION: 0x004027F0
__declspec(noinline) bool EclipseGame::LaunchDebugServer()
{
    ECBase::ECString args;
    ECBase::ECString path(L"utils/DebugServer.exe");
    static_cast<EngineServices *>(EngineServices::Get())->LaunchProcess(path, args, false);
    return true;
}

// FUNCTION: 0x00653440
int CVirtualMachineCommands::ConnectDebugger()
{
    ECBase::ECString host("127.0.0.1");
    int result = g_clientExoApp->netLayer->ConnectTcpSocket(0, &host, 0x1402);
    EclipseGame *game = EclipseGame::Get();
    if (result != 0)
    {
        game->InitDebugHooks();
    }
    else if (game->LaunchDebugServer())
    {
        result = g_clientExoApp->netLayer->ConnectTcpSocket(result, &host, 0x1402);
        if (result != 0)
            EclipseGame::Get()->InitDebugHooks();
    }
    return result;
}

// From src/Scripting/0x00653590_CVirtualMachineCommands_DisconnectDebugger.cpp
// FUNCTION: 0x00653590
void CVirtualMachineCommands::DisconnectDebugger()
{
    g_clientExoApp->netLayer->CloseTcpSocket(0);
    EclipseGame::Get()->InitDebugHooks();
}

// From src/Scripting/0x006535C0_CVirtualMachineCommands_SendToDebugger.cpp
// FUNCTION: 0x006535C0
void CVirtualMachineCommands::SendToDebugger(void *buffer, int length)
{
    g_clientExoApp->netLayer->SendTcpSocket(0, buffer, length);
}

// From src/Scripting/0x006535F0_CVirtualMachineCommands_ReceiveFromDebugger.cpp
// FUNCTION: 0x006535F0
int CVirtualMachineCommands::ReceiveFromDebugger(void *buffer, void *length)
{
    int local = 0;
    CNetLayer *net = g_clientExoApp->netLayer;
    int result = net->ReceiveTcpSocket(&local, buffer, length);
    if (result != 0 && result != 1)
    {
        *(int *)length = 4;
        **(char **)buffer = 0x44;
        (*(char **)buffer)[1] = 0x30;
        (*(char **)buffer)[2] = 0x58;
        (*(char **)buffer)[3] = 0x65;
        result = 1;
    }
    return result;
}

#undef GetObject

using ECBase::ECString;

static __forceinline void DescribeName(ECString *out, CGameObject *object)
{
    if (object->AsObject())
    {
        *out = object->AsObject()->tagText;
    }
    else if (object->objectType == 4)
    {
        *out = reinterpret_cast<CCArea *>(object->AsArea())->tag;
    }
    else if (object->objectType == 3)
    {
        *out = reinterpret_cast<CCModule *>(object->AsModule())->tag;
    }
}
static __forceinline Vector3f GetPosition(const CScriptLocation &location)
{
    return location.position;
}

static __forceinline const float &Component(const Vector3f &position, unsigned index)
{
    return position.simd.m128_f32[index];
}

static __forceinline int EventType(const CScriptEvent &source)
{
    return source.type;
}
static __forceinline unsigned Creator(const CScriptEvent &source)
{
    return source.creator;
}
static __forceinline int AreaId(const CScriptLocation &source)
{
    return source.area;
}
static __forceinline CDataArrays *Parameters(const Command &source)
{
    return source.data;
}
static __forceinline int EffectType(const CGameEffect &source)
{
    return source.effectType;
}
static __forceinline int Duration(const CGameEffect &source)
{
    return source.duration;
}

// The object id of a game effect by index. The out-of-range side repeats the
// range test before it falls back to the default slot (the repeat emits no
// code, but the compiler only keeps the loop index in ebx with it present).
static __forceinline const unsigned &EffectObjectId(ECBase::ECDynArray<unsigned> &objects, unsigned index)
{
    if (index < objects.InlineSize())
        return objects.CheckedAt(index);
    if (index < objects.InlineSize())
        _invalid_parameter_noinfo();
    return ECBase::ECDynArray<unsigned>::s_default;
}

template <class T>
static __forceinline void DescribeNumericFields(ECBase::ECDynArray<T> *fields, const wchar_t *labelFormat,
                                                const wchar_t *valueFormat, int *count, void **labels, void **values)
{
    for (unsigned index = 0; index < fields->size(); ++index)
    {
        ECString *label = new ECString;
        ECString *value = new ECString;
        ECString::Format(label, labelFormat, index);
        ECString::Format(value, valueFormat, (*fields)[index]);
        labels[*count] = label;
        values[*count] = value;
        ++*count;
    }
}

static __forceinline void DescribeStringFields(ECBase::ECDynArray<ECString> *fields, int *count, void **labels,
                                               void **values)
{
    for (unsigned index = 0; index < fields->size(); ++index)
    {
        ECString *label = new ECString;
        ECString *value = new ECString;
        ECString::Format(label, L"String %d", index);
        *value = (*fields)[index];
        labels[*count] = label;
        values[*count] = value;
        ++*count;
    }
}
