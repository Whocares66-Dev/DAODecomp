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
#include "Stub.h"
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

// The VM command table stores a single VC8 member-function address per entry.
template <class Handler> static __forceinline void *HandlerAddress(Handler handler)
{
    typedef char SingleWordHandler[sizeof(Handler) == sizeof(void *) ? 1 : -1];
    void *address;
    memcpy(&address, &handler, sizeof(address));
    return address;
}

typedef int(__thiscall *ReceiveTcpSocketFn)(CNetLayer *, int *, void *, void *);

extern CTlkTable *g_tlkTable;

extern unsigned char DAT_00AF1110;

__forceinline void GetText(CTlkTable *table, int id, ECBase::ECString *out)
{
    table->unk1C = DAT_00AF1110;
    table->GetString(id, static_cast<ECBase::ECString *>(out), 0);
}

__forceinline ECBase::ECString LookupText(int id)
{
    ECBase::ECString tmp;
    g_tlkTable->unk1C = DAT_00AF1110;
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
void CVirtualMachineCommands::Register(int index, void *handler, int unused)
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
            return *(int *)((char *)a + 0x20) == *(int *)((char *)b + 0x20);
        }
        if (type == 4)
        {
            return *(int *)((char *)a + 0x20) == *(int *)((char *)b + 0x20);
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
        *fourth = reinterpret_cast<CCObject *>(obj->AsObject())->tagText;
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

// FUNCTION: 0x00653440
int CVirtualMachineCommands::ConnectDebugger()
{
    ECBase::ECString host("127.0.0.1");
    int result = g_clientExoApp->netLayer->ConnectTcpSocket(0, &host, 0x1402);
    EclipseGame *game = EclipseGame::Get();
    if (result != 0)
    {
        reinterpret_cast<Stub *>(game)->NoOp();
    }
    else if (game->LaunchDebugServer())
    {
        result = g_clientExoApp->netLayer->ConnectTcpSocket(result, &host, 0x1402);
        if (result != 0)
            reinterpret_cast<Stub *>(EclipseGame::Get())->NoOp();
    }
    return result;
}

// FUNCTION: 0x004027F0
__declspec(noinline) bool EclipseGame::LaunchDebugServer()
{
    ECBase::ECString args;
    ECBase::ECString path(L"utils/DebugServer.exe");
    static_cast<EngineServices *>(EngineServices::Get())->LaunchProcess(path, args, false);
    return true;
}

// From src/Scripting/0x00653590_CVirtualMachineCommands_DisconnectDebugger.cpp
// FUNCTION: 0x00653590
void CVirtualMachineCommands::DisconnectDebugger()
{
    g_clientExoApp->netLayer->CloseTcpSocket(0);
    ((Stub *)EclipseGame::Get())->NoOp();
}

// From src/Scripting/0x006535C0_CVirtualMachineCommands_SendToDebugger.cpp
// FUNCTION: 0x006535C0
int CVirtualMachineCommands::SendToDebugger(void *buffer, int length)
{
    return g_clientExoApp->netLayer->SendTcpSocket(0, buffer, length);
}

// From src/Scripting/0x006535F0_CVirtualMachineCommands_ReceiveFromDebugger.cpp
// FUNCTION: 0x006535F0
int CVirtualMachineCommands::ReceiveFromDebugger(void *buffer, void *length)
{
    int local = 0;
    CNetLayer *net = g_clientExoApp->netLayer;
    int result = ((ReceiveTcpSocketFn)((void **)*(void **)net)[0x11c / 4])(net, &local, buffer, length);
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

// From
// src/Scripting/0x0066DFB0_CVirtualMachineCommands_DestroyGameDefinedStructure.cpp
// FUNCTION: 0x0066DFB0
void CVirtualMachineCommands::DestroyGameDefinedStructure(int type, void *obj)
{
    if (type == 0)
    {
        if (obj != 0)
        {
            delete static_cast<CScriptEvent *>(obj);
            return;
        }
        return;
    }
    else if (type == 1)
    {
        if (obj != 0)
        {
            reinterpret_cast<Stub *>(obj)->NoOp();
            ::operator delete(obj);
        }
        return;
    }
    else if (type == 2)
    {
        CSCommandHandler *h = g_clientExoApp->aiMaster->commandHandler;
        if (h != 0)
        {
            void *local = obj;
            reinterpret_cast<CommandPool *>(&h->pool)->Release(&local);
            return;
        }
        return;
    }
    else if (type == 3 || type == 4)
    {
        if (obj != 0)
        {
            delete static_cast<CGameEffect *>(obj);
            return;
        }
        return;
    }
}

// FUNCTION: 0x00670940
void CVirtualMachineCommands::ReportMessage(void *text)
{
    AIMaster *master = g_clientExoApp->aiMaster;
    bool differs;
    {
        ReportString empty("");
        differs = ((ECBase::ECString *)text)->operator!=(&empty.value());
    }
    if (differs)
    {
        master->AppendCommaText((const wchar_t *)(text));
    }
}

// FUNCTION: 0x00674AF0
void *CVirtualMachineCommands::CopyGameDefinedStructure(int structureType, void *source)
{
    if (structureType == 0)
    {
        if (source != 0)
        {
            return new CScriptEvent(*(CScriptEvent *)source);
        }
    }
    else if (structureType == 1)
    {
        if (source != 0)
        {
            return new CScriptLocation(*static_cast<const CScriptLocation *>(source));
        }
    }
    else if (structureType == 2)
    {
        if (source != 0)
        {
            CSCommandHandler *h = g_clientExoApp->aiMaster->commandHandler;
            if (h != 0)
            {
                Command *c = (Command *)reinterpret_cast<CommandPool *>(&h->pool)->AllocateCommand();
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

// FUNCTION: 0x00675210
void CVirtualMachineCommands::InitializeCommands()
{
    commandTable = (void **)::operator new(0xd7c);
    for (int i = 0; i < 0x35f; ++i)
    {
        commandTable[i] = 0;
    }
    Register(0, HandlerAddress(&ScriptCommand::PRINTINTEGER), reinterpret_cast<int>("COMMAND_PRINTINTEGER"));
    Register(1, HandlerAddress(&ScriptCommand::PRINTFLOAT), reinterpret_cast<int>("COMMAND_PRINTFLOAT"));
    Register(2, HandlerAddress(&ScriptCommand::PRINTSTRING), reinterpret_cast<int>("COMMAND_PRINTSTRING"));
    Register(3, HandlerAddress(&ScriptCommand::PRINTOBJECT), reinterpret_cast<int>("COMMAND_PRINTOBJECT"));
    Register(4, HandlerAddress(&ScriptCommand::PRINTVECTOR), reinterpret_cast<int>("COMMAND_PRINTVECTOR"));
    Register(5, HandlerAddress(&ScriptCommand::PRINTTOLOG), reinterpret_cast<int>("COMMAND_PRINTTOLOG"));
    Register(0x8f, HandlerAddress(&ScriptCommand::LOGTRACE), reinterpret_cast<int>("COMMAND_LOGTRACE"));
    Register(0x82, HandlerAddress(&ScriptCommand::PRINTTOLOGANDFLUSH),
             reinterpret_cast<int>("COMMAND_PRINTTOLOGANDFLUSH"));
    Register(0x2a2, HandlerAddress(&ScriptCommand::IgnoreString), reinterpret_cast<int>("COMMAND_WARNING"));
    Register(0x2a8, HandlerAddress(&ScriptCommand::PROBE), reinterpret_cast<int>("COMMAND_PROBE"));
    Register(0x2c1, HandlerAddress(&ScriptCommand::GETTIME), reinterpret_cast<int>("COMMAND_GETTIME"));
    Register(0xb0, HandlerAddress(&ScriptCommand::GETLOWRESTIMER), reinterpret_cast<int>("COMMAND_GETLOWRESTIMER"));
    Register(0x51, HandlerAddress(&ScriptCommand::PRINTTOSCREEN), reinterpret_cast<int>("COMMAND_PRINTTOSCREEN"));
    Register(0x52, HandlerAddress(&ScriptCommand::PRINTTOLOGWINDOW), reinterpret_cast<int>("COMMAND_PRINTTOLOGWINDOW"));
    Register(0x2dd, HandlerAddress(&ScriptCommand::PRINTRESOURCE), reinterpret_cast<int>("COMMAND_PRINTRESOURCE"));
    Register(0xae, HandlerAddress(&ScriptCommand::IgnoreString), reinterpret_cast<int>("COMMAND_SENDTORUNDB"));
    Register(0xaf, HandlerAddress(&ScriptCommand::SENDGAMEEVENTTORUNDB),
             reinterpret_cast<int>("COMMAND_SENDGAMEEVENTTORUNDB"));
    Register(599, HandlerAddress(&ScriptCommand::TAKESCREENSHOT), reinterpret_cast<int>("COMMAND_TAKESCREENSHOT"));
    Register(0x334, HandlerAddress(&ScriptCommand::SCREENSHOT), reinterpret_cast<int>("COMMAND_SCREENSHOT"));
    Register(0x14b, HandlerAddress(&ScriptCommand::GETDEBUGHELPERSENABLED),
             reinterpret_cast<int>("COMMAND_GETDEBUGHELPERSENABLED"));
    Register(6, HandlerAddress(&ScriptCommand::ASSIGNFUNCTION), reinterpret_cast<int>("COMMAND_ASSIGNFUNCTION"));
    Register(7, HandlerAddress(&ScriptCommand::DELAYFUNCTION), reinterpret_cast<int>("COMMAND_DELAYFUNCTION"));
    Register(8, HandlerAddress(&ScriptCommand::EXECUTESCRIPT), reinterpret_cast<int>("COMMAND_EXECUTESCRIPT"));
    Register(9, HandlerAddress(&ScriptCommand::GETM2DASTRING), reinterpret_cast<int>("COMMAND_GETM2DASTRING"));
    Register(0xd, HandlerAddress(&ScriptCommand::GETM2DARESOURCE), reinterpret_cast<int>("COMMAND_GETM2DARESOURCE"));
    Register(0x29b, HandlerAddress(&ScriptCommand::GETM2DAINT), reinterpret_cast<int>("COMMAND_GETM2DAINT"));
    Register(0x8a, HandlerAddress(&ScriptCommand::GETM2DAFLOAT), reinterpret_cast<int>("COMMAND_GETM2DAFLOAT"));
    Register(0xb, HandlerAddress(&ScriptCommand::GETM2DAROWS), reinterpret_cast<int>("COMMAND_GETM2DAROWS"));
    Register(0xc, HandlerAddress(&ScriptCommand::GETM2DACOLUMNS), reinterpret_cast<int>("COMMAND_GETM2DACOLUMNS"));
    Register(0xe, HandlerAddress(&ScriptCommand::GETTLKTABLESTRING),
             reinterpret_cast<int>("COMMAND_GETTLKTABLESTRING"));
    Register(0xf, HandlerAddress(&ScriptCommand::GETGAMEDIFFICULTY),
             reinterpret_cast<int>("COMMAND_GETGAMEDIFFICULTY"));
    Register(0x353, HandlerAddress(&ScriptCommand::GETGRAPHICSDETAILLEVEL),
             reinterpret_cast<int>("COMMAND_GETGRAPHICSDETAILLEVEL"));
    Register(0x10, HandlerAddress(&ScriptCommand::DEBUGSPAWNDEBUGGER),
             reinterpret_cast<int>("COMMAND_DEBUGSPAWNDEBUGGER"));
    Register(0x2c0, HandlerAddress(&ScriptCommand::CONSOLECOMMAND), reinterpret_cast<int>("COMMAND_CONSOLECOMMAND"));
    Register(0x91, HandlerAddress(&ScriptCommand::GETCURRENTSCRIPTNAME),
             reinterpret_cast<int>("COMMAND_GETCURRENTSCRIPTNAME"));
    Register(0x134, HandlerAddress(&ScriptCommand::GETCURRENTSCRIPTRESOURCE),
             reinterpret_cast<int>("COMMAND_GETCURRENTSCRIPTRESOURCE"));
    Register(0x25a, HandlerAddress(&ScriptCommand::GETGAMEPLOTASSIST),
             reinterpret_cast<int>("COMMAND_GETGAMEPLOTASSIST"));
    Register(0x349, HandlerAddress(&ScriptCommand::GETHASHEDM2DAINT),
             reinterpret_cast<int>("COMMAND_GETHASHEDM2DAINT"));
    Register(0x358, HandlerAddress(&ScriptCommand::GETM2DAROWIDFROMROWINDEX),
             reinterpret_cast<int>("COMMAND_GETM2DAROWIDFROMROWINDEX"));
    Register(0x11, HandlerAddress(&ScriptCommand::GETFACING), reinterpret_cast<int>("COMMAND_GETFACING"));
    Register(0x12, HandlerAddress(&ScriptCommand::SETFACING), reinterpret_cast<int>("COMMAND_SETFACING"));
    Register(0x290, HandlerAddress(&ScriptCommand::GETORIENTATION), reinterpret_cast<int>("COMMAND_GETORIENTATION"));
    Register(0x291, HandlerAddress(&ScriptCommand::SETORIENTATION), reinterpret_cast<int>("COMMAND_SETORIENTATION"));
    Register(0x15, HandlerAddress(&ScriptCommand::GETPOSITION), reinterpret_cast<int>("COMMAND_GETPOSITION"));
    Register(0x16, HandlerAddress(&ScriptCommand::SETPOSITION), reinterpret_cast<int>("COMMAND_SETPOSITION"));
    Register(0x17, HandlerAddress(&ScriptCommand::SETFACINGPOSITION),
             reinterpret_cast<int>("COMMAND_SETFACINGPOSITION"));
    Register(0x18, HandlerAddress(&ScriptCommand::SETFACINGOBJECT), reinterpret_cast<int>("COMMAND_SETFACINGOBJECT"));
    Register(0xa1, HandlerAddress(&ScriptCommand::GETANGLEBETWEENOBJECTS),
             reinterpret_cast<int>("COMMAND_GETANGLEBETWEENOBJECTS"));
    Register(0x19, HandlerAddress(&ScriptCommand::RANDOM), reinterpret_cast<int>("COMMAND_RANDOM"));
    Register(0x2ff, HandlerAddress(&ScriptCommand::RANDOMFLOAT), reinterpret_cast<int>("COMMAND_RANDOMFLOAT"));
    Register(0x1a, HandlerAddress(&ScriptCommand::ABS), reinterpret_cast<int>("COMMAND_ABS"));
    Register(0x1b, HandlerAddress(&ScriptCommand::FABS), reinterpret_cast<int>("COMMAND_FABS"));
    Register(0x1c, HandlerAddress(&ScriptCommand::COS), reinterpret_cast<int>("COMMAND_COS"));
    Register(0x1d, HandlerAddress(&ScriptCommand::SIN), reinterpret_cast<int>("COMMAND_SIN"));
    Register(0x1e, HandlerAddress(&ScriptCommand::TAN), reinterpret_cast<int>("COMMAND_TAN"));
    Register(0x1f, HandlerAddress(&ScriptCommand::ACOS), reinterpret_cast<int>("COMMAND_ACOS"));
    Register(0x20, HandlerAddress(&ScriptCommand::ASIN), reinterpret_cast<int>("COMMAND_ASIN"));
    Register(0x21, HandlerAddress(&ScriptCommand::ATAN), reinterpret_cast<int>("COMMAND_ATAN"));
    Register(0x22, HandlerAddress(&ScriptCommand::LOG), reinterpret_cast<int>("COMMAND_LOG"));
    Register(0x23, HandlerAddress(&ScriptCommand::POW), reinterpret_cast<int>("COMMAND_POW"));
    Register(0x24, HandlerAddress(&ScriptCommand::SQRT), reinterpret_cast<int>("COMMAND_SQRT"));
    Register(0x25, HandlerAddress(&ScriptCommand::GETDISTANCEBETWEENOBJECTS),
             reinterpret_cast<int>("COMMAND_GETDISTANCEBETWEENOBJECTS"));
    Register(0x26, HandlerAddress(&ScriptCommand::GETDISTANCEBETWEENLOCATIONS),
             reinterpret_cast<int>("COMMAND_GETDISTANCEBETWEENLOCATIONS"));
    Register(0x27, HandlerAddress(&ScriptCommand::INTRIGGER), reinterpret_cast<int>("COMMAND_INTRIGGER"));
    Register(0x28, HandlerAddress(&ScriptCommand::ISVECTOREMPTY), reinterpret_cast<int>("COMMAND_ISVECTOREMPTY"));
    Register(0x29, HandlerAddress(&ScriptCommand::VECTOR), reinterpret_cast<int>("COMMAND_VECTOR"));
    Register(0x2a, HandlerAddress(&ScriptCommand::GETVECTORMAGNITUDE),
             reinterpret_cast<int>("COMMAND_GETVECTORMAGNITUDE"));
    Register(0x2b, HandlerAddress(&ScriptCommand::GETVECTORNORMALIZE),
             reinterpret_cast<int>("COMMAND_GETVECTORNORMALIZE"));
    Register(0x2c, HandlerAddress(&ScriptCommand::ANGLETOVECTOR), reinterpret_cast<int>("COMMAND_ANGLETOVECTOR"));
    Register(0x2d, HandlerAddress(&ScriptCommand::VECTORTOANGLE), reinterpret_cast<int>("COMMAND_VECTORTOANGLE"));
    Register(0x2e, HandlerAddress(&ScriptCommand::CHECKLINEOFSIGHTOBJECT),
             reinterpret_cast<int>("COMMAND_CHECKLINEOFSIGHTOBJECT"));
    Register(0x2f, HandlerAddress(&ScriptCommand::CHECKLINEOFSIGHTPOSITION),
             reinterpret_cast<int>("COMMAND_CHECKLINEOFSIGHTPOSITION"));
    Register(0x30, HandlerAddress(&ScriptCommand::INTTOFLOAT), reinterpret_cast<int>("COMMAND_INTTOFLOAT"));
    Register(0x31, HandlerAddress(&ScriptCommand::FLOATTOINT), reinterpret_cast<int>("COMMAND_FLOATTOINT"));
    Register(0x32, HandlerAddress(&ScriptCommand::INTTOSTRING), reinterpret_cast<int>("COMMAND_INTTOSTRING"));
    Register(0x95, HandlerAddress(&ScriptCommand::TOSTRING), reinterpret_cast<int>("COMMAND_TOSTRING"));
    Register(0x33, HandlerAddress(&ScriptCommand::StringToInt), reinterpret_cast<int>("COMMAND_STRINGTOINT"));
    Register(0x34, HandlerAddress(&ScriptCommand::FLOATTOSTRING), reinterpret_cast<int>("COMMAND_FLOATTOSTRING"));
    Register(0x35, HandlerAddress(&ScriptCommand::STRINGTOFLOAT), reinterpret_cast<int>("COMMAND_STRINGTOFLOAT"));
    Register(0x36, HandlerAddress(&ScriptCommand::OBJECTTOSTRING), reinterpret_cast<int>("COMMAND_OBJECTTOSTRING"));
    Register(0x37, HandlerAddress(&ScriptCommand::VECTORTOSTRING), reinterpret_cast<int>("COMMAND_VECTORTOSTRING"));
    Register(0x38, HandlerAddress(&ScriptCommand::STRINGTOVECTOR), reinterpret_cast<int>("COMMAND_STRINGTOVECTOR"));
    Register(0x39, HandlerAddress(&ScriptCommand::INTTOHEXSTRING), reinterpret_cast<int>("COMMAND_INTTOHEXSTRING"));
    Register(0x3a, HandlerAddress(&ScriptCommand::StringToInt), reinterpret_cast<int>("COMMAND_HEXSTRINGTOINT"));
    Register(0x3b, HandlerAddress(&ScriptCommand::CHARTOINT), reinterpret_cast<int>("COMMAND_CHARTOINT"));
    Register(0x3c, HandlerAddress(&ScriptCommand::INTTOCHAR), reinterpret_cast<int>("COMMAND_INTTOCHAR"));
    Register(0x3d, HandlerAddress(&ScriptCommand::FEETTOMETERS), reinterpret_cast<int>("COMMAND_FEETTOMETERS"));
    Register(0x3e, HandlerAddress(&ScriptCommand::YARDSTOMETERS), reinterpret_cast<int>("COMMAND_YARDSTOMETERS"));
    Register(0x2dc, HandlerAddress(&ScriptCommand::RESOURCETOSTRING),
             reinterpret_cast<int>("COMMAND_RESOURCETOSTRING"));
    Register(0x17f, HandlerAddress(&ScriptCommand::SPLITSTRING), reinterpret_cast<int>("COMMAND_SPLITSTRING"));
    Register(0x3f, HandlerAddress(&ScriptCommand::GETLOCALINT), reinterpret_cast<int>("COMMAND_GETLOCALINT"));
    Register(0x40, HandlerAddress(&ScriptCommand::SETLOCALINT), reinterpret_cast<int>("COMMAND_SETLOCALINT"));
    Register(0x42, HandlerAddress(&ScriptCommand::GETLOCALFLOAT), reinterpret_cast<int>("COMMAND_GETLOCALFLOAT"));
    Register(0x43, HandlerAddress(&ScriptCommand::SETLOCALFLOAT), reinterpret_cast<int>("COMMAND_SETLOCALFLOAT"));
    Register(0x45, HandlerAddress(&ScriptCommand::GETLOCALSTRING), reinterpret_cast<int>("COMMAND_GETLOCALSTRING"));
    Register(0x46, HandlerAddress(&ScriptCommand::SETLOCALSTRING), reinterpret_cast<int>("COMMAND_SETLOCALSTRING"));
    Register(0x48, HandlerAddress(&ScriptCommand::GETLOCALOBJECT), reinterpret_cast<int>("COMMAND_GETLOCALOBJECT"));
    Register(0x49, HandlerAddress(&ScriptCommand::SETLOCALOBJECT), reinterpret_cast<int>("COMMAND_SETLOCALOBJECT"));
    Register(0x4b, HandlerAddress(&ScriptCommand::GETLOCALLOCATION), reinterpret_cast<int>("COMMAND_GETLOCALLOCATION"));
    Register(0x4c, HandlerAddress(&ScriptCommand::SETLOCALLOCATION), reinterpret_cast<int>("COMMAND_SETLOCALLOCATION"));
    Register(0x4e, HandlerAddress(&ScriptCommand::GETLOCALPLAYER), reinterpret_cast<int>("COMMAND_GETLOCALPLAYER"));
    Register(0x4f, HandlerAddress(&ScriptCommand::SETLOCALPLAYER), reinterpret_cast<int>("COMMAND_SETLOCALPLAYER"));
    Register(0x54, HandlerAddress(&ScriptCommand::GETLOCALEVENT), reinterpret_cast<int>("COMMAND_GETLOCALEVENT"));
    Register(0x55, HandlerAddress(&ScriptCommand::SETLOCALEVENT), reinterpret_cast<int>("COMMAND_SETLOCALEVENT"));
    Register(0x57, HandlerAddress(&ScriptCommand::GETLOCALCOMMAND), reinterpret_cast<int>("COMMAND_GETLOCALCOMMAND"));
    Register(0x58, HandlerAddress(&ScriptCommand::SETLOCALCOMMAND), reinterpret_cast<int>("COMMAND_SETLOCALCOMMAND"));
    Register(0x5a, HandlerAddress(&ScriptCommand::GETLOCALEFFECT), reinterpret_cast<int>("COMMAND_GETLOCALEFFECT"));
    Register(0x5b, HandlerAddress(&ScriptCommand::SETLOCALEFFECT), reinterpret_cast<int>("COMMAND_SETLOCALEFFECT"));
    Register(0x5d, (void *)0, reinterpret_cast<int>("COMMAND_GETLOCALITEMPROPERTY"));
    Register(0x5e, (void *)0, reinterpret_cast<int>("COMMAND_SETLOCALITEMPROPERTY"));
    Register(0x2e0, HandlerAddress(&ScriptCommand::GETLOCALRESOURCE),
             reinterpret_cast<int>("COMMAND_GETLOCALRESOURCE"));
    Register(0x2e1, HandlerAddress(&ScriptCommand::SETLOCALRESOURCE),
             reinterpret_cast<int>("COMMAND_SETLOCALRESOURCE"));
    Register(0x60, HandlerAddress(&ScriptCommand::GETSTRINGLENGTH), reinterpret_cast<int>("COMMAND_GETSTRINGLENGTH"));
    Register(0x61, HandlerAddress(&ScriptCommand::STRINGUPPERCASE), reinterpret_cast<int>("COMMAND_STRINGUPPERCASE"));
    Register(0x62, HandlerAddress(&ScriptCommand::STRINGLOWERCASE), reinterpret_cast<int>("COMMAND_STRINGLOWERCASE"));
    Register(99, HandlerAddress(&ScriptCommand::STRINGRIGHT), reinterpret_cast<int>("COMMAND_STRINGRIGHT"));
    Register(100, HandlerAddress(&ScriptCommand::STRINGLEFT), reinterpret_cast<int>("COMMAND_STRINGLEFT"));
    Register(0x65, HandlerAddress(&ScriptCommand::INSERTSTRING), reinterpret_cast<int>("COMMAND_INSERTSTRING"));
    Register(0x66, HandlerAddress(&ScriptCommand::SUBSTRING), reinterpret_cast<int>("COMMAND_SUBSTRING"));
    Register(0x67, HandlerAddress(&ScriptCommand::FINDSUBSTRING), reinterpret_cast<int>("COMMAND_FINDSUBSTRING"));
    Register(0x68, HandlerAddress(&ScriptCommand::ISSTRINGEMPTY), reinterpret_cast<int>("COMMAND_ISSTRINGEMPTY"));
    Register(0xb3, HandlerAddress(&ScriptCommand::GETSTRINGBYSTRID), reinterpret_cast<int>("COMMAND_GETSTRINGBYSTRID"));
    Register(0x69, HandlerAddress(&ScriptCommand::SIGNALEVENT), reinterpret_cast<int>("COMMAND_SIGNALEVENT"));
    Register(0x6a, HandlerAddress(&ScriptCommand::EVENT), reinterpret_cast<int>("COMMAND_EVENT"));
    Register(0x6b, HandlerAddress(&ScriptCommand::ISEVENTVALID), reinterpret_cast<int>("COMMAND_ISEVENTVALID"));
    Register(0x6c, HandlerAddress(&ScriptCommand::GETCURRENTEVENT), reinterpret_cast<int>("COMMAND_GETCURRENTEVENT"));
    Register(0x6d, HandlerAddress(&ScriptCommand::GETEVENTCREATOR), reinterpret_cast<int>("COMMAND_GETEVENTCREATOR"));
    Register(0x6e, HandlerAddress(&ScriptCommand::SETEVENTCREATOR), reinterpret_cast<int>("COMMAND_SETEVENTCREATOR"));
    Register(0x6f, HandlerAddress(&ScriptCommand::GETEVENTTYPE), reinterpret_cast<int>("COMMAND_GETEVENTTYPE"));
    Register(0x70, HandlerAddress(&ScriptCommand::SETEVENTTYPE), reinterpret_cast<int>("COMMAND_SETEVENTTYPE"));
    Register(0x71, HandlerAddress(&ScriptCommand::GETEVENTINTEGER), reinterpret_cast<int>("COMMAND_GETEVENTINTEGER"));
    Register(0x72, HandlerAddress(&ScriptCommand::SETEVENTINTEGER), reinterpret_cast<int>("COMMAND_SETEVENTINTEGER"));
    Register(0x73, HandlerAddress(&ScriptCommand::GETEVENTFLOAT), reinterpret_cast<int>("COMMAND_GETEVENTFLOAT"));
    Register(0x74, HandlerAddress(&ScriptCommand::SETEVENTFLOAT), reinterpret_cast<int>("COMMAND_SETEVENTFLOAT"));
    Register(0x75, HandlerAddress(&ScriptCommand::GETEVENTOBJECT), reinterpret_cast<int>("COMMAND_GETEVENTOBJECT"));
    Register(0x76, HandlerAddress(&ScriptCommand::SETEVENTOBJECT), reinterpret_cast<int>("COMMAND_SETEVENTOBJECT"));
    Register(0x77, HandlerAddress(&ScriptCommand::GETEVENTSTRING), reinterpret_cast<int>("COMMAND_GETEVENTSTRING"));
    Register(0x78, HandlerAddress(&ScriptCommand::SETEVENTSTRING), reinterpret_cast<int>("COMMAND_SETEVENTSTRING"));
    Register(0x83, HandlerAddress(&ScriptCommand::GETEVENTLOCATION), reinterpret_cast<int>("COMMAND_GETEVENTLOCATION"));
    Register(0x84, HandlerAddress(&ScriptCommand::SETEVENTLOCATION), reinterpret_cast<int>("COMMAND_SETEVENTLOCATION"));
    Register(0x2df, HandlerAddress(&ScriptCommand::GETEVENTRESOURCE),
             reinterpret_cast<int>("COMMAND_GETEVENTRESOURCE"));
    Register(0x2de, HandlerAddress(&ScriptCommand::SETEVENTRESOURCE),
             reinterpret_cast<int>("COMMAND_SETEVENTRESOURCE"));
    Register(0x79, HandlerAddress(&ScriptCommand::HANDLEEVENT), reinterpret_cast<int>("COMMAND_HANDLEEVENT"));
    Register(0x7a, HandlerAddress(&ScriptCommand::SETEVENTSCRIPT), reinterpret_cast<int>("COMMAND_SETEVENTSCRIPT"));
    Register(0x7b, HandlerAddress(&ScriptCommand::ENABLEEVENT), reinterpret_cast<int>("COMMAND_ENABLEEVENT"));
    Register(0x7c, HandlerAddress(&ScriptCommand::REGISTEREVENTLISTENER),
             reinterpret_cast<int>("COMMAND_REGISTEREVENTLISTENER"));
    Register(0x7d, HandlerAddress(&ScriptCommand::UNREGISTEREVENTLISTENER),
             reinterpret_cast<int>("COMMAND_UNREGISTEREVENTLISTENER"));
    Register(0x7e, HandlerAddress(&ScriptCommand::GETEVENTTARGET), reinterpret_cast<int>("COMMAND_GETEVENTTARGET"));
    Register(0x80, HandlerAddress(&ScriptCommand::DELAYEVENT), reinterpret_cast<int>("COMMAND_DELAYEVENT"));
    Register(0x85, HandlerAddress(&ScriptCommand::HANDLEEVENT_STRING),
             reinterpret_cast<int>("COMMAND_HANDLEEVENT_STRING"));
    Register(0xce, HandlerAddress(&ScriptCommand::ISOBJECTVALID), reinterpret_cast<int>("COMMAND_ISOBJECTVALID"));
    Register(0xcf, HandlerAddress(&ScriptCommand::GETOBJECTTYPE), reinterpret_cast<int>("COMMAND_GETOBJECTTYPE"));
    Register(0xd0, HandlerAddress(&ScriptCommand::GETRESREF), reinterpret_cast<int>("COMMAND_GETRESREF"));
    Register(0x346, HandlerAddress(&ScriptCommand::GETNAMESTRREF), reinterpret_cast<int>("COMMAND_GETNAMESTRREF"));
    Register(0xd1, HandlerAddress(&ScriptCommand::GETTAG), reinterpret_cast<int>("COMMAND_GETTAG"));
    Register(0xd2, HandlerAddress(&ScriptCommand::SETTAG), reinterpret_cast<int>("COMMAND_SETTAG"));
    Register(0x132, HandlerAddress(&ScriptCommand::CREATEOBJECT), reinterpret_cast<int>("COMMAND_CREATEOBJECT"));
    Register(0xd3, HandlerAddress(&ScriptCommand::GETOBJECTBYTAG), reinterpret_cast<int>("COMMAND_GETOBJECTBYTAG"));
    Register(0xd4, HandlerAddress(&ScriptCommand::CREATEITEMONOBJECT),
             reinterpret_cast<int>("COMMAND_CREATEITEMONOBJECT"));
    Register(0xd5, HandlerAddress(&ScriptCommand::CREATEPOOL), reinterpret_cast<int>("COMMAND_CREATEPOOL"));
    Register(0xd6, HandlerAddress(&ScriptCommand::DESTROYOBJECT), reinterpret_cast<int>("COMMAND_DESTROYOBJECT"));
    Register(0xd7, HandlerAddress(&ScriptCommand::ISDESTROYABLE), reinterpret_cast<int>("COMMAND_ISDESTROYABLE"));
    Register(0xd8, HandlerAddress(&ScriptCommand::SETDESTROYABLE), reinterpret_cast<int>("COMMAND_SETDESTROYABLE"));
    Register(0xd9, HandlerAddress(&ScriptCommand::ISPLOT), reinterpret_cast<int>("COMMAND_ISPLOT"));
    Register(0xda, HandlerAddress(&ScriptCommand::SETPLOT), reinterpret_cast<int>("COMMAND_SETPLOT"));
    Register(0xdb, HandlerAddress(&ScriptCommand::ISIMMORTAL), reinterpret_cast<int>("COMMAND_ISIMMORTAL"));
    Register(0xdc, HandlerAddress(&ScriptCommand::SETIMMORTAL), reinterpret_cast<int>("COMMAND_SETIMMORTAL"));
    Register(0xdd, HandlerAddress(&ScriptCommand::GETAILEVEL), reinterpret_cast<int>("COMMAND_GETAILEVEL"));
    Register(0xde, HandlerAddress(&ScriptCommand::SETAILEVEL), reinterpret_cast<int>("COMMAND_SETAILEVEL"));
    Register(0xdf, HandlerAddress(&ScriptCommand::GetAreaOrAttackTarget), reinterpret_cast<int>("COMMAND_GETAREA"));
    Register(0xe0, HandlerAddress(&ScriptCommand::GETMODULE), reinterpret_cast<int>("COMMAND_GETMODULE"));
    Register(0xe2, HandlerAddress(&CSCommandHandler::AppearStart), reinterpret_cast<int>("COMMAND_ISITEMIDENTIFIED"));
    Register(0xe3, HandlerAddress(&CSCommandHandler::AppearStart), reinterpret_cast<int>("COMMAND_SETITEMIDENTIFIED"));
    Register(0xe4, HandlerAddress(&CSCommandHandler::AppearStart),
             reinterpret_cast<int>("COMMAND_GETITEMIDENTIFYLOREDIFFICULTY"));
    Register(0xe5, HandlerAddress(&CSCommandHandler::AppearStart),
             reinterpret_cast<int>("COMMAND_SETITEMIDENTIFYLOREDIFFICULTY"));
    Register(0xe6, HandlerAddress(&CSCommandHandler::AppearStart), reinterpret_cast<int>("COMMAND_RESTOREOBJECT"));
    Register(0xe7, HandlerAddress(&CSCommandHandler::AppearStart),
             reinterpret_cast<int>("COMMAND_GETCREATURESTEALTHMODE"));
    Register(0xe8, HandlerAddress(&CSCommandHandler::AppearStart),
             reinterpret_cast<int>("COMMAND_ISCREATURESKILLSUCCESSFUL"));
    Register(0x2db, HandlerAddress(&ScriptCommand::ISCONJURING), reinterpret_cast<int>("COMMAND_ISCONJURING"));
    Register(0x8d, HandlerAddress(&ScriptCommand::GetObjectProperty), reinterpret_cast<int>("COMMAND_GETACTIVE"));
    Register(0x8c, HandlerAddress(&ScriptCommand::SETACTIVE), reinterpret_cast<int>("COMMAND_SETACTIVE"));
    Register(0x18a, HandlerAddress(&ScriptCommand::SetAttackOrAimLoopDuration),
             reinterpret_cast<int>("COMMAND_SETAIMLOOPDURATION"));
    Register(0x161, HandlerAddress(&ScriptCommand::SetAttackOrAimLoopDuration),
             reinterpret_cast<int>("COMMAND_SETATTACKDURATION"));
    Register(0x2a1, HandlerAddress(&ScriptCommand::FilterOrGetObjectsInShape),
             reinterpret_cast<int>("COMMAND_GETALLOBJECTSINSHAPE"));
    Register(0xc5, HandlerAddress(&ScriptCommand::FilterOrGetObjectsInShape),
             reinterpret_cast<int>("COMMAND_FILTEROBJECTSINSHAPE"));
    Register(0xcd, HandlerAddress(&ScriptCommand::GETCREATURESINMELEERING),
             reinterpret_cast<int>("COMMAND_GETCREATURESINMELEERING"));
    Register(0x25e, HandlerAddress(&ScriptCommand::GETMELEERINGPOSITION),
             reinterpret_cast<int>("COMMAND_GETMELEERINGPOSITION"));
    Register(0xc4, HandlerAddress(&ScriptCommand::PLAYOVERLAYANIMATION),
             reinterpret_cast<int>("COMMAND_PLAYOVERLAYANIMATION"));
    Register(0xbb, HandlerAddress(&ScriptCommand::SETFORCEVISIBLE), reinterpret_cast<int>("COMMAND_SETFORCEVISIBLE"));
    Register(0xc1, HandlerAddress(&ScriptCommand::FireProjectile), reinterpret_cast<int>("COMMAND_FIREPROJECTILE"));
    Register(0x172, HandlerAddress(&ScriptCommand::FireProjectile),
             reinterpret_cast<int>("COMMAND_FIREHOMINGPROJECTILE"));
    Register(0x173, HandlerAddress(&ScriptCommand::SETPROJECTILEIMPACTEVENT),
             reinterpret_cast<int>("COMMAND_SETPROJECTILEIMPACTEVENT"));
    Register(0x2a4, HandlerAddress(&ScriptCommand::SetObjectProperty), reinterpret_cast<int>("COMMAND_SETINTERACTIVE"));
    Register(0x2a5, HandlerAddress(&ScriptCommand::GetObjectProperty), reinterpret_cast<int>("COMMAND_GETINTERACTIVE"));
    Register(0x16b, HandlerAddress(&ScriptCommand::GETISHUMANOID), reinterpret_cast<int>("COMMAND_GETISHUMANOID"));
    Register(0x182, HandlerAddress(&ScriptCommand::SCALEEQUIPPEDITEMS),
             reinterpret_cast<int>("COMMAND_SCALEEQUIPPEDITEMS"));
    Register(0x184, HandlerAddress(&ScriptCommand::ISMOVING), reinterpret_cast<int>("COMMAND_ISMOVING"));
    Register(0xcc, HandlerAddress(&ScriptCommand::UPDATETHREATTABLE),
             reinterpret_cast<int>("COMMAND_UPDATETHREATTABLE"));
    Register(0xcb, HandlerAddress(&ScriptCommand::CLEARENEMYTHREAT), reinterpret_cast<int>("COMMAND_CLEARENEMYTHREAT"));
    Register(0xca, HandlerAddress(&ScriptCommand::CLEARTHREATTABLE), reinterpret_cast<int>("COMMAND_CLEARTHREATTABLE"));
    Register(0xc9, HandlerAddress(&ScriptCommand::GETTHREATTABLESIZE),
             reinterpret_cast<int>("COMMAND_GETTHREATTABLESIZE"));
    Register(200, HandlerAddress(&ScriptCommand::GETTHREATENEMY), reinterpret_cast<int>("COMMAND_GETTHREATENEMY"));
    Register(199, HandlerAddress(&ScriptCommand::GETTHREATVALUEBYINDEX),
             reinterpret_cast<int>("COMMAND_GETTHREATVALUEBYINDEX"));
    Register(0xc6, HandlerAddress(&ScriptCommand::GETTHREATVALUEBYOBJECTID),
             reinterpret_cast<int>("COMMAND_GETTHREATVALUEBYOBJECTID"));
    Register(0xe9, HandlerAddress(&ScriptCommand::GETHEALTH), reinterpret_cast<int>("COMMAND_GETHEALTH"));
    Register(0xea, HandlerAddress(&ScriptCommand::SETHEALTH), reinterpret_cast<int>("COMMAND_SETHEALTH"));
    Register(0xeb, HandlerAddress(&ScriptCommand::GETMAXHEALTH), reinterpret_cast<int>("COMMAND_GETMAXHEALTH"));
    Register(0xec, HandlerAddress(&ScriptCommand::SETMAXHEALTH), reinterpret_cast<int>("COMMAND_SETMAXHEALTH"));
    Register(0xed, HandlerAddress(&ScriptCommand::ISDEAD), reinterpret_cast<int>("COMMAND_ISDEAD"));
    Register(0x146, HandlerAddress(&ScriptCommand::GetObjectProperty), reinterpret_cast<int>("COMMAND_HASDEATHEFFECT"));
    Register(0xee, HandlerAddress(&ScriptCommand::GetCreatureManaOrStamina),
             reinterpret_cast<int>("COMMAND_GETCREATURESTAMINA"));
    Register(0xef, HandlerAddress(&ScriptCommand::SetCreatureManaOrStamina),
             reinterpret_cast<int>("COMMAND_SETCREATURESTAMINA"));
    Register(0xf0, HandlerAddress(&ScriptCommand::GetCreatureMaxManaOrStamina),
             reinterpret_cast<int>("COMMAND_GETCREATUREMAXSTAMINA"));
    Register(0xf1, HandlerAddress(&ScriptCommand::SetCreatureMaxManaOrStamina),
             reinterpret_cast<int>("COMMAND_SETCREATUREMAXSTAMINA"));
    Register(0xf2, HandlerAddress(&ScriptCommand::GetCreatureManaOrStamina),
             reinterpret_cast<int>("COMMAND_GETCREATUREMANA"));
    Register(0xf3, HandlerAddress(&ScriptCommand::SetCreatureManaOrStamina),
             reinterpret_cast<int>("COMMAND_SETCREATUREMANA"));
    Register(0xf4, HandlerAddress(&ScriptCommand::GetCreatureMaxManaOrStamina),
             reinterpret_cast<int>("COMMAND_GETCREATUREMAXMANA"));
    Register(0xf5, HandlerAddress(&ScriptCommand::SetCreatureMaxManaOrStamina),
             reinterpret_cast<int>("COMMAND_SETCREATUREMAXMANA"));
    Register(0xf8, HandlerAddress(&ScriptCommand::GETCREATUREATTRIBUTE),
             reinterpret_cast<int>("COMMAND_GETCREATUREATTRIBUTE"));
    Register(0x2e2, HandlerAddress(&ScriptCommand::GETCREATUREPROPERTY),
             reinterpret_cast<int>("COMMAND_GETCREATUREPROPERTY"));
    Register(0x2e3, HandlerAddress(&ScriptCommand::GETCREATUREPROPERTYTYPE),
             reinterpret_cast<int>("COMMAND_GETCREATUREPROPERTYTYPE"));
    Register(0x2e4, HandlerAddress(&ScriptCommand::SETCREATUREPROPERTY),
             reinterpret_cast<int>("COMMAND_SETCREATUREPROPERTY"));
    Register(0x2e5, HandlerAddress(&ScriptCommand::UPDATECREATUREPROPERTY),
             reinterpret_cast<int>("COMMAND_UPDATECREATUREPROPERTY"));
    Register(0xf9, (void *)0, reinterpret_cast<int>("COMMAND_HASSPELL"));
    Register(0xfa, (void *)0, reinterpret_cast<int>("COMMAND_ADDSPELL"));
    Register(0xfb, (void *)0, reinterpret_cast<int>("COMMAND_REMOVESPELL"));
    Register(0xfc, HandlerAddress(&ScriptCommand::HasAddOrRemoveAbility),
             reinterpret_cast<int>("COMMAND_GETHASABILITY"));
    Register(0x262, HandlerAddress(&ScriptCommand::ISABILITYAVAILABLE),
             reinterpret_cast<int>("COMMAND_ISABILITYAVAILABLE"));
    Register(0xfd, HandlerAddress(&ScriptCommand::HasAddOrRemoveAbility), reinterpret_cast<int>("COMMAND_ADDABILITY"));
    Register(0xfe, HandlerAddress(&ScriptCommand::HasAddOrRemoveAbility),
             reinterpret_cast<int>("COMMAND_REMOVEABILITY"));
    Register(0x267, HandlerAddress(&ScriptCommand::GetObjectProperty),
             reinterpret_cast<int>("COMMAND_GETABILITYCOUNT"));
    Register(0x35b, HandlerAddress(&ScriptCommand::GETABILITYLIST), reinterpret_cast<int>("COMMAND_GETABILITYLIST"));
    Register(0xff, (void *)0, reinterpret_cast<int>("COMMAND_GETCREATURESKILLRANK"));
    Register(0x100, (void *)0, reinterpret_cast<int>("COMMAND_SETCREATURESKILLRANK"));
    Register(0x101, (void *)0, reinterpret_cast<int>("COMMAND_SETCREATUREXP"));
    Register(0x102, (void *)0, reinterpret_cast<int>("COMMAND_GETCREATUREXP"));
    Register(0x103, (void *)0, reinterpret_cast<int>("COMMAND_ADDCREATUREXP"));
    Register(0x104, (void *)0, reinterpret_cast<int>("COMMAND_REMOVECREATUREXP"));
    Register(0x105, (void *)0, reinterpret_cast<int>("COMMAND_GETCREATUREALIGNMENT"));
    Register(0x106, (void *)0, reinterpret_cast<int>("COMMAND_SETCREATUREALIGNMENT"));
    Register(0xb7, HandlerAddress(&ScriptCommand::GETCREATURERANK), reinterpret_cast<int>("COMMAND_GETCREATURERANK"));
    Register(0x2fe, HandlerAddress(&ScriptCommand::SETCREATURERANK), reinterpret_cast<int>("COMMAND_SETCREATURERANK"));
    Register(0xb8, HandlerAddress(&ScriptCommand::GETCANDIEPERMANENTLY),
             reinterpret_cast<int>("COMMAND_GETCANDIEPERMANENTLY"));
    Register(0x2fb, HandlerAddress(&ScriptCommand::GETCOMBATANTTYPE),
             reinterpret_cast<int>("COMMAND_GETCOMBATANTTYPE"));
    Register(0x13b, HandlerAddress(&ScriptCommand::GETCREATURETREASURECATEGORY),
             reinterpret_cast<int>("COMMAND_GETCREATURETREASURECATEGORY"));
    Register(0x145, HandlerAddress(&ScriptCommand::SETCLASSRANK), reinterpret_cast<int>("COMMAND_SETCLASSRANK"));
    Register(0x26f, HandlerAddress(&ScriptCommand::GETCLASSRANK), reinterpret_cast<int>("COMMAND_GETCLASSRANK"));
    Register(0x16c, HandlerAddress(&ScriptCommand::SHOWASALLYONMAP), reinterpret_cast<int>("COMMAND_SHOWASALLYONMAP"));
    Register(0x27d, HandlerAddress(&ScriptCommand::BACKGROUNDDEFAULTSINDEX),
             reinterpret_cast<int>("COMMAND_BACKGROUNDDEFAULTSINDEX"));
    Register(0x107, HandlerAddress(&ScriptCommand::GETCREATUREGENDER),
             reinterpret_cast<int>("COMMAND_GETCREATUREGENDER"));
    Register(0x108, HandlerAddress(&ScriptCommand::SETCREATUREGENDER),
             reinterpret_cast<int>("COMMAND_SETCREATUREGENDER"));
    Register(0x109, (void *)0, reinterpret_cast<int>("COMMAND_GETCREATURESIZE"));
    Register(0x10a, (void *)0, reinterpret_cast<int>("COMMAND_SETCREATURESIZE"));
    Register(0x10b, (void *)0, reinterpret_cast<int>("COMMAND_GETCREATURESPEED"));
    Register(0x10c, (void *)0, reinterpret_cast<int>("COMMAND_SETCREATURESPEED"));
    Register(0x10d, HandlerAddress(&ScriptCommand::GETCREATURERACIALTYPE),
             reinterpret_cast<int>("COMMAND_GETCREATURERACIALTYPE"));
    Register(0x10e, HandlerAddress(&ScriptCommand::SETCREATURERACIALTYPE),
             reinterpret_cast<int>("COMMAND_SETCREATURERACIALTYPE"));
    Register(0x10f, (void *)0, reinterpret_cast<int>("COMMAND_GETCREATUREAGE"));
    Register(0x110, (void *)0, reinterpret_cast<int>("COMMAND_SETCREATUREAGE"));
    Register(0x112, (void *)0, reinterpret_cast<int>("COMMAND_SETCREATUREAPPEARANCE"));
    Register(0x113, HandlerAddress(&ScriptCommand::GETNAME), reinterpret_cast<int>("COMMAND_GETNAME"));
    Register(0x114, HandlerAddress(&ScriptCommand::SETNAME), reinterpret_cast<int>("COMMAND_SETNAME"));
    Register(0x133, HandlerAddress(&ScriptCommand::SETLOCNAME), reinterpret_cast<int>("COMMAND_SETLOCNAME"));
    Register(0x115, (void *)0, reinterpret_cast<int>("COMMAND_GETRANDOMNAME"));
    Register(0x2cf, HandlerAddress(&ScriptCommand::GETCREATUREGORELEVEL),
             reinterpret_cast<int>("COMMAND_GETCREATUREGORELEVEL"));
    Register(0x2d0, HandlerAddress(&ScriptCommand::SETCREATUREGORELEVEL),
             reinterpret_cast<int>("COMMAND_SETCREATUREGORELEVEL"));
    Register(0x96, HandlerAddress(&ScriptCommand::GETAPPEARANCETYPE),
             reinterpret_cast<int>("COMMAND_GETAPPEARANCETYPE"));
    Register(0xb2, HandlerAddress(&ScriptCommand::SETAPPEARANCETYPE),
             reinterpret_cast<int>("COMMAND_SETAPPEARANCETYPE"));
    Register(0xab, HandlerAddress(&ScriptCommand::GETITEMHERALDRY), reinterpret_cast<int>("COMMAND_GETITEMHERALDRY"));
    Register(0xac, HandlerAddress(&ScriptCommand::SETITEMHERALDRY), reinterpret_cast<int>("COMMAND_SETITEMHERALDRY"));
    Register(0x283, HandlerAddress(&ScriptCommand::SetObjectProperty),
             reinterpret_cast<int>("COMMAND_SETCREATUREISGHOST"));
    Register(0x282, HandlerAddress(&ScriptCommand::SetObjectProperty),
             reinterpret_cast<int>("COMMAND_SETCREATUREISSTATUE"));
    Register(0x2be, HandlerAddress(&ScriptCommand::SETCREATURES_TIME_BEFORE_DECAY),
             reinterpret_cast<int>("COMMAND_SETCREATURES_TIME_BEFORE_DECAY"));
    Register(0x2ba, HandlerAddress(&ScriptCommand::SetObjectProperty),
             reinterpret_cast<int>("COMMAND_SETBODYBAG_DECAY_DELAY"));
    Register(0x116, (void *)0, reinterpret_cast<int>("COMMAND_GETAREAPROPERTIES"));
    Register(0x289, (void *)0, reinterpret_cast<int>("COMMAND_SETAREAPROPERTIES"));
    Register(0x2c3, HandlerAddress(&ScriptCommand::GetObjectsInAreaOrAOE),
             reinterpret_cast<int>("COMMAND_GETOBJECTSINAREA"));
    Register(0x2e9, HandlerAddress(&ScriptCommand::DOAREATRANSITION),
             reinterpret_cast<int>("COMMAND_DOAREATRANSITION"));
    Register(0x165, HandlerAddress(&ScriptCommand::LINKAREAMINIMAPS),
             reinterpret_cast<int>("COMMAND_LINKAREAMINIMAPS"));
    Register(0x35a, HandlerAddress(&ScriptCommand::SETSHAREDCHARAREANAME),
             reinterpret_cast<int>("COMMAND_SETSHAREDCHARAREANAME"));
    Register(0x118, (void *)0, reinterpret_cast<int>("COMMAND_GETAREAOFEFFECTCREATOR"));
    Register(0x1bd, HandlerAddress(&ScriptCommand::GETCLUSTERCENTER),
             reinterpret_cast<int>("COMMAND_GETCLUSTERCENTER"));
    Register(0x14e, HandlerAddress(&ScriptCommand::GetObjectProperty), reinterpret_cast<int>("COMMAND_GETAOEFLAGS"));
    Register(0x14f, HandlerAddress(&ScriptCommand::SetObjectProperty), reinterpret_cast<int>("COMMAND_SETAOEFLAGS"));
    Register(0x150, HandlerAddress(&ScriptCommand::IsPerceivingOrInAOE), reinterpret_cast<int>("COMMAND_ISINAOE"));
    Register(0x151, HandlerAddress(&ScriptCommand::GetObjectsInAreaOrAOE),
             reinterpret_cast<int>("COMMAND_GETCREATURESINAOE"));
    Register(0x185, HandlerAddress(&ScriptCommand::GETABILITIESDUETOAOES),
             reinterpret_cast<int>("COMMAND_GETABILITIESDUETOAOES"));
    Register(0x34d, HandlerAddress(&ScriptCommand::SETINDIVIDUALIMPACTAOEEVENT),
             reinterpret_cast<int>("COMMAND_SETINDIVIDUALIMPACTAOEEVENT"));
    Register(0x119, (void *)0, reinterpret_cast<int>("COMMAND_GETOPENSTATE"));
    Register(0x11a, (void *)0, reinterpret_cast<int>("COMMAND_ISUSEABLE"));
    Register(0x11b, (void *)0, reinterpret_cast<int>("COMMAND_SETUSEABLE"));
    Register(0x11c, (void *)0, reinterpret_cast<int>("COMMAND_ISCONTAINER"));
    Register(0x11d, (void *)0, reinterpret_cast<int>("COMMAND_SETCONTAINER"));
    Register(0x11e, HandlerAddress(&ScriptCommand::GETPLACEABLESTATE),
             reinterpret_cast<int>("COMMAND_GETPLACEABLESTATE"));
    Register(0x11f, HandlerAddress(&ScriptCommand::SETPLACEABLESTATE),
             reinterpret_cast<int>("COMMAND_SETPLACEABLESTATE"));
    Register(0x120, (void *)0, reinterpret_cast<int>("COMMAND_GETTRANSITIONTARGET"));
    Register(0x121, (void *)0, reinterpret_cast<int>("COMMAND_SETTRANSITIONTARGET"));
    Register(0x122, (void *)0, reinterpret_cast<int>("COMMAND_ISDOORCOMMANDPOSSIBLE"));
    Register(0x97, HandlerAddress(&ScriptCommand::SETPLACEABLEACTIONRESULT),
             reinterpret_cast<int>("COMMAND_SETPLACEABLEACTIONRESULT"));
    Register(0x98, HandlerAddress(&ScriptCommand::GETPLACEABLEACTION),
             reinterpret_cast<int>("COMMAND_GETPLACEABLEACTION"));
    Register(0x99, HandlerAddress(&ScriptCommand::GETPLACEABLEBASETYPE),
             reinterpret_cast<int>("COMMAND_GETPLACEABLEBASETYPE"));
    Register(0x9a, HandlerAddress(&ScriptCommand::GETPLACEABLEAUTOREMOVEKEY),
             reinterpret_cast<int>("COMMAND_GETPLACEABLEAUTOREMOVEKEY"));
    Register(0x9b, HandlerAddress(&ScriptCommand::GETPLACEABLEKEYREQUIRED),
             reinterpret_cast<int>("COMMAND_GETPLACEABLEKEYREQUIRED"));
    Register(0x9c, HandlerAddress(&ScriptCommand::GETPLACEABLEKEYTAG),
             reinterpret_cast<int>("COMMAND_GETPLACEABLEKEYTAG"));
    Register(0x9d, HandlerAddress(&ScriptCommand::GETPLACEABLEPICKLOCKLEVEL),
             reinterpret_cast<int>("COMMAND_GETPLACEABLEPICKLOCKLEVEL"));
    Register(0x332, HandlerAddress(&ScriptCommand::GETPLACEABLETREASURERANK),
             reinterpret_cast<int>("COMMAND_GETPLACEABLETREASURERANK"));
    Register(0x331, HandlerAddress(&ScriptCommand::GETPLACEABLETREASURECATEGORY),
             reinterpret_cast<int>("COMMAND_GETPLACEABLETREASURECATEGORY"));
    Register(0x164, HandlerAddress(&ScriptCommand::GETPLACEABLEPOPUPTEXT),
             reinterpret_cast<int>("COMMAND_GETPLACEABLEPOPUPTEXT"));
    Register(0x33b, HandlerAddress(&ScriptCommand::GETCREATUREBODYBAG),
             reinterpret_cast<int>("COMMAND_GETCREATUREBODYBAG"));
    Register(0x123, HandlerAddress(&ScriptCommand::GETITEMVALUE), reinterpret_cast<int>("COMMAND_GETITEMVALUE"));
    Register(0x124, (void *)0, reinterpret_cast<int>("COMMAND_GETITEMTYPE"));
    Register(0x125, (void *)0, reinterpret_cast<int>("COMMAND_GETITEMDEFENSEVALUE"));
    Register(0x126, (void *)0, reinterpret_cast<int>("COMMAND_ISWEAPONRANGED"));
    Register(0x127, HandlerAddress(&ScriptCommand::GetObjectProperty),
             reinterpret_cast<int>("COMMAND_ISITEMDROPPABLE"));
    Register(0x128, HandlerAddress(&ScriptCommand::SetObjectProperty),
             reinterpret_cast<int>("COMMAND_SETITEMDROPPABLE"));
    Register(0x129, (void *)0, reinterpret_cast<int>("COMMAND_ISITEMSTOLEN"));
    Register(0x12a, (void *)0, reinterpret_cast<int>("COMMAND_SETITEMSTOLEN"));
    Register(299, HandlerAddress(&ScriptCommand::GetItemStackSizes),
             reinterpret_cast<int>("COMMAND_GETMAXITEMSTACKSIZE"));
    Register(0x28a, (void *)0, reinterpret_cast<int>("COMMAND_SETMAXITEMSTACKSIZE"));
    Register(300, HandlerAddress(&ScriptCommand::GetItemStackSizes), reinterpret_cast<int>("COMMAND_GETITEMSTACKSIZE"));
    Register(0x12d, HandlerAddress(&ScriptCommand::SETITEMSTACKSIZE),
             reinterpret_cast<int>("COMMAND_SETITEMSTACKSIZE"));
    Register(0x12e, (void *)0, reinterpret_cast<int>("COMMAND_HASITEMPROPERTY"));
    Register(0x86, HandlerAddress(&ScriptCommand::GETITEMATTACKRATING),
             reinterpret_cast<int>("COMMAND_GETITEMATTACKRATING"));
    Register(0x87, HandlerAddress(&ScriptCommand::GETBASEITEMTYPE), reinterpret_cast<int>("COMMAND_GETBASEITEMTYPE"));
    Register(0x88, HandlerAddress(&ScriptCommand::GETITEMMATERIALTYPE),
             reinterpret_cast<int>("COMMAND_GETITEMMATERIALTYPE"));
    Register(0x89, HandlerAddress(&ScriptCommand::SETITEMMATERIALTYPE),
             reinterpret_cast<int>("COMMAND_SETITEMMATERIALTYPE"));
    Register(0x171, HandlerAddress(&ScriptCommand::GETITEMMATERIALPROGRESSION),
             reinterpret_cast<int>("COMMAND_GETITEMMATERIALPROGRESSION"));
    Register(0xb4, HandlerAddress(&ScriptCommand::GETITEMSININVENTORY),
             reinterpret_cast<int>("COMMAND_GETITEMSININVENTORY"));
    Register(0xbe, HandlerAddress(&ScriptCommand::GetObjectProperty),
             reinterpret_cast<int>("COMMAND_GETITEMABILITYID"));
    Register(0xbf, HandlerAddress(&ScriptCommand::SETITEMABILITYID), reinterpret_cast<int>("COMMAND_SETITEMABILITYID"));
    Register(0x131, HandlerAddress(&ScriptCommand::GETITEMSTAT), reinterpret_cast<int>("COMMAND_GETITEMSTAT"));
    Register(0x32c, HandlerAddress(&ScriptCommand::CANUSEITEM), reinterpret_cast<int>("COMMAND_CANUSEITEM"));
    Register(0x32d, HandlerAddress(&ScriptCommand::SetObjectProperty),
             reinterpret_cast<int>("COMMAND_SETCRREATURECANUSEITEM"));
    Register(0x285, HandlerAddress(&ScriptCommand::SetObjectProperty), reinterpret_cast<int>("COMMAND_SETITEMDAMAGED"));
    Register(0x286, HandlerAddress(&ScriptCommand::GetObjectProperty), reinterpret_cast<int>("COMMAND_GETITEMDAMAGED"));
    Register(0x281, HandlerAddress(&ScriptCommand::GetObjectProperty),
             reinterpret_cast<int>("COMMAND_ISITEMSTEALABLE"));
    Register(0x170, HandlerAddress(&ScriptCommand::GetObjectProperty), reinterpret_cast<int>("COMMAND_GETITEMUNIQUE"));
    Register(0x335, HandlerAddress(&ScriptCommand::GETITEMSUBITEMS), reinterpret_cast<int>("COMMAND_GETITEMSUBITEMS"));
    Register(0x336, HandlerAddress(&ScriptCommand::ADDITEMSUBITEM), reinterpret_cast<int>("COMMAND_ADDITEMSUBITEM"));
    Register(0x337, HandlerAddress(&ScriptCommand::REMOVEITEMSUBITEM),
             reinterpret_cast<int>("COMMAND_REMOVEITEMSUBITEM"));
    Register(0x154, HandlerAddress(&ScriptCommand::LOADITEMSFROMTEMPLATE),
             reinterpret_cast<int>("COMMAND_LOADITEMSFROMTEMPLATE"));
    Register(0x166, HandlerAddress(&ScriptCommand::GETITEMEQUIPSLOT),
             reinterpret_cast<int>("COMMAND_GETITEMEQUIPSLOT"));
    Register(0x177, HandlerAddress(&ScriptCommand::SETITEMIRREMOVABLE),
             reinterpret_cast<int>("COMMAND_SETITEMIRREMOVABLE"));
    Register(0x178, HandlerAddress(&ScriptCommand::ISITEMIRREMOVABLE),
             reinterpret_cast<int>("COMMAND_ISITEMIRREMOVABLE"));
    Register(0x179, HandlerAddress(&ScriptCommand::SETITEMINDESTRUCTIBLE),
             reinterpret_cast<int>("COMMAND_SETITEMINDESTRUCTIBLE"));
    Register(0x17a, HandlerAddress(&ScriptCommand::ISITEMINDESTRUCTIBLE),
             reinterpret_cast<int>("COMMAND_ISITEMINDESTRUCTIBLE"));
    Register(0x12f, HandlerAddress(&ScriptCommand::ADDITEMPROPERTY), reinterpret_cast<int>("COMMAND_ADDITEMPROPERTY"));
    Register(0x130, HandlerAddress(&ScriptCommand::REMOVEITEMPROPERTY),
             reinterpret_cast<int>("COMMAND_REMOVEITEMPROPERTY"));
    Register(0x13c, HandlerAddress(&ScriptCommand::GETITEMPROPERTIES),
             reinterpret_cast<int>("COMMAND_GETITEMPROPERTIES"));
    Register(0x310, HandlerAddress(&ScriptCommand::GETITEMPROPERTYPOWER),
             reinterpret_cast<int>("COMMAND_GETITEMPROPERTYPOWER"));
    Register(0x18b, HandlerAddress(&ScriptCommand::GETPARTYPOOLLIST),
             reinterpret_cast<int>("COMMAND_GETPARTYPOOLLIST"));
    Register(0x18c, HandlerAddress(&ScriptCommand::ADDTOPARTY), reinterpret_cast<int>("COMMAND_ADDTOPARTY"));
    Register(0x18d, HandlerAddress(&ScriptCommand::REMOVEFROMPARTY), reinterpret_cast<int>("COMMAND_REMOVEFROMPARTY"));
    Register(0x18e, HandlerAddress(&ScriptCommand::GETPARTYSIZE), reinterpret_cast<int>("COMMAND_GETPARTYSIZE"));
    Register(0x1f8, HandlerAddress(&ScriptCommand::GETPARTYLIST), reinterpret_cast<int>("COMMAND_GETPARTYLIST"));
    Register(399, HandlerAddress(&ScriptCommand::GETFOLLOWERSTATE), reinterpret_cast<int>("COMMAND_GETFOLLOWERSTATE"));
    Register(0x2c2, HandlerAddress(&ScriptCommand::SETFOLLOWERSTATE),
             reinterpret_cast<int>("COMMAND_SETFOLLOWERSTATE"));
    Register(400, HandlerAddress(&ScriptCommand::GETFOLLOWERSUBSTATE),
             reinterpret_cast<int>("COMMAND_GETFOLLOWERSUBSTATE"));
    Register(0x90, HandlerAddress(&ScriptCommand::SETFOLLOWERSUBSTATE),
             reinterpret_cast<int>("COMMAND_SETFOLLOWERSUBSTATE"));
    Register(0x92, HandlerAddress(&ScriptCommand::ISFOLLOWERLOCKED), reinterpret_cast<int>("COMMAND_ISFOLLOWERLOCKED"));
    Register(0x93, HandlerAddress(&ScriptCommand::SETFOLLOWERLOCKED),
             reinterpret_cast<int>("COMMAND_SETFOLLOWERLOCKED"));
    Register(0x300, HandlerAddress(&ScriptCommand::GETFOLLOWPARTYLEADER),
             reinterpret_cast<int>("COMMAND_GETFOLLOWPARTYLEADER"));
    Register(0x301, HandlerAddress(&ScriptCommand::SETFOLLOWPARTYLEADER),
             reinterpret_cast<int>("COMMAND_SETFOLLOWPARTYLEADER"));
    Register(0x81, HandlerAddress(&ScriptCommand::ISFOLLOWER), reinterpret_cast<int>("COMMAND_ISFOLLOWER"));
    Register(0x2ca, HandlerAddress(&ScriptCommand::ISCONTROLLED), reinterpret_cast<int>("COMMAND_ISCONTROLLED"));
    Register(0x303, HandlerAddress(&ScriptCommand::SHOWDEATHSCREEN), reinterpret_cast<int>("COMMAND_SHOWDEATHSCREEN"));
    Register(0x141, HandlerAddress(&ScriptCommand::SETDEATHHINT), reinterpret_cast<int>("COMMAND_SETDEATHHINT"));
    Register(0x142, HandlerAddress(&ScriptCommand::SETLOADHINT), reinterpret_cast<int>("COMMAND_SETLOADHINT"));
    Register(0x169, HandlerAddress(&ScriptCommand::IgnoreString), reinterpret_cast<int>("COMMAND_SETLOADIMAGE"));
    Register(0x32e, HandlerAddress(&ScriptCommand::SETCONTROLLABLE), reinterpret_cast<int>("COMMAND_SETCONTROLLABLE"));
    Register(0x32f, HandlerAddress(&ScriptCommand::SETPRIMARYCONTROLLED),
             reinterpret_cast<int>("COMMAND_SETPRIMARYCONTROLLED"));
    Register(0x144, HandlerAddress(&ScriptCommand::ADJUSTFOLLOWERAPPROVAL),
             reinterpret_cast<int>("COMMAND_ADJUSTFOLLOWERAPPROVAL"));
    Register(0x26e, HandlerAddress(&ScriptCommand::GETFOLLOWERAPPROVAL),
             reinterpret_cast<int>("COMMAND_GETFOLLOWERAPPROVAL"));
    Register(0x17e, HandlerAddress(&ScriptCommand::SETFOLLOWERAPPROVALENABLED),
             reinterpret_cast<int>("COMMAND_SETFOLLOWERAPPROVALENABLED"));
    Register(0x33d, HandlerAddress(&ScriptCommand::SETFOLLOWERAPPROVALDESCRIPTION),
             reinterpret_cast<int>("COMMAND_SETFOLLOWERAPPROVALDESCRIPTION"));
    Register(0x270, HandlerAddress(&ScriptCommand::GETPARTYLEADER), reinterpret_cast<int>("COMMAND_GETPARTYLEADER"));
    Register(0x271, HandlerAddress(&ScriptCommand::SETPARTYLEADER), reinterpret_cast<int>("COMMAND_SETPARTYLEADER"));
    Register(0x15f, HandlerAddress(&ScriptCommand::ADDNONPARTYFOLLOWER),
             reinterpret_cast<int>("COMMAND_ADDNONPARTYFOLLOWER"));
    Register(0x160, HandlerAddress(&ScriptCommand::REMOVENONPARTYFOLLOWER),
             reinterpret_cast<int>("COMMAND_REMOVENONPARTYFOLLOWER"));
    Register(0x2d8, HandlerAddress(&ScriptCommand::GETFOLLOWERWOULDBELOCATION),
             reinterpret_cast<int>("COMMAND_GETFOLLOWERWOULDBELOCATION"));
    Register(0x351, HandlerAddress(&ScriptCommand::SETCAMERAZOOM), reinterpret_cast<int>("COMMAND_SETCAMERAZOOM"));
    Register(0x13d, HandlerAddress(&ScriptCommand::GETPACKAGE), reinterpret_cast<int>("COMMAND_GETPACKAGE"));
    Register(0x13e, HandlerAddress(&ScriptCommand::GETPACKAGEAI), reinterpret_cast<int>("COMMAND_GETPACKAGEAI"));
    Register(0x313, HandlerAddress(&ScriptCommand::ISPARTYAIENABLED),
             reinterpret_cast<int>("COMMAND_ISPARTYAIENABLED"));
    Register(0x304, HandlerAddress(&ScriptCommand::GETNUMTACTICS), reinterpret_cast<int>("COMMAND_GETNUMTACTICS"));
    Register(0x305, HandlerAddress(&ScriptCommand::SETNUMTACTICS), reinterpret_cast<int>("COMMAND_SETNUMTACTICS"));
    Register(0x306, HandlerAddress(&ScriptCommand::ISTACTICENABLED), reinterpret_cast<int>("COMMAND_ISTACTICENABLED"));
    Register(0x307, HandlerAddress(&ScriptCommand::GETTACTICTARGETTYPE),
             reinterpret_cast<int>("COMMAND_GETTACTICTARGETTYPE"));
    Register(0x174, HandlerAddress(&ScriptCommand::GETTACTICTARGETOBJECT),
             reinterpret_cast<int>("COMMAND_GETTACTICTARGETOBJECT"));
    Register(0x308, HandlerAddress(&ScriptCommand::GETTACTICCONDITION),
             reinterpret_cast<int>("COMMAND_GETTACTICCONDITION"));
    Register(0x175, HandlerAddress(&ScriptCommand::GETTACTICCONDITIONOBJECT),
             reinterpret_cast<int>("COMMAND_GETTACTICCONDITIONOBJECT"));
    Register(0x309, HandlerAddress(&ScriptCommand::GETTACTICCOMMAND),
             reinterpret_cast<int>("COMMAND_GETTACTICCOMMAND"));
    Register(0x30a, HandlerAddress(&ScriptCommand::GETTACTICCOMMANDPARAM),
             reinterpret_cast<int>("COMMAND_GETTACTICCOMMANDPARAM"));
    Register(0x176, HandlerAddress(&ScriptCommand::GETTACTICCOMMANDITEM),
             reinterpret_cast<int>("COMMAND_GETTACTICCOMMANDITEM"));
    Register(0x13f, HandlerAddress(&ScriptCommand::SETTACTICENTRY), reinterpret_cast<int>("COMMAND_SETTACTICENTRY"));
    Register(0x16d, HandlerAddress(&ScriptCommand::GETTACTICPRESETID),
             reinterpret_cast<int>("COMMAND_GETTACTICPRESETID"));
    Register(0x16e, HandlerAddress(&ScriptCommand::SETTACTICPRESETID),
             reinterpret_cast<int>("COMMAND_SETTACTICPRESETID"));
    Register(0x16f, HandlerAddress(&ScriptCommand::ADDTACTICPRESETID),
             reinterpret_cast<int>("COMMAND_ADDTACTICPRESETID"));
    Register(0x191, HandlerAddress(&ScriptCommand::GETITEMINEQUIPSLOT),
             reinterpret_cast<int>("COMMAND_GETITEMINEQUIPSLOT"));
    Register(0x192, (void *)0, reinterpret_cast<int>("COMMAND_ADDITEMTOINVENTORY"));
    Register(0x193, HandlerAddress(&ScriptCommand::REMOVEITEMFROMINVENTORY),
             reinterpret_cast<int>("COMMAND_REMOVEITEMFROMINVENTORY"));
    Register(0x17b, HandlerAddress(&ScriptCommand::REMOVEITEMSBYTAG),
             reinterpret_cast<int>("COMMAND_REMOVEITEMSBYTAG"));
    Register(0x17c, HandlerAddress(&ScriptCommand::COUNTITEMSBYTAG), reinterpret_cast<int>("COMMAND_COUNTITEMSBYTAG"));
    Register(0x196, HandlerAddress(&ScriptCommand::ADDGOLD), reinterpret_cast<int>("COMMAND_ADDGOLD"));
    Register(0x197, (void *)0, reinterpret_cast<int>("COMMAND_REMOVEGOLD"));
    Register(0x198, HandlerAddress(&ScriptCommand::GETGOLD), reinterpret_cast<int>("COMMAND_GETGOLD"));
    Register(0x199, HandlerAddress(&ScriptCommand::SETGOLD), reinterpret_cast<int>("COMMAND_SETGOLD"));
    Register(0x19a, HandlerAddress(&ScriptCommand::OPENINVENTORY), reinterpret_cast<int>("COMMAND_OPENINVENTORY"));
    Register(0x2a3, HandlerAddress(&ScriptCommand::GETITEMPOSSESSEDBY),
             reinterpret_cast<int>("COMMAND_GETITEMPOSSESSEDBY"));
    Register(0x111, HandlerAddress(&ScriptCommand::SWITCHWEAPONSET), reinterpret_cast<int>("COMMAND_SWITCHWEAPONSET"));
    Register(0xa7, HandlerAddress(&ScriptCommand::GETACTIVEWEAPONSET),
             reinterpret_cast<int>("COMMAND_GETACTIVEWEAPONSET"));
    Register(0x188, HandlerAddress(&ScriptCommand::EquipOrUnequipItem), reinterpret_cast<int>("COMMAND_EQUIPITEM"));
    Register(0x189, HandlerAddress(&ScriptCommand::EquipOrUnequipItem), reinterpret_cast<int>("COMMAND_UNEQUIPITEM"));
    Register(0xa0, HandlerAddress(&ScriptCommand::GetObjectProperty),
             reinterpret_cast<int>("COMMAND_GETWEAPONSUNSHEATHEDSTATUS"));
    Register(0x187, HandlerAddress(&ScriptCommand::SETCANCHANGEEQUIPMENT),
             reinterpret_cast<int>("COMMAND_SETCANCHANGEEQUIPMENT"));
    Register(0x194, HandlerAddress(&ScriptCommand::GETMAXINVENTORYSIZE),
             reinterpret_cast<int>("COMMAND_GETMAXINVENTORYSIZE"));
    Register(0x195, HandlerAddress(&ScriptCommand::SETMAXINVENTORYSIZE),
             reinterpret_cast<int>("COMMAND_SETMAXINVENTORYSIZE"));
    Register(0x159, HandlerAddress(&ScriptCommand::STOREPARTYINVENTORY),
             reinterpret_cast<int>("COMMAND_STOREPARTYINVENTORY"));
    Register(0x15a, HandlerAddress(&ScriptCommand::STOREFOLLOWERINVENTORY),
             reinterpret_cast<int>("COMMAND_STOREFOLLOWERINVENTORY"));
    Register(0x15b, HandlerAddress(&ScriptCommand::RESTOREPARTYINVENTORY),
             reinterpret_cast<int>("COMMAND_RESTOREPARTYINVENTORY"));
    Register(0x15c, HandlerAddress(&ScriptCommand::RESTOREFOLLOWERINVENTORY),
             reinterpret_cast<int>("COMMAND_RESTOREFOLLOWERINVENTORY"));
    Register(0x15d, HandlerAddress(&ScriptCommand::MOVEITEM), reinterpret_cast<int>("COMMAND_MOVEITEM"));
    Register(0x15e, HandlerAddress(&ScriptCommand::MOVEALLITEMS), reinterpret_cast<int>("COMMAND_MOVEALLITEMS"));
    Register(0x19b, HandlerAddress(&ScriptCommand::GetObjectProperty),
             reinterpret_cast<int>("COMMAND_GETTRAPDETECTIONDIFFICULTY"));
    Register(0x19c, (void *)0, reinterpret_cast<int>("COMMAND_SETTRAPDETECTIONDIFFICULTY"));
    Register(0x19d, HandlerAddress(&ScriptCommand::GetObjectProperty),
             reinterpret_cast<int>("COMMAND_GETTRAPDISARMDIFFICULTY"));
    Register(0x19e, (void *)0, reinterpret_cast<int>("COMMAND_SETTRAPDISARMDIFFICULTY"));
    Register(0x19f, (void *)0, reinterpret_cast<int>("COMMAND_ISTRAPDETECTED"));
    Register(0x1a0, HandlerAddress(&ScriptCommand::SETTRAPDETECTED), reinterpret_cast<int>("COMMAND_SETTRAPDETECTED"));
    Register(0x1a1, (void *)0, reinterpret_cast<int>("COMMAND_ISTRAPDISARMED"));
    Register(0x1a2, (void *)0, reinterpret_cast<int>("COMMAND_SETTRAPDISARMED"));
    Register(0x1a3, (void *)0, reinterpret_cast<int>("COMMAND_ISTRAPPED"));
    Register(0x1a4, (void *)0, reinterpret_cast<int>("COMMAND_SETTRAPPED"));
    Register(0x1a5, (void *)0, reinterpret_cast<int>("COMMAND_ISLOCKED"));
    Register(0x1a6, (void *)0, reinterpret_cast<int>("COMMAND_SETLOCKED"));
    Register(0x1a7, (void *)0, reinterpret_cast<int>("COMMAND_GETUNLOCKDIFFICULTY"));
    Register(0x1a8, (void *)0, reinterpret_cast<int>("COMMAND_SETUNLOCKDIFFICULTY"));
    Register(0x1a9, (void *)0, reinterpret_cast<int>("COMMAND_ISKEYREQUIRED"));
    Register(0x1aa, (void *)0, reinterpret_cast<int>("COMMAND_SETKEYREQUIRED"));
    Register(0x1ab, (void *)0, reinterpret_cast<int>("COMMAND_ISREMOVEKEYAFTERUSE"));
    Register(0x1ac, (void *)0, reinterpret_cast<int>("COMMAND_SETREMOVEKEYAFTERUSE"));
    Register(0x1ad, (void *)0, reinterpret_cast<int>("COMMAND_GETUNLOCKKEYTAG"));
    Register(0x1ae, (void *)0, reinterpret_cast<int>("COMMAND_SETUNLOCKKEYTAG"));
    Register(0x1af, (void *)0, reinterpret_cast<int>("COMMAND_GETTRAPCREATOR"));
    Register(0x1b0, (void *)0, reinterpret_cast<int>("COMMAND_SETTRAPCREATOR"));
    Register(0x1b1, HandlerAddress(&ScriptCommand::GetNearestObjects),
             reinterpret_cast<int>("COMMAND_GETNEARESTOBJECT"));
    Register(0x1b2, HandlerAddress(&ScriptCommand::GetNearestObjects),
             reinterpret_cast<int>("COMMAND_GETNEARESTOBJECTTOLOCATION"));
    Register(0x1b3, HandlerAddress(&ScriptCommand::GetNearestObjects),
             reinterpret_cast<int>("COMMAND_GETNEARESTOBJECTBYTAG"));
    Register(0x1b4, HandlerAddress(&ScriptCommand::GetNearestObjects),
             reinterpret_cast<int>("COMMAND_GETNEARESTOBJECTBYGROUP"));
    Register(0x7f, HandlerAddress(&ScriptCommand::GetNearestObjects),
             reinterpret_cast<int>("COMMAND_GETNEARESTOBJECTBYHOSTILITY"));
    Register(0x168, HandlerAddress(&ScriptCommand::GETSINGLENEARESTOBJECTBYTAG),
             reinterpret_cast<int>("COMMAND_GETSINGLENEARESTOBJECTBYTAG"));
    Register(0xa4, HandlerAddress(&ScriptCommand::GetObjectProperty),
             reinterpret_cast<int>("COMMAND_ISPERCEIVINGHOSTILE"));
    Register(0xa5, HandlerAddress(&ScriptCommand::GetObjectProperty),
             reinterpret_cast<int>("COMMAND_ISPARTYPERCEIVINGHOSTILE"));
    Register(0xa6, HandlerAddress(&ScriptCommand::TRIGGERPERCEPTION),
             reinterpret_cast<int>("COMMAND_TRIGGERPERCEPTION"));
    Register(0xa9, HandlerAddress(&ScriptCommand::GETPERCEIVEDCREATURELIST),
             reinterpret_cast<int>("COMMAND_GETPERCEIVEDCREATURELIST"));
    Register(0xaa, HandlerAddress(&ScriptCommand::IsPerceivingOrInAOE), reinterpret_cast<int>("COMMAND_ISPERCEIVING"));
    Register(0x1be, HandlerAddress(&ScriptCommand::CLEARPERCEPTIONLIST),
             reinterpret_cast<int>("COMMAND_CLEARPERCEPTIONLIST"));
    Register(0x1b5, (void *)0, reinterpret_cast<int>("COMMAND_SPEAKONELINERCONVERSATION"));
    Register(0x1b6, HandlerAddress(&ScriptCommand::GETPCSPEAKER), reinterpret_cast<int>("COMMAND_GETPCSPEAKER"));
    Register(0x1b7, (void *)0, reinterpret_cast<int>("COMMAND_GETLASTSPEAKER"));
    Register(0x1b8, HandlerAddress(&ScriptCommand::BEGINCONVERSATION),
             reinterpret_cast<int>("COMMAND_BEGINCONVERSATION"));
    Register(0x1b9, (void *)0, reinterpret_cast<int>("COMMAND_SETCUSTOMTOKEN"));
    Register(0x1ba, (void *)0, reinterpret_cast<int>("COMMAND_INCONVERSATION"));
    Register(0x1bb, HandlerAddress(&ScriptCommand::GETCONVERSATIONENTRYPARAMETER),
             reinterpret_cast<int>("COMMAND_GETCONVERSATIONENTRYPARAMETER"));
    Register(0x1bc, HandlerAddress(&ScriptCommand::HASCONVERSATION), reinterpret_cast<int>("COMMAND_HASCONVERSATION"));
    Register(0x158, HandlerAddress(&ScriptCommand::DIALOGISAMBIENT), reinterpret_cast<int>("COMMAND_DIALOGISAMBIENT"));
    Register(0x278, HandlerAddress(&ScriptCommand::BEGINSLIDESHOW), reinterpret_cast<int>("COMMAND_BEGINSLIDESHOW"));
    Register(0x272, HandlerAddress(&ScriptCommand::CLEARAMBIENTDIALOGS),
             reinterpret_cast<int>("COMMAND_CLEARAMBIENTDIALOGS"));
    Register(0x1bf, HandlerAddress(&ScriptCommand::OPENSTORE), reinterpret_cast<int>("COMMAND_OPENSTORE"));
    Register(0x1c0, HandlerAddress(&ScriptCommand::STOREGETMONEY_STORESETMONEY),
             reinterpret_cast<int>("COMMAND_STOREGETMONEY"));
    Register(0x1c1, HandlerAddress(&ScriptCommand::STOREGETMONEY_STORESETMONEY),
             reinterpret_cast<int>("COMMAND_STORESETMONEY"));
    Register(0x1c2, HandlerAddress(&ScriptCommand::STOREGETMAXBUYPRICE),
             reinterpret_cast<int>("COMMAND_STOREGETMAXBUYPRICE"));
    Register(0x1c3, HandlerAddress(&ScriptCommand::STORESETMAXBUYPRICE),
             reinterpret_cast<int>("COMMAND_STORESETMAXBUYPRICE"));
    Register(0x1c4, HandlerAddress(&ScriptCommand::STOREGETMARKUP_STOREGETMARKDOWN),
             reinterpret_cast<int>("COMMAND_STOREGETMARKUP"));
    Register(0x1c5, HandlerAddress(&ScriptCommand::STORESETMARKUP), reinterpret_cast<int>("COMMAND_STORESETMARKUP"));
    Register(0x139, HandlerAddress(&ScriptCommand::STOREGETMARKUP_STOREGETMARKDOWN),
             reinterpret_cast<int>("COMMAND_STOREGETMARKDOWN"));
    Register(0x13a, HandlerAddress(&ScriptCommand::STORESETMARKDOWN),
             reinterpret_cast<int>("COMMAND_STORESETMARKDOWN"));
    Register(0x27c, HandlerAddress(&ScriptCommand::OPENITEMUPGRADEGUI),
             reinterpret_cast<int>("COMMAND_OPENITEMUPGRADEGUI"));
    Register(0x1c6, HandlerAddress(&ScriptCommand::LOCATION), reinterpret_cast<int>("COMMAND_LOCATION"));
    Register(0x1c7, HandlerAddress(&ScriptCommand::ISLOCATIONVALID), reinterpret_cast<int>("COMMAND_ISLOCATIONVALID"));
    Register(0x1c8, HandlerAddress(&ScriptCommand::ISLOCATIONSAFE), reinterpret_cast<int>("COMMAND_ISLOCATIONSAFE"));
    Register(0x293, HandlerAddress(&ScriptCommand::GETSAFELOCATION), reinterpret_cast<int>("COMMAND_GETSAFELOCATION"));
    Register(0x1c9, HandlerAddress(&ScriptCommand::GETLOCATION), reinterpret_cast<int>("COMMAND_GETLOCATION"));
    Register(0x1ca, HandlerAddress(&ScriptCommand::SETLOCATION), reinterpret_cast<int>("COMMAND_SETLOCATION"));
    Register(0x1cb, HandlerAddress(&ScriptCommand::GETPOSITIONFROMLOCATION),
             reinterpret_cast<int>("COMMAND_GETPOSITIONFROMLOCATION"));
    Register(0x1cc, HandlerAddress(&ScriptCommand::SETLOCATIONPOSITION),
             reinterpret_cast<int>("COMMAND_SETLOCATIONPOSITION"));
    Register(0x1cd, HandlerAddress(&ScriptCommand::GETAREAFROMLOCATION),
             reinterpret_cast<int>("COMMAND_GETAREAFROMLOCATION"));
    Register(0x1ce, HandlerAddress(&ScriptCommand::SETLOCATIONAREA), reinterpret_cast<int>("COMMAND_SETLOCATIONAREA"));
    Register(0x1cf, HandlerAddress(&ScriptCommand::GETFACINGFROMLOCATION),
             reinterpret_cast<int>("COMMAND_GETFACINGFROMLOCATION"));
    Register(0x292, HandlerAddress(&ScriptCommand::SETLOCATIONFACING),
             reinterpret_cast<int>("COMMAND_SETLOCATIONFACING"));
    Register(0x1d0, HandlerAddress(&ScriptCommand::GETORIENTATIONFROMLOCATION),
             reinterpret_cast<int>("COMMAND_GETORIENTATIONFROMLOCATION"));
    Register(0x1d1, HandlerAddress(&ScriptCommand::SETLOCATIONORIENTATION),
             reinterpret_cast<int>("COMMAND_SETLOCATIONORIENTATION"));
    Register(0x1d2, HandlerAddress(&ScriptCommand::GETGROUPHOSTILITY),
             reinterpret_cast<int>("COMMAND_GETGROUPHOSTILITY"));
    Register(0x1d3, HandlerAddress(&ScriptCommand::SETGROUPHOSTILITY),
             reinterpret_cast<int>("COMMAND_SETGROUPHOSTILITY"));
    Register(0x1d4, HandlerAddress(&ScriptCommand::ISHOSTILE), reinterpret_cast<int>("COMMAND_ISHOSTILE"));
    Register(0x1d5, HandlerAddress(&ScriptCommand::GETGROUPID), reinterpret_cast<int>("COMMAND_GETGROUPID"));
    Register(0x1d6, HandlerAddress(&ScriptCommand::SETGROUPID), reinterpret_cast<int>("COMMAND_SETGROUPID"));
    Register(0x1d7, HandlerAddress(&ScriptCommand::SETREACTIONOVERRIDE),
             reinterpret_cast<int>("COMMAND_SETREACTIONOVERRIDE"));
    Register(0x29d, HandlerAddress(&ScriptCommand::RESETREACTION), reinterpret_cast<int>("COMMAND_RESETREACTION"));
    Register(0x326, HandlerAddress(&ScriptCommand::SETTEAMID), reinterpret_cast<int>("COMMAND_SETTEAMID"));
    Register(0x327, HandlerAddress(&ScriptCommand::GETTEAMID), reinterpret_cast<int>("COMMAND_GETTEAMID"));
    Register(0x328, HandlerAddress(&ScriptCommand::GETTEAM), reinterpret_cast<int>("COMMAND_GETTEAM"));
    Register(0x1d8, (void *)0, reinterpret_cast<int>("COMMAND_SENDMESSAGETOPLAYER"));
    Register(0x1d9, (void *)0, reinterpret_cast<int>("COMMAND_SENDMESSAGETOPLAYERBYSTRREF"));
    Register(0x1da, (void *)0, reinterpret_cast<int>("COMMAND_SENDMESSAGETOGM"));
    Register(0x1db, (void *)0, reinterpret_cast<int>("COMMAND_SENDFEEDBACKTOPLAYER"));
    Register(0x1dc, (void *)0, reinterpret_cast<int>("COMMAND_SENDFEEDBACKTOPLAYERBYSTRREF"));
    Register(0x1dd, HandlerAddress(&ScriptCommand::PLAYSOUND), reinterpret_cast<int>("COMMAND_PLAYSOUND"));
    Register(0x1de, HandlerAddress(&ScriptCommand::STOPSOUND), reinterpret_cast<int>("COMMAND_STOPSOUND"));
    Register(0x1df, HandlerAddress(&ScriptCommand::PLAYSOUNDSET), reinterpret_cast<int>("COMMAND_PLAYSOUNDSET"));
    Register(0x1e0, HandlerAddress(&ScriptCommand::SOUNDOBJECTPLAY), reinterpret_cast<int>("COMMAND_SOUNDOBJECTPLAY"));
    Register(0x1e1, HandlerAddress(&ScriptCommand::SOUNDOBJECTSTOP), reinterpret_cast<int>("COMMAND_SOUNDOBJECTSTOP"));
    Register(0x1e2, (void *)0, reinterpret_cast<int>("COMMAND_SOUND_NOTUSED1"));
    Register(0x1e3, (void *)0, reinterpret_cast<int>("COMMAND_SOUND_NOTUSED2"));
    Register(0x1e4, HandlerAddress(&ScriptCommand::PlayOrStopMusic), reinterpret_cast<int>("COMMAND_PLAYMUSIC"));
    Register(0x1e5, HandlerAddress(&ScriptCommand::PlayOrStopMusic), reinterpret_cast<int>("COMMAND_STOPMUSIC"));
    Register(0x1e6, HandlerAddress(&ScriptCommand::MUSIC_SETINTENSITY),
             reinterpret_cast<int>("COMMAND_MUSIC_SETINTENSITY"));
    Register(0x1e7, HandlerAddress(&ScriptCommand::ACTIVATE_SOUND_BY_TAG),
             reinterpret_cast<int>("COMMAND_ACTIVATE_SOUND_BY_TAG"));
    Register(0x1e8, HandlerAddress(&ScriptCommand::SET_MUSIC_VOLUME_STATE_BY_TAG),
             reinterpret_cast<int>("COMMAND_SET_MUSIC_VOLUME_STATE_BY_TAG"));
    Register(0x1e9, (void *)0, reinterpret_cast<int>("COMMAND_SOUND_NOTUSED5"));
    Register(0x1ea, (void *)0, reinterpret_cast<int>("COMMAND_SOUND_NOTUSED6"));
    Register(0x1eb, (void *)0, reinterpret_cast<int>("COMMAND_SOUND_NOTUSED7"));
    Register(0x1ec, (void *)0, reinterpret_cast<int>("COMMAND_SOUND_NOTUSED8"));
    Register(0x1ed, (void *)0, reinterpret_cast<int>("COMMAND_SOUND_NOTUSED9"));
    Register(0x1ee, (void *)0, reinterpret_cast<int>("COMMAND_SOUND_NOTUSED10"));
    Register(0xb6, HandlerAddress(&ScriptCommand::SETSOUNDSET), reinterpret_cast<int>("COMMAND_SETSOUNDSET"));
    Register(0x1ef, (void *)0, reinterpret_cast<int>("COMMAND_SETTIME"));
    Register(0x1f0, (void *)0, reinterpret_cast<int>("COMMAND_GETTIMEHOUR"));
    Register(0x1f1, (void *)0, reinterpret_cast<int>("COMMAND_GETTIMEMINUTE"));
    Register(0x1f2, (void *)0, reinterpret_cast<int>("COMMAND_GETTIMESECOND"));
    Register(499, (void *)0, reinterpret_cast<int>("COMMAND_GETTIMEMILLISECOND"));
    Register(0x33e, HandlerAddress(&ScriptCommand::GETTIMEPLAYEDSECOND),
             reinterpret_cast<int>("COMMAND_GETTIMEPLAYEDSECOND"));
    Register(500, HandlerAddress(&ScriptCommand::ISHERO), reinterpret_cast<int>("COMMAND_ISHERO"));
    Register(0x1f5, (void *)0, reinterpret_cast<int>("COMMAND_ISGM"));
    Register(0x1f6, HandlerAddress(&ScriptCommand::GETHERO), reinterpret_cast<int>("COMMAND_GETHERO"));
    Register(0xa8, HandlerAddress(&ScriptCommand::GETCONTROLLED), reinterpret_cast<int>("COMMAND_GETCONTROLLED"));
    Register(0x1f7, (void *)0, reinterpret_cast<int>("COMMAND_ISPLAYERVALID"));
    Register(0x53, HandlerAddress(&ScriptCommand::GETPARTY), reinterpret_cast<int>("COMMAND_GETPARTY"));
    Register(0x1f9, (void *)0, reinterpret_cast<int>("COMMAND_GETPLAYERPUBLICCDKEY"));
    Register(0x1fa, (void *)0, reinterpret_cast<int>("COMMAND_GETPLAYERIPADDRESS"));
    Register(0x1fb, (void *)0, reinterpret_cast<int>("COMMAND_GETPLAYERNAME"));
    Register(0x1fc, (void *)0, reinterpret_cast<int>("COMMAND_GETSTARTLOCATION"));
    Register(0x1fd, (void *)0, reinterpret_cast<int>("COMMAND_KICKPLAYER"));
    Register(0x1fe, (void *)0, reinterpret_cast<int>("COMMAND_BANPLAYER"));
    Register(0x1ff, (void *)0, reinterpret_cast<int>("COMMAND_UNBANPLAYER"));
    Register(0x200, (void *)0, reinterpret_cast<int>("COMMAND_ENDGAME"));
    Register(0x201, HandlerAddress(&ScriptCommand::AUTOSAVE), reinterpret_cast<int>("COMMAND_AUTOSAVE"));
    Register(0x202, (void *)0, reinterpret_cast<int>("COMMAND_SAVEGAME"));
    Register(0x203, (void *)0, reinterpret_cast<int>("COMMAND_EXPORTCHARACTER"));
    Register(0x204, (void *)0, reinterpret_cast<int>("COMMAND_EXPORTALLCHARACTERS"));
    Register(0x205, (void *)0, reinterpret_cast<int>("COMMAND_EXPLOREAREA"));
    Register(0x206, (void *)0, reinterpret_cast<int>("COMMAND_UNEXPLOREAREA"));
    Register(0x207, (void *)0, reinterpret_cast<int>("COMMAND_DISABLEMINIMAP"));
    Register(0x208, (void *)0, reinterpret_cast<int>("COMMAND_EXPLOREOBJECTRADIUS"));
    Register(0x209, (void *)0, reinterpret_cast<int>("COMMAND_UNEXPLOREOBJECTRADIUS"));
    Register(0x340, HandlerAddress(&ScriptCommand::SAVEGAMEPOSTCAMPAIGN),
             reinterpret_cast<int>("COMMAND_SAVEGAMEPOSTCAMPAIGN"));
    Register(0x2f0, HandlerAddress(&ScriptCommand::SETWORLDMAPGUISTATUS),
             reinterpret_cast<int>("COMMAND_SETWORLDMAPGUISTATUS"));
    Register(0x2f1, HandlerAddress(&ScriptCommand::SETWORLDMAPLOCATIONSTATUS),
             reinterpret_cast<int>("COMMAND_SETWORLDMAPLOCATIONSTATUS"));
    Register(0x2f2, HandlerAddress(&ScriptCommand::SETWORLDMAPPLAYERLOCATION),
             reinterpret_cast<int>("COMMAND_SETWORLDMAPPLAYERLOCATION"));
    Register(0x2f3, HandlerAddress(&ScriptCommand::SETWORLDMAPPRIMARY),
             reinterpret_cast<int>("COMMAND_SETWORLDMAPPRIMARY"));
    Register(0x2f4, HandlerAddress(&ScriptCommand::SETWORLDMAPSECONDARY),
             reinterpret_cast<int>("COMMAND_SETWORLDMAPSECONDARY"));
    Register(0x2f5, HandlerAddress(&ScriptCommand::OPENPRIMARYWORLDMAP),
             reinterpret_cast<int>("COMMAND_OPENPRIMARYWORLDMAP"));
    Register(0x183, HandlerAddress(&ScriptCommand::CLOSEPRIMARYWORLDMAP),
             reinterpret_cast<int>("COMMAND_CLOSEPRIMARYWORLDMAP"));
    Register(0x135, HandlerAddress(&ScriptCommand::OPENFADEMAP), reinterpret_cast<int>("COMMAND_OPENFADEMAP"));
    Register(0x14c, HandlerAddress(&ScriptCommand::REVEALCURRENTMAP),
             reinterpret_cast<int>("COMMAND_REVEALCURRENTMAP"));
    Register(0x2b8, HandlerAddress(&ScriptCommand::WORLDMAPSTARTTRAVELLING),
             reinterpret_cast<int>("COMMAND_WORLDMAPSTARTTRAVELLING"));
    Register(0x2b9, HandlerAddress(&ScriptCommand::WORLDMAPCOMPLETERANDOMENCOUNTER),
             reinterpret_cast<int>("COMMAND_WORLDMAPCOMPLETERANDOMENCOUNTER"));
    Register(600, HandlerAddress(&ScriptCommand::SETWORLDMAPLOCATIONLOCNAME),
             reinterpret_cast<int>("COMMAND_SETWORLDMAPLOCATIONLOCNAME"));
    Register(0x20b, (void *)0, reinterpret_cast<int>("COMMAND_GETSPELLTARGETOBJECT"));
    Register(0x20c, (void *)0, reinterpret_cast<int>("COMMAND_GETSPELLTARGETLOCATION"));
    Register(0x20a, HandlerAddress(&ScriptCommand::GetAreaOrAttackTarget),
             reinterpret_cast<int>("COMMAND_GETATTACKTARGET"));
    Register(0x20d, HandlerAddress(&ScriptCommand::SETCOMBATSTATE), reinterpret_cast<int>("COMMAND_SETCOMBATSTATE"));
    Register(0x20e, HandlerAddress(&ScriptCommand::GETCOMBATSTATE), reinterpret_cast<int>("COMMAND_GETCOMBATSTATE"));
    Register(0x2d5, HandlerAddress(&ScriptCommand::SETMODALABILITY), reinterpret_cast<int>("COMMAND_SETMODALABILITY"));
    Register(0x2d6, HandlerAddress(&ScriptCommand::ISMODALABILITYACTIVE),
             reinterpret_cast<int>("COMMAND_ISMODALABILITYACTIVE"));
    Register(0x2b5, HandlerAddress(&ScriptCommand::GetWeaponCombatStat),
             reinterpret_cast<int>("COMMAND_GETWEAPONATTACKRATING"));
    Register(699, HandlerAddress(&ScriptCommand::GetWeaponCombatStat),
             reinterpret_cast<int>("COMMAND_GETWEAPONBASEDAMAGE"));
    Register(700, HandlerAddress(&ScriptCommand::GetWeaponCombatStat),
             reinterpret_cast<int>("COMMAND_GETCREATURESTRENGTHMODIFIER"));
    Register(0x2bd, HandlerAddress(&ScriptCommand::GetWeaponCombatStat),
             reinterpret_cast<int>("COMMAND_GETWEAPONSTRENGTHMODIFIER"));
    Register(0x2bf, HandlerAddress(&ScriptCommand::GetWeaponCombatStat),
             reinterpret_cast<int>("COMMAND_GETWEAPONARMOURPENETRATION"));
    Register(0x2b3, HandlerAddress(&ScriptCommand::SETATTACKRESULT), reinterpret_cast<int>("COMMAND_SETATTACKRESULT"));
    Register(0x2cb, HandlerAddress(&ScriptCommand::SETABILITYRESULT),
             reinterpret_cast<int>("COMMAND_SETABILITYRESULT"));
    Register(0x2b7, HandlerAddress(&ScriptCommand::RETRIEVEATTACKIMPACTDAMAGEEFFECT),
             reinterpret_cast<int>("COMMAND_RETRIEVEATTACKIMPACTDAMAGEEFFECT"));
    Register(0x2a0, HandlerAddress(&ScriptCommand::SPAWNBODYBAG), reinterpret_cast<int>("COMMAND_SPAWNBODYBAG"));
    Register(0xb9, HandlerAddress(&ScriptCommand::ENABLEWEAPONTRAIL),
             reinterpret_cast<int>("COMMAND_ENABLEWEAPONTRAIL"));
    Register(0xc2, HandlerAddress(&ScriptCommand::SETCOOLDOWN), reinterpret_cast<int>("COMMAND_SETCOOLDOWN"));
    Register(0xc3, HandlerAddress(&ScriptCommand::GETREMAININGCOOLDOWN),
             reinterpret_cast<int>("COMMAND_GETREMAININGCOOLDOWN"));
    Register(0x330, HandlerAddress(&ScriptCommand::GETCONDITIONEDABILITIES),
             reinterpret_cast<int>("COMMAND_GETCONDITIONEDABILITIES"));
    Register(0x333, HandlerAddress(&ScriptCommand::CANUSECONDITIONEDABILITY),
             reinterpret_cast<int>("COMMAND_CANUSECONDITIONEDABILITY"));
    Register(0x140, HandlerAddress(&ScriptCommand::CLEARABILITYLIST),
             reinterpret_cast<int>("COMMAND_CLEARABILITYLIST"));
    Register(0x162, HandlerAddress(&ScriptCommand::GetObjectProperty), reinterpret_cast<int>("COMMAND_GETWEAPONSTYLE"));
    Register(0x211, HandlerAddress(&ScriptCommand::GETGAMEMODE), reinterpret_cast<int>("COMMAND_GETGAMEMODE"));
    Register(0x212, HandlerAddress(&ScriptCommand::SETGAMEMODE), reinterpret_cast<int>("COMMAND_SETGAMEMODE"));
    Register(0x16a, HandlerAddress(&ScriptCommand::SHOWSTARTMENU), reinterpret_cast<int>("COMMAND_SHOWSTARTMENU"));
    Register(0xbc, HandlerAddress(&ScriptCommand::TOGGLEGAMEPAUSE), reinterpret_cast<int>("COMMAND_TOGGLEGAMEPAUSE"));
    Register(0xbd, HandlerAddress(&ScriptCommand::GETAUTOPAUSECOMBATSTATUS),
             reinterpret_cast<int>("COMMAND_GETAUTOPAUSECOMBATSTATUS"));
    Register(0x213, (void *)0, reinterpret_cast<int>("COMMAND_COMMAND"));
    Register(0x214, (void *)0, reinterpret_cast<int>("COMMAND_ISCOMMANDVALID"));
    Register(0x215, HandlerAddress(&ScriptCommand::ADDCOMMAND), reinterpret_cast<int>("COMMAND_ADDCOMMAND"));
    Register(0x274, HandlerAddress(&ScriptCommand::ISCOMMANDPLAYERISSUED),
             reinterpret_cast<int>("COMMAND_ISCOMMANDPLAYERISSUED"));
    Register(0x216, HandlerAddress(&ScriptCommand::REMOVECOMMANDBYINDEX),
             reinterpret_cast<int>("COMMAND_REMOVECOMMANDBYINDEX"));
    Register(0x217, HandlerAddress(&ScriptCommand::REMOVECOMMAND), reinterpret_cast<int>("COMMAND_REMOVECOMMAND"));
    Register(0x219, (void *)0, reinterpret_cast<int>("COMMAND_INSERTCOMMAND"));
    Register(0x21a, HandlerAddress(&ScriptCommand::CLEARALLCOMMANDS),
             reinterpret_cast<int>("COMMAND_CLEARALLCOMMANDS"));
    Register(0x14, HandlerAddress(&ScriptCommand::GETPREVIOUSCOMMAND),
             reinterpret_cast<int>("COMMAND_GETPREVIOUSCOMMAND"));
    Register(0x21b, HandlerAddress(&ScriptCommand::GETCURRENTCOMMAND),
             reinterpret_cast<int>("COMMAND_GETCURRENTCOMMAND"));
    Register(0x21c, HandlerAddress(&ScriptCommand::CLEARCURRENTCOMMAND),
             reinterpret_cast<int>("COMMAND_CLEARCURRENTCOMMAND"));
    Register(0x218, HandlerAddress(&ScriptCommand::GETCOMMANDBYINDEX),
             reinterpret_cast<int>("COMMAND_GETCOMMANDBYINDEX"));
    Register(0x2d4, HandlerAddress(&ScriptCommand::GETCOMMANDQUEUESIZE),
             reinterpret_cast<int>("COMMAND_GETCOMMANDQUEUESIZE"));
    Register(0x21d, HandlerAddress(&ScriptCommand::GETCOMMANDTYPE), reinterpret_cast<int>("COMMAND_GETCOMMANDTYPE"));
    Register(0x21e, (void *)0, reinterpret_cast<int>("COMMAND_SETCOMMANDTYPE"));
    Register(0x2da, HandlerAddress(&ScriptCommand::GETCOMMANDPRIORITY),
             reinterpret_cast<int>("COMMAND_GETCOMMANDPRIORITY"));
    Register(0x21f, (void *)0, reinterpret_cast<int>("COMMAND_GETCOMMANDID"));
    Register(0x220, HandlerAddress(&ScriptCommand::GETCOMMANDINT), reinterpret_cast<int>("COMMAND_GETCOMMANDINT"));
    Register(0x221, HandlerAddress(&ScriptCommand::SETCOMMANDINT), reinterpret_cast<int>("COMMAND_SETCOMMANDINT"));
    Register(0x222, HandlerAddress(&ScriptCommand::GETCOMMANDFLOAT), reinterpret_cast<int>("COMMAND_GETCOMMANDFLOAT"));
    Register(0x223, HandlerAddress(&ScriptCommand::SETCOMMANDFLOAT), reinterpret_cast<int>("COMMAND_SETCOMMANDFLOAT"));
    Register(0x224, (void *)0, reinterpret_cast<int>("COMMAND_GETCOMMANDBOOL"));
    Register(0x225, (void *)0, reinterpret_cast<int>("COMMAND_SETCOMMANDBOOL"));
    Register(0x226, HandlerAddress(&ScriptCommand::GETCOMMANDOBJECT),
             reinterpret_cast<int>("COMMAND_GETCOMMANDOBJECT"));
    Register(0x227, HandlerAddress(&ScriptCommand::SETCOMMANDOBJECT),
             reinterpret_cast<int>("COMMAND_SETCOMMANDOBJECT"));
    Register(0x228, (void *)0, reinterpret_cast<int>("COMMAND_GETCOMMANDSTRING"));
    Register(0x229, (void *)0, reinterpret_cast<int>("COMMAND_SETCOMMANDSTRING"));
    Register(0x22a, (void *)0, reinterpret_cast<int>("COMMAND_GETCOMMANDVECTOR"));
    Register(0x22b, (void *)0, reinterpret_cast<int>("COMMAND_SETCOMMANDVECTOR"));
    Register(0x22e, (void *)0, reinterpret_cast<int>("COMMAND_COMMANDRANDOMWALK"));
    Register(0x22f, HandlerAddress(&ScriptCommand::COMMANDMOVETOLOCATION),
             reinterpret_cast<int>("COMMAND_COMMANDMOVETOLOCATION"));
    Register(0x284, HandlerAddress(&ScriptCommand::COMMANDMOVETOMULTILOCATIONS),
             reinterpret_cast<int>("COMMAND_COMMANDMOVETOMULTILOCATIONS"));
    Register(0x230, HandlerAddress(&ScriptCommand::COMMANDMOVETOOBJECT),
             reinterpret_cast<int>("COMMAND_COMMANDMOVETOOBJECT"));
    Register(0x231, HandlerAddress(&ScriptCommand::COMMANDMOVEAWAYFROMOBJECT),
             reinterpret_cast<int>("COMMAND_COMMANDMOVEAWAYFROMOBJECT"));
    Register(0x32b, HandlerAddress(&ScriptCommand::COMMANDFLY), reinterpret_cast<int>("COMMAND_COMMANDFLY"));
    Register(0x232, HandlerAddress(&ScriptCommand::CommandEquipOrUnequipItem),
             reinterpret_cast<int>("COMMAND_COMMANDEQUIPITEM"));
    Register(0x233, HandlerAddress(&ScriptCommand::CommandEquipOrUnequipItem),
             reinterpret_cast<int>("COMMAND_COMMANDUNEQUIPITEM"));
    Register(0x234, (void *)0, reinterpret_cast<int>("COMMAND_COMMANDPICKUPITEM"));
    Register(0x235, (void *)0, reinterpret_cast<int>("COMMAND_COMMANDPUTDOWNITEM"));
    Register(0x9e, HandlerAddress(&ScriptCommand::CommandSheatheOrUnsheatheWeapons),
             reinterpret_cast<int>("COMMAND_COMMANDSHEATHEWEAPONS"));
    Register(0x9f, HandlerAddress(&ScriptCommand::CommandSheatheOrUnsheatheWeapons),
             reinterpret_cast<int>("COMMAND_COMMANDUNSHEATHEWEAPONS"));
    Register(0xa2, HandlerAddress(&ScriptCommand::COMMANDSWITCHWEAPONSET),
             reinterpret_cast<int>("COMMAND_COMMANDSWITCHWEAPONSET"));
    Register(0x236, HandlerAddress(&ScriptCommand::COMMANDATTACK), reinterpret_cast<int>("COMMAND_COMMANDATTACK"));
    Register(0x237, (void *)0, reinterpret_cast<int>("COMMAND_COMMANDSPEAKSTRING"));
    Register(0x238, (void *)0, reinterpret_cast<int>("COMMAND_COMMANDSPEAKSTRINGBYSTRREF"));
    Register(0x239, HandlerAddress(&ScriptCommand::COMMANDPLAYANIMATION),
             reinterpret_cast<int>("COMMAND_COMMANDPLAYANIMATION"));
    Register(0x23a, (void *)0, reinterpret_cast<int>("COMMAND_COMMANDOPENDOOR"));
    Register(0x23b, (void *)0, reinterpret_cast<int>("COMMAND_COMMANDCLOSEDOOR"));
    Register(0x23c, (void *)0, reinterpret_cast<int>("COMMAND_COMMANDUNLOCK"));
    Register(0x23d, (void *)0, reinterpret_cast<int>("COMMAND_COMMANDLOCK"));
    Register(0x23e, (void *)0, reinterpret_cast<int>("COMMAND_COMMANDCASTSPELLATOBJECT"));
    Register(0x23f, (void *)0, reinterpret_cast<int>("COMMAND_COMMANDCASTSPELLATLOCATION"));
    Register(0x240, (void *)0, reinterpret_cast<int>("COMMAND_COMMANDGIVEITEM"));
    Register(0x241, (void *)0, reinterpret_cast<int>("COMMAND_COMMANDTAKEITEM"));
    Register(0x242, HandlerAddress(&ScriptCommand::COMMANDWAIT), reinterpret_cast<int>("COMMAND_COMMANDWAIT"));
    Register(0x243, HandlerAddress(&ScriptCommand::COMMANDSTARTCONVERSATION),
             reinterpret_cast<int>("COMMAND_COMMANDSTARTCONVERSATION"));
    Register(0x244, HandlerAddress(&ScriptCommand::COMMANDJUMPTOOBJECT),
             reinterpret_cast<int>("COMMAND_COMMANDJUMPTOOBJECT"));
    Register(0x245, HandlerAddress(&ScriptCommand::COMMANDJUMPTOLOCATION),
             reinterpret_cast<int>("COMMAND_COMMANDJUMPTOLOCATION"));
    Register(0x246, HandlerAddress(&ScriptCommand::COMMANDUSEABILITY),
             reinterpret_cast<int>("COMMAND_COMMANDUSEABILITY"));
    Register(0x247, (void *)0, reinterpret_cast<int>("COMMAND_COMMANDUSESKILL"));
    Register(0x248, (void *)0, reinterpret_cast<int>("COMMAND_COMMANDUSEITEM"));
    Register(0x249, HandlerAddress(&ScriptCommand::COMMANDDOFUNCTION),
             reinterpret_cast<int>("COMMAND_COMMANDDOFUNCTION"));
    Register(0x24a, HandlerAddress(&ScriptCommand::COMMANDUSEOBJECT),
             reinterpret_cast<int>("COMMAND_COMMANDUSEOBJECT"));
    Register(0x24c, (void *)0, reinterpret_cast<int>("COMMAND_COMMANDMOVEAWAYFROMLOCATION"));
    Register(0x24d, (void *)0, reinterpret_cast<int>("COMMAND_COMMANDFORCEMOVETOLOCATION"));
    Register(0x24e, (void *)0, reinterpret_cast<int>("COMMAND_COMMANDFORCEMOVETOOBJECT"));
    Register(0x24f, (void *)0, reinterpret_cast<int>("COMMAND_COMMANDFORCEFOLLOWOBJECT"));
    Register(0x250, (void *)0, reinterpret_cast<int>("COMMAND_COMMANDEXAMINE"));
    Register(0x2cc, HandlerAddress(&ScriptCommand::SETCOMMANDRESULT),
             reinterpret_cast<int>("COMMAND_SETCOMMANDRESULT"));
    Register(0x2d1, HandlerAddress(&ScriptCommand::COMMANDDOEVENT), reinterpret_cast<int>("COMMAND_COMMANDDOEVENT"));
    Register(0xf6, HandlerAddress(&ScriptCommand::COMMANDDEATHBLOW), reinterpret_cast<int>("COMMAND_COMMANDDEATHBLOW"));
    Register(0x147, HandlerAddress(&ScriptCommand::COMMANDTURN), reinterpret_cast<int>("COMMAND_COMMANDTURN"));
    Register(0x338, HandlerAddress(&ScriptCommand::SETROAMLOCATION), reinterpret_cast<int>("COMMAND_SETROAMLOCATION"));
    Register(0x339, HandlerAddress(&ScriptCommand::SETROAMRADIUS), reinterpret_cast<int>("COMMAND_SETROAMRADIUS"));
    Register(0x33a, HandlerAddress(&ScriptCommand::GETROAMLOCATION), reinterpret_cast<int>("COMMAND_GETROAMLOCATION"));
    Register(0x24b, HandlerAddress(&ScriptCommand::INTERACTWITHOBJECT),
             reinterpret_cast<int>("COMMAND_INTERACTWITHOBJECT"));
    Register(0x13, HandlerAddress(&ScriptCommand::EFFECT), reinterpret_cast<int>("COMMAND_EFFECT"));
    Register(0x253, HandlerAddress(&ScriptCommand::GETEFFECTVALID), reinterpret_cast<int>("COMMAND_GETEFFECTVALID"));
    Register(0x254, HandlerAddress(&ScriptCommand::APPLYEFFECTATLOCATION),
             reinterpret_cast<int>("COMMAND_APPLYEFFECTATLOCATION"));
    Register(0x255, HandlerAddress(&ScriptCommand::APPLYEFFECTONOBJECT),
             reinterpret_cast<int>("COMMAND_APPLYEFFECTONOBJECT"));
    Register(0x94, HandlerAddress(&ScriptCommand::APPLYEFFECTONPARTY),
             reinterpret_cast<int>("COMMAND_APPLYEFFECTONPARTY"));
    Register(0x256, HandlerAddress(&ScriptCommand::REMOVEEFFECT), reinterpret_cast<int>("COMMAND_REMOVEEFFECT"));
    Register(0x251, HandlerAddress(&ScriptCommand::REMOVEEFFECTSBYPARAMETERS),
             reinterpret_cast<int>("COMMAND_REMOVEEFFECTSBYPARAMETERS"));
    Register(0x252, HandlerAddress(&ScriptCommand::REMOVEALLEFFECTS),
             reinterpret_cast<int>("COMMAND_REMOVEALLEFFECTS"));
    Register(0x8b, HandlerAddress(&ScriptCommand::REMOVEEFFECTSBYCREATOR),
             reinterpret_cast<int>("COMMAND_REMOVEEFFECTSBYCREATOR"));
    Register(0x25c, HandlerAddress(&ScriptCommand::GetEffectProperty), reinterpret_cast<int>("COMMAND_GETEFFECTTYPE"));
    Register(0x260, HandlerAddress(&ScriptCommand::GetEffectProperty),
             reinterpret_cast<int>("COMMAND_GETEFFECTDURATIONTYPE"));
    Register(0x264, HandlerAddress(&ScriptCommand::GetEffectProperty),
             reinterpret_cast<int>("COMMAND_GETEFFECTCREATOR"));
    Register(0x265, HandlerAddress(&ScriptCommand::SetEffectProperty),
             reinterpret_cast<int>("COMMAND_SETEFFECTCREATOR"));
    Register(0x266, HandlerAddress(&ScriptCommand::GetEffectProperty), reinterpret_cast<int>("COMMAND_GETEFFECTID"));
    Register(0x25d, HandlerAddress(&ScriptCommand::GetEffectProperty), reinterpret_cast<int>("COMMAND_GETEFFECTFLAGS"));
    Register(0x25f, HandlerAddress(&ScriptCommand::GetEffectProperty),
             reinterpret_cast<int>("COMMAND_GETEFFECTANIMATION"));
    Register(0x26c, HandlerAddress(&ScriptCommand::GetEffectProperty),
             reinterpret_cast<int>("COMMAND_GETEFFECTABILITYID"));
    Register(0x26d, HandlerAddress(&ScriptCommand::SetEffectProperty),
             reinterpret_cast<int>("COMMAND_SETEFFECTABILITYID"));
    Register(0x261, HandlerAddress(&ScriptCommand::SetEffectProperty), reinterpret_cast<int>("COMMAND_SETEFFECTFLAGS"));
    Register(0x263, HandlerAddress(&ScriptCommand::SetEffectProperty),
             reinterpret_cast<int>("COMMAND_SETEFFECTANIMATION"));
    Register(0x2a9, HandlerAddress(&ScriptCommand::GETCURRENTEFFECT),
             reinterpret_cast<int>("COMMAND_GETCURRENTEFFECT"));
    Register(0x2aa, HandlerAddress(&ScriptCommand::SETISCURRENTEFFECTVALID),
             reinterpret_cast<int>("COMMAND_SETISCURRENTEFFECTVALID"));
    Register(0x2ab, HandlerAddress(&ScriptCommand::GetEffectValue), reinterpret_cast<int>("COMMAND_GETEFFECTINTEGER"));
    Register(0x2ad, HandlerAddress(&ScriptCommand::GetEffectValue), reinterpret_cast<int>("COMMAND_GETEFFECTFLOAT"));
    Register(0x2af, HandlerAddress(&ScriptCommand::GetEffectValue), reinterpret_cast<int>("COMMAND_GETEFFECTOBJECT"));
    Register(0x2b1, HandlerAddress(&ScriptCommand::GetEffectValue), reinterpret_cast<int>("COMMAND_GETEFFECTSTRING"));
    Register(0x2ac, HandlerAddress(&ScriptCommand::SetEffectValue), reinterpret_cast<int>("COMMAND_SETEFFECTINTEGER"));
    Register(0x2ae, HandlerAddress(&ScriptCommand::SetEffectValue), reinterpret_cast<int>("COMMAND_SETEFFECTFLOAT"));
    Register(0x2b0, HandlerAddress(&ScriptCommand::SetEffectValue), reinterpret_cast<int>("COMMAND_SETEFFECTOBJECT"));
    Register(0x2b2, HandlerAddress(&ScriptCommand::SetEffectValue), reinterpret_cast<int>("COMMAND_SETEFFECTSTRING"));
    Register(0x2c8, HandlerAddress(&ScriptCommand::GetEffectsOrHasEffects),
             reinterpret_cast<int>("COMMAND_GETEFFECTS"));
    Register(0xc0, HandlerAddress(&ScriptCommand::GetObjectProperty), reinterpret_cast<int>("COMMAND_GETEFFECTSFLAGS"));
    Register(0xb1, HandlerAddress(&ScriptCommand::GetEffectsOrHasEffects),
             reinterpret_cast<int>("COMMAND_GETHASEFFECT"));
    Register(0x2c9, HandlerAddress(&ScriptCommand::GETEFFECTSBYCREATOR),
             reinterpret_cast<int>("COMMAND_GETEFFECTSBYCREATOR"));
    Register(0xba, HandlerAddress(&ScriptCommand::GETVISUALEFFECTLOCATION),
             reinterpret_cast<int>("COMMAND_GETVISUALEFFECTLOCATION"));
    Register(0x2f9, HandlerAddress(&ScriptCommand::SetEffectEngineValue),
             reinterpret_cast<int>("COMMAND_SETEFFECTENGINEFLOAT"));
    Register(0x28f, HandlerAddress(&ScriptCommand::SetEffectEngineValue),
             reinterpret_cast<int>("COMMAND_SETEFFECTENGINEINTEGER"));
    Register(0x2fa, HandlerAddress(&ScriptCommand::SetEffectEngineValue),
             reinterpret_cast<int>("COMMAND_SETEFFECTENGINEOBJECT"));
    Register(0x2d7, HandlerAddress(&ScriptCommand::SetEffectEngineValue),
             reinterpret_cast<int>("COMMAND_SETEFFECTENGINEVECTOR"));
    Register(0x27a, HandlerAddress(&ScriptCommand::EFFECTAREAOFEFFECT),
             reinterpret_cast<int>("COMMAND_EFFECTAREAOFEFFECT"));
    Register(0x27b, HandlerAddress(&ScriptCommand::EFFECTVISUALEFFECT),
             reinterpret_cast<int>("COMMAND_EFFECTVISUALEFFECT"));
    Register(0x30c, HandlerAddress(&ScriptCommand::ADDITEMVFX), reinterpret_cast<int>("COMMAND_ADDITEMVFX"));
    Register(0x30d, HandlerAddress(&ScriptCommand::GETITEMVFXS), reinterpret_cast<int>("COMMAND_GETITEMVFXS"));
    Register(0x30e, HandlerAddress(&ScriptCommand::REMOVEITEMVFX), reinterpret_cast<int>("COMMAND_REMOVEITEMVFX"));
    Register(0x30f, HandlerAddress(&ScriptCommand::REMOVEALLITEMVFXS),
             reinterpret_cast<int>("COMMAND_REMOVEALLITEMVFXS"));
    Register(0x341, HandlerAddress(&ScriptCommand::EFFECTDAMAGE), reinterpret_cast<int>("COMMAND_EFFECTDAMAGE"));
    Register(0x342, HandlerAddress(&ScriptCommand::EFFECTIMPACT), reinterpret_cast<int>("COMMAND_EFFECTIMPACT"));
    Register(0x343, HandlerAddress(&ScriptCommand::EffectModifyProperty),
             reinterpret_cast<int>("COMMAND_EFFECTMODIFYPROPERTY"));
    Register(0x347, HandlerAddress(&ScriptCommand::SetObjectProperty),
             reinterpret_cast<int>("COMMAND_SETPHYSICSCONTROLLER"));
    Register(0x34f, HandlerAddress(&ScriptCommand::EffectModifyProperty),
             reinterpret_cast<int>("COMMAND_EFFECTMODIFYPROPERTYHOSTILE"));
    Register(0x356, HandlerAddress(&ScriptCommand::ApplyOrRemoveEffectModifyProperty),
             reinterpret_cast<int>("COMMAND_APPLYEFFECTMODIFYPROPERTY"));
    Register(0x357, HandlerAddress(&ScriptCommand::ApplyOrRemoveEffectModifyProperty),
             reinterpret_cast<int>("COMMAND_REMOVEEFFECTMODIFYPROPERTY"));
    Register(0x287, HandlerAddress(&ScriptCommand::LOADCUTSCENE), reinterpret_cast<int>("COMMAND_LOADCUTSCENE"));
    Register(0x288, HandlerAddress(&ScriptCommand::PLAYCUTSCENE), reinterpret_cast<int>("COMMAND_PLAYCUTSCENE"));
    Register(0xad, HandlerAddress(&ScriptCommand::PLAYMOVIE), reinterpret_cast<int>("COMMAND_PLAYMOVIE"));
    Register(0x28c, HandlerAddress(&ScriptCommand::SETMAPPINSTATE), reinterpret_cast<int>("COMMAND_SETMAPPINSTATE"));
    Register(0x28d, HandlerAddress(&ScriptCommand::GETMAPPINSTATE), reinterpret_cast<int>("COMMAND_GETMAPPINSTATE"));
    Register(0x294, HandlerAddress(&ScriptCommand::GetPartyPlotFlag),
             reinterpret_cast<int>("COMMAND_GETPARTYPLOTFLAG"));
    Register(0x295, HandlerAddress(&ScriptCommand::SetPartyPlotFlag),
             reinterpret_cast<int>("COMMAND_SETPARTYPLOTFLAG"));
    Register(0x296, HandlerAddress(&ScriptCommand::GetPartyPlotFlag), reinterpret_cast<int>("COMMAND_GETPARTYPLOTVAR"));
    Register(0x297, HandlerAddress(&ScriptCommand::SetPartyPlotFlag), reinterpret_cast<int>("COMMAND_SETPARTYPLOTVAR"));
    Register(0x2e6, HandlerAddress(&ScriptCommand::GETPLOTRESREF), reinterpret_cast<int>("COMMAND_GETPLOTRESREF"));
    Register(0x355, HandlerAddress(&ScriptCommand::GETPLOTGUID), reinterpret_cast<int>("COMMAND_GETPLOTGUID"));
    Register(0x2e7, HandlerAddress(&ScriptCommand::GETPLOTFLAGNAME), reinterpret_cast<int>("COMMAND_GETPLOTFLAGNAME"));
    Register(0xb5, HandlerAddress(&ScriptCommand::GETPLOTREWARDID), reinterpret_cast<int>("COMMAND_GETPLOTREWARDID"));
    Register(0x2ee, HandlerAddress(&ScriptCommand::SETSTORYPLOT), reinterpret_cast<int>("COMMAND_SETSTORYPLOT"));
    Register(0x2ef, HandlerAddress(&ScriptCommand::SETPLOTGIVER), reinterpret_cast<int>("COMMAND_SETPLOTGIVER"));
    Register(0x17d, HandlerAddress(&ScriptCommand::GETPLOTSUMMARY), reinterpret_cast<int>("COMMAND_GETPLOTSUMMARY"));
    Register(0x298, (void *)0, reinterpret_cast<int>("COMMAND_GETPLOTENTRY2DA"));
    Register(0x299, HandlerAddress(&ScriptCommand::GETPLOTNAME), reinterpret_cast<int>("COMMAND_GETPLOTNAME"));
    Register(0x29a, (void *)0, reinterpret_cast<int>("COMMAND_GETPLOTPRIORITY"));
    Register(0x34e, HandlerAddress(&ScriptCommand::CLOSEQUESTGROUP), reinterpret_cast<int>("COMMAND_CLOSEQUESTGROUP"));
    Register(0x352, HandlerAddress(&ScriptCommand::REMOVEQUEST), reinterpret_cast<int>("COMMAND_REMOVEQUEST"));
    Register(0x2c4, HandlerAddress(&ScriptCommand::GETARRAYSIZE), reinterpret_cast<int>("COMMAND_GETARRAYSIZE"));
    Register(0x302, HandlerAddress(&ScriptCommand::DISPLAYPORTRAITMESSAGE),
             reinterpret_cast<int>("COMMAND_DISPLAYPORTRAITMESSAGE"));
    Register(0x2e8, HandlerAddress(&ScriptCommand::DISPLAYFLOATYMESSAGE),
             reinterpret_cast<int>("COMMAND_DISPLAYFLOATYMESSAGE"));
    Register(0x167, HandlerAddress(&ScriptCommand::SIGNALDAMAGE), reinterpret_cast<int>("COMMAND_SIGNALDAMAGE"));
    Register(0x2ea, HandlerAddress(&ScriptCommand::STARTCHARGEN), reinterpret_cast<int>("COMMAND_STARTCHARGEN"));
    Register(0x186, HandlerAddress(&ScriptCommand::PRELOADCHARGEN), reinterpret_cast<int>("COMMAND_PRELOADCHARGEN"));
    Register(0x2eb, HandlerAddress(&ScriptCommand::DISPLAYSTATUSMESSAGE),
             reinterpret_cast<int>("COMMAND_DISPLAYSTATUSMESSAGE"));
    Register(0x2ec, HandlerAddress(&ScriptCommand::SETQUICKSLOT), reinterpret_cast<int>("COMMAND_SETQUICKSLOT"));
    Register(0x14a, HandlerAddress(&ScriptCommand::GETQUICKSLOT), reinterpret_cast<int>("COMMAND_GETQUICKSLOT"));
    Register(0x148, HandlerAddress(&ScriptCommand::SetObjectProperty),
             reinterpret_cast<int>("COMMAND_SETQUICKSLOTBAR"));
    Register(0x149, HandlerAddress(&ScriptCommand::SetObjectProperty),
             reinterpret_cast<int>("COMMAND_LOCKQUICKSLOTBAR"));
    Register(0x2ed, HandlerAddress(&ScriptCommand::SHOWFLOATYICON), reinterpret_cast<int>("COMMAND_SHOWFLOATYICON"));
    Register(0x2f8, HandlerAddress(&ScriptCommand::SETCANLEVELUP), reinterpret_cast<int>("COMMAND_SETCANLEVELUP"));
    Register(0x279, HandlerAddress(&ScriptCommand::GETCANLEVELUP), reinterpret_cast<int>("COMMAND_GETCANLEVELUP"));
    Register(0x181, HandlerAddress(&ScriptCommand::SETAUTOLEVELUP), reinterpret_cast<int>("COMMAND_SETAUTOLEVELUP"));
    Register(0x180, HandlerAddress(&ScriptCommand::GETAUTOLEVELUP), reinterpret_cast<int>("COMMAND_GETAUTOLEVELUP"));
    Register(0x348, HandlerAddress(&ScriptCommand::GETMAXLEVEL), reinterpret_cast<int>("COMMAND_GETMAXLEVEL"));
    Register(0x14d, HandlerAddress(&ScriptCommand::SetObjectProperty),
             reinterpret_cast<int>("COMMAND_CLEARPROPERTIES"));
    Register(0x30b, HandlerAddress(&ScriptCommand::OPENCHANTERSGUI), reinterpret_cast<int>("COMMAND_OPENCHANTERSGUI"));
    Register(0x314, HandlerAddress(&ScriptCommand::SHOWGENERALSCOREBOARDGUI),
             reinterpret_cast<int>("COMMAND_SHOWGENERALSCOREBOARDGUI"));
    Register(0x315, HandlerAddress(&ScriptCommand::SHOWCHAMPIONSHIPSCOREBOARDGUI),
             reinterpret_cast<int>("COMMAND_SHOWCHAMPIONSHIPSCOREBOARDGUI"));
    Register(0x316, HandlerAddress(&ScriptCommand::SHOWTOURNAMENTSCOREBOARDGUI),
             reinterpret_cast<int>("COMMAND_SHOWTOURNAMENTSCOREBOARDGUI"));
    Register(0x317, HandlerAddress(&ScriptCommand::ADDGENERALSCOREBOARDENTRY),
             reinterpret_cast<int>("COMMAND_ADDGENERALSCOREBOARDENTRY"));
    Register(0x318, HandlerAddress(&ScriptCommand::SETCHAMPIONSHIPSCOREBOARDENTRY),
             reinterpret_cast<int>("COMMAND_SETCHAMPIONSHIPSCOREBOARDENTRY"));
    Register(0x319, HandlerAddress(&ScriptCommand::SETTOURNAMENTSCOREBOARDENTRY),
             reinterpret_cast<int>("COMMAND_SETTOURNAMENTSCOREBOARDENTRY"));
    Register(0x31a, HandlerAddress(&ScriptCommand::SHOWPARTYPICKERGUI),
             reinterpret_cast<int>("COMMAND_SHOWPARTYPICKERGUI"));
    Register(0x137, HandlerAddress(&ScriptCommand::SETPARTYPICKERGUISTATUS),
             reinterpret_cast<int>("COMMAND_SETPARTYPICKERGUISTATUS"));
    Register(0x138, HandlerAddress(&ScriptCommand::GETPARTYPICKERGUISTATUS),
             reinterpret_cast<int>("COMMAND_GETPARTYPICKERGUISTATUS"));
    Register(0x136, HandlerAddress(&ScriptCommand::SHOWTUTORIAL), reinterpret_cast<int>("COMMAND_SHOWTUTORIAL"));
    Register(0x34a, HandlerAddress(&ScriptCommand::SETTRAININGMODE), reinterpret_cast<int>("COMMAND_SETTRAININGMODE"));
    Register(0x34b, HandlerAddress(&ScriptCommand::BEGINTRAININGSTEP),
             reinterpret_cast<int>("COMMAND_BEGINTRAININGSTEP"));
    Register(0x143, HandlerAddress(&ScriptCommand::SHOWPOPUP), reinterpret_cast<int>("COMMAND_SHOWPOPUP"));
    Register(0x163, HandlerAddress(&ScriptCommand::SHOWCRAFTINGGUI), reinterpret_cast<int>("COMMAND_SHOWCRAFTINGGUI"));
    Register(0x2d2, HandlerAddress(&ScriptCommand::SHOWSPECUNLOCKEDNOTIFICATION),
             reinterpret_cast<int>("COMMAND_SHOWSPECUNLOCKEDNOTIFICATION"));
    Register(0x2d3, HandlerAddress(&ScriptCommand::SHOWAREAUNLOCKEDNOTIFICATION),
             reinterpret_cast<int>("COMMAND_SHOWAREAUNLOCKEDNOTIFICATION"));
    Register(0x34c, HandlerAddress(&ScriptCommand::SETGAMECOMPLETIONPERCENTAGE),
             reinterpret_cast<int>("COMMAND_SETGAMECOMPLETIONPERCENTAGE"));
    Register(0x350, HandlerAddress(&ScriptCommand::HIGHLIGHTGUIELEMENT),
             reinterpret_cast<int>("COMMAND_HIGHLIGHTGUIELEMENT"));
    Register(0x35c, HandlerAddress(&ScriptCommand::REQUESTTARGET), reinterpret_cast<int>("COMMAND_REQUESTTARGET"));
    Register(800, HandlerAddress(&ScriptCommand::SETATMOSPHERE), reinterpret_cast<int>("COMMAND_SETATMOSPHERE"));
    Register(0x321, HandlerAddress(&ScriptCommand::SETATMOSPHERE_RGB),
             reinterpret_cast<int>("COMMAND_SETATMOSPHERE_RGB"));
    Register(0x322, HandlerAddress(&ScriptCommand::RESETATMOSPHERE), reinterpret_cast<int>("COMMAND_RESETATMOSPHERE"));
    Register(0x323, HandlerAddress(&ScriptCommand::FB_SETEFFECTRESOURCE),
             reinterpret_cast<int>("COMMAND_FB_SETEFFECTRESOURCE"));
    Register(0x324, HandlerAddress(&ScriptCommand::FB_SETEFFECTENABLED),
             reinterpret_cast<int>("COMMAND_FB_SETEFFECTENABLED"));
    Register(0x325, HandlerAddress(&ScriptCommand::SetObjectProperty),
             reinterpret_cast<int>("COMMAND_SETLOOKATENABLED"));
    Register(0x2f6, HandlerAddress(&ScriptCommand::SetObjectProperty),
             reinterpret_cast<int>("COMMAND_SETSTEALTHENABLED"));
    Register(0x2f7, HandlerAddress(&ScriptCommand::GetObjectProperty),
             reinterpret_cast<int>("COMMAND_GETSTEALTHENABLED"));
    Register(0x329, HandlerAddress(&ScriptCommand::READINIENTRY), reinterpret_cast<int>("COMMAND_READINIENTRY"));
    Register(0x2b6, HandlerAddress(&ScriptCommand::GETPLATFORM), reinterpret_cast<int>("COMMAND_GETPLATFORM"));
    Register(0x273, HandlerAddress(&ScriptCommand::SETCHEATUSEDFLAG),
             reinterpret_cast<int>("COMMAND_SETCHEATUSEDFLAG"));
    Register(0x26b, HandlerAddress(&ScriptCommand::SHOWALLCODEXENTRIES),
             reinterpret_cast<int>("COMMAND_SHOWALLCODEXENTRIES"));
    Register(0x35e, HandlerAddress(&ScriptCommand::ISPACKAGELOADED), reinterpret_cast<int>("COMMAND_ISPACKAGELOADED"));
    Register(0x2fc, HandlerAddress(&ScriptCommand::SetObjectProperty),
             reinterpret_cast<int>("COMMAND_SETCREATURECANBETRACKED"));
    Register(0x2fd, HandlerAddress(&ScriptCommand::GetObjectProperty),
             reinterpret_cast<int>("COMMAND_GETCREATURECANBETRACKED"));
    Register(0x32a, HandlerAddress(&ScriptCommand::SETPLOTACTIONSET),
             reinterpret_cast<int>("COMMAND_SETPLOTACTIONSET"));
    Register(0x31b, HandlerAddress(&ScriptCommand::SETPLOTACTIONSENABLED),
             reinterpret_cast<int>("COMMAND_SETPLOTACTIONSENABLED"));
    Register(0x31c, HandlerAddress(&ScriptCommand::SETPLOTACTIONSTATE),
             reinterpret_cast<int>("COMMAND_SETPLOTACTIONSTATE"));
    Register(0x31d, HandlerAddress(&ScriptCommand::GETPLOTACTIONSTATE),
             reinterpret_cast<int>("COMMAND_GETPLOTACTIONSTATE"));
    Register(0x31e, HandlerAddress(&ScriptCommand::SETPLOTACTIONCOUNT),
             reinterpret_cast<int>("COMMAND_SETPLOTACTIONCOUNT"));
    Register(799, HandlerAddress(&ScriptCommand::GETPLOTACTIONCOUNT),
             reinterpret_cast<int>("COMMAND_GETPLOTACTIONCOUNT"));
    Register(0x35d, HandlerAddress(&ScriptCommand::SETPLOTACTIONCOOLDOWN),
             reinterpret_cast<int>("COMMAND_SETPLOTACTIONCOOLDOWN"));
    Register(0x152, HandlerAddress(&ScriptCommand::DEBUGSENDRAWINPUTEVENT),
             reinterpret_cast<int>("COMMAND_DEBUGSENDRAWINPUTEVENT"));
    Register(0x153, HandlerAddress(&ScriptCommand::DEBUGSETCURSORPOSITION),
             reinterpret_cast<int>("COMMAND_DEBUGSETCURSORPOSITION"));
    Register(0x155, HandlerAddress(&ScriptCommand::GETAUTOLEVELFOLLOWERS),
             reinterpret_cast<int>("COMMAND_GETAUTOLEVELFOLLOWERS"));
    Register(0x259, HandlerAddress(&ScriptCommand::GETSHOWSPECIALMOVEFLOATIES),
             reinterpret_cast<int>("COMMAND_GETSHOWSPECIALMOVEFLOATIES"));
    Register(0x156, HandlerAddress(&ScriptCommand::INITHEARTBEAT), reinterpret_cast<int>("COMMAND_INITHEARTBEAT"));
    Register(0x157, HandlerAddress(&ScriptCommand::ENDHEARTBEAT), reinterpret_cast<int>("COMMAND_ENDHEARTBEAT"));
    Register(0x27e, HandlerAddress(&ScriptCommand::UnlockAchievement),
             reinterpret_cast<int>("COMMAND_UNLOCKACHIEVEMENT"));
    Register(0x268, HandlerAddress(&ScriptCommand::UnlockAchievement),
             reinterpret_cast<int>("COMMAND_UNLOCKACHIEVEMENTBYID"));
    Register(0x275, HandlerAddress(&ScriptCommand::GetHasAchievement),
             reinterpret_cast<int>("COMMAND_GETHASACHIEVEMENT"));
    Register(0x25b, HandlerAddress(&ScriptCommand::GetHasAchievement),
             reinterpret_cast<int>("COMMAND_GETHASACHIEVEMENTBYID"));
    Register(0x26a, HandlerAddress(&ScriptCommand::GETACHIEVEMENTCOUNT),
             reinterpret_cast<int>("COMMAND_GETACHIEVEMENTCOUNT"));
    Register(0x269, HandlerAddress(&ScriptCommand::INCREMENTACHIEVEMENTCOUNT),
             reinterpret_cast<int>("COMMAND_INCREMENTACHIEVEMENTCOUNT"));
    Register(0x27f, HandlerAddress(&ScriptCommand::UPDATESTAT), reinterpret_cast<int>("COMMAND_UPDATESTAT"));
    Register(0x280, HandlerAddress(&ScriptCommand::GETSTAT), reinterpret_cast<int>("COMMAND_GETSTAT"));
    Register(0x276, HandlerAddress(&ScriptCommand::SENDTELEMTRY), reinterpret_cast<int>("COMMAND_SENDTELEMTRY"));
    Register(0x277, HandlerAddress(&ScriptCommand::UPLOADSCREENSHOT),
             reinterpret_cast<int>("COMMAND_UPLOADSCREENSHOT"));
    Register(0x345, HandlerAddress(&ScriptCommand::LOGSTORYEVENT), reinterpret_cast<int>("COMMAND_LOGSTORYEVENT"));
    Register(0x33c, HandlerAddress(&ScriptCommand::GETPRCENABLED), reinterpret_cast<int>("COMMAND_GETPRCENABLED"));
    Register(0x33f, HandlerAddress(&ScriptCommand::BUYDOWNLOAD), reinterpret_cast<int>("COMMAND_BUYDOWNLOAD"));
    Register(0x344, HandlerAddress(&ScriptCommand::ISPRCAVAILABLE), reinterpret_cast<int>("COMMAND_ISPRCAVAILABLE"));
    Register(0x354, HandlerAddress(&ScriptCommand::OPENJOURNALPRCTAB),
             reinterpret_cast<int>("COMMAND_OPENJOURNALPRCTAB"));
    Register(0x359, HandlerAddress(&ScriptCommand::ISPRC), reinterpret_cast<int>("COMMAND_ISPRC"));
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

#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

#include "CVirtualMachineCommands.h"
#include "CGameObject.h"
#include "CCObject.h"
#include "CClientExoApp.h"
#include "CCArea.h"
#include "CCModule.h"
#include "CDataArrays.h"
#include "CScriptLocation.h"
#include "CScriptEvent.h"
#include "CGameEffect.h"
#include "Command.h"
#include "LocString.h"
#undef GetObject

using ECBase::ECString;

static __forceinline void DescribeName(ECString *out, CGameObject *object)
{
    if (object->AsObject())
    {
        *out = reinterpret_cast<CCObject *>(object->AsObject())->tagText;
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
// FUNCTION: 0x00666F10
void CVirtualMachineCommands::DescribeGameDefinedStructure(int type, void *structure, int *status, void **outLabel,
                                                           void **outValue)
{
    ECString *label;
    ECString *value;
    unsigned i;
    if (!structure)
    {
        *status = 0;
        return;
    }
    if (type == 0)
    {
        CScriptEvent *data = static_cast<CScriptEvent *>(structure);
        label = new ECString;
        value = new ECString;
        ECString::Format(label, L"Event Type");
        ECString::Format(value, L"%d", EventType(*data));
        *outLabel = label;
        *outValue = value;
        label = new ECString;
        value = new ECString;
        CGameObject *creator = g_clientExoApp->GetGameObjectById(Creator(*data));
        if (creator)
            DescribeName(value, creator);
        else
            value->Assign(L"OBJECT_INVALID");
        ECString::Format(label, L"Creator");
        outLabel[1] = label;
        outValue[1] = value;
        *status = 2;
        for (i = 0; i < data->integers->size(); ++i)
        {
            label = new ECString;
            value = new ECString;
            ECString::Format(label, L"Integer %d", i);
            ECString::Format(value, L"%d", data->GetInteger(i));
            outLabel[*status] = label;
            outValue[*status] = value;
            ++*status;
        }
        for (i = 0; i < data->floats->size(); ++i)
        {
            label = new ECString;
            value = new ECString;
            ECString::Format(label, L"Float %d", i);
            ECString::Format(value, L"%f", (double)data->GetFloat(i));
            outLabel[*status] = label;
            outValue[*status] = value;
            ++*status;
        }
        for (i = 0; i < data->strings->size(); ++i)
        {
            label = new ECString;
            value = new ECString;
            ECString::Format(label, L"String %d", i);
            *value = *data->GetString(i);
            outLabel[*status] = label;
            outValue[*status] = value;
            ++*status;
        }
        for (i = 0; i < data->objects->size(); ++i)
        {
            label = new ECString;
            value = new ECString;
            ECString::Format(label, L"Object %d", i);
            CClientExoApp *app = g_clientExoApp;
            unsigned objectId = data->GetObject(i);
            CGameObject *object = app->GetGameObjectById(objectId);
            if (object)
                DescribeName(value, object);
            else
                *value = "OBJECT_INVALID";
            outLabel[*status] = label;
            outValue[*status] = value;
            ++*status;
        }
    }
    else if (type == 1)
    {
        CScriptLocation *location = static_cast<CScriptLocation *>(structure);
        *status = 2;
        value = new ECString;
        label = new ECString;
        ECString::Format(label, L"Area");
        CCArea *area = g_clientExoApp->GetAreaById(AreaId(*location));
        if (area)
            *value = *area->areaName.GetText();
        else
            ECString::Format(value, L"OBJECT_INVALID");
        *outLabel = label;
        *outValue = value;
        label = new ECString;
        value = new ECString;
        ECString::Format(label, L"Position");
        ECString::Format(value, L"{%f,%f,%f}", Component(GetPosition(*location), 0),
                         Component(GetPosition(*location), 1), Component(GetPosition(*location), 2));
        outLabel[1] = label;
        outValue[1] = value;
    }
    else if (type == 2)
    {
        Command *command = static_cast<Command *>(structure);
        label = new ECString;
        value = new ECString;
        ECString::Format(label, L"Command Id");
        ECString::Format(value, L"%d", static_cast<unsigned>(command->type));
        *outLabel = label;
        *outValue = value;
        *status = 1;
        if (Parameters(*command) && Parameters(*command)->integers)
            DescribeNumericFields(Parameters(*command)->integers, L"Integer %d", L"%d", status, outLabel, outValue);
        if (Parameters(*command) && Parameters(*command)->floats)
            DescribeNumericFields(Parameters(*command)->floats, L"Float %d", L"%f", status, outLabel, outValue);
        if (Parameters(*command) && Parameters(*command)->flags)
            DescribeNumericFields(Parameters(*command)->flags, L"Bool %d", L"%d", status, outLabel, outValue);
        if (Parameters(*command) && Parameters(*command)->strings)
            DescribeStringFields(Parameters(*command)->strings, status, outLabel, outValue);
        if (Parameters(*command) && Parameters(*command)->objects)
        {
            ECBase::ECDynArray<unsigned> *array = Parameters(*command)->objects;
            for (i = 0; i < array->size(); ++i)
            {
                label = new ECString;
                value = new ECString;
                ECString::Format(label, L"Object %d", i);
                CGameObject *object = g_clientExoApp->GetGameObjectById((*array)[i]);
                if (object)
                    DescribeName(value, object);
                else
                    *value = "OBJECT_INVALID";
                outLabel[*status] = label;
                outValue[*status] = value;
                ++*status;
            }
        }
    }
    else if (type == 3)
    {
        CGameEffect *data = static_cast<CGameEffect *>(structure);
        label = new ECString;
        value = new ECString;
        ECString::Format(label, L"Type");
        ECString::Format(value, L"%d", EffectType(*data));
        *outLabel = label;
        *outValue = value;
        label = new ECString;
        value = new ECString;
        ECString::Format(label, L"Duration Type");
        int durationType = data->durationType;
        switch (durationType)
        {
        case 1:
            ECString::Format(value, L"DURATION_TYPE_INSTANT");
            break;
        case 2:
            ECString::Format(value, L"DURATION_TYPE_TEMPORARY");
            break;
        case 3:
            ECString::Format(value, L"DURATION_TYPE_PERMANENT");
            break;
        case 4:
            ECString::Format(value, L"DURATION_TYPE_EQUIPPED");
            break;
        case 5:
            ECString::Format(value, L"DURATION_TYPE_INNATE");
            break;
        default:
            ECString::Format(value, L"%d", durationType);
            break;
        }
        outLabel[1] = label;
        outValue[1] = value;
        label = new ECString;
        value = new ECString;
        ECString::Format(label, L"Subtype");
        ECString::Format(value, L"SUBTYPE_INVALID");
        outLabel[2] = label;
        outValue[2] = value;
        label = new ECString;
        value = new ECString;
        ECString::Format(label, L"Duration Time");
        ECString::Format(value, L"%d", Duration(*data));
        outLabel[3] = label;
        outValue[3] = value;
        *status = 4;
        if (data->integers)
            DescribeNumericFields(data->integers, L"Integer %d", L"%d", status, outLabel, outValue);
        if (data->floats)
            DescribeNumericFields(data->floats, L"Float %d", L"%f", status, outLabel, outValue);
        if (data->CDataArrays::flags)
            DescribeNumericFields(data->CDataArrays::flags, L"Bool %d", L"%d", status, outLabel, outValue);
        if (data->strings)
            DescribeStringFields(data->strings, status, outLabel, outValue);
        if (data->objects)
        {
            ECBase::ECDynArray<unsigned> *array = data->objects;
            for (i = 0; i < array->size(); ++i)
            {
                label = new ECString;
                value = new ECString;
                ECString::Format(label, L"Object %d", i);
                CGameObject *object = g_clientExoApp->GetGameObjectById(EffectObjectId(*array, i));
                if (object)
                    DescribeName(value, object);
                else
                    *value = "OBJECT_INVALID";
                outLabel[*status] = label;
                outValue[*status] = value;
                ++*status;
            }
        }
    }
    else if (type == 4)
    {
        *status = 1;
        label = new ECString;
        value = new ECString;
        ECString::Format(label, L"Item Property!");
        ECString::Format(value, L"To Be Defined");
        *outLabel = label;
        *outValue = value;
    }
    else if (type == 5)
    {
        *status = 1;
        label = new ECString;
        value = new ECString;
        ECString::Format(label, L"Player Number");
        ECString::Format(value, L"%d", reinterpret_cast<int>(structure));
        *outLabel = label;
        *outValue = value;
    }
}
