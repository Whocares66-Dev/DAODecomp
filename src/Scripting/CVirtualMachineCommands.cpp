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

#include "VMCommandHandler.h"

typedef int(__thiscall *ReceiveTcpSocketFn)(CNetLayer *, int *, void *, void *);

CTlkTable *g_tlkTable;

extern const bool DAT_00AF1110;

__forceinline void GetText(CTlkTable *table, int id, ECBase::ECString *out)
{
    table->tlkFlag = DAT_00AF1110;
    table->GetString(id, static_cast<ECBase::ECString *>(out), 0);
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
            Command *local = static_cast<Command *>(obj);
            h->pool.Release(&local);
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
        master->AppendCommaText(*(ECBase::ECString *)text);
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

// FUNCTION: 0x00675210
void CVirtualMachineCommands::InitializeCommands()
{
    commandTable = (void **)::operator new(0xd7c);
    for (int i = 0; i < 0x35f; ++i)
    {
        commandTable[i] = 0;
    }
    Register(0, HandlerAddress(&ScriptCommand::PRINTINTEGER), "COMMAND_PRINTINTEGER");
    Register(1, HandlerAddress(&ScriptCommand::PRINTFLOAT), "COMMAND_PRINTFLOAT");
    Register(2, HandlerAddress(&ScriptCommand::PRINTSTRING), "COMMAND_PRINTSTRING");
    Register(3, HandlerAddress(&ScriptCommand::PRINTOBJECT), "COMMAND_PRINTOBJECT");
    Register(4, HandlerAddress(&ScriptCommand::PRINTVECTOR), "COMMAND_PRINTVECTOR");
    Register(5, HandlerAddress(&ScriptCommand::PRINTTOLOG), "COMMAND_PRINTTOLOG");
    Register(0x8f, HandlerAddress(&ScriptCommand::LOGTRACE), "COMMAND_LOGTRACE");
    Register(0x82, HandlerAddress(&ScriptCommand::PRINTTOLOGANDFLUSH), "COMMAND_PRINTTOLOGANDFLUSH");
    Register(0x2a2, HandlerAddress(&ScriptCommand::IgnoreString), "COMMAND_WARNING");
    Register(0x2a8, HandlerAddress(&ScriptCommand::PROBE), "COMMAND_PROBE");
    Register(0x2c1, HandlerAddress(&ScriptCommand::GETTIME), "COMMAND_GETTIME");
    Register(0xb0, HandlerAddress(&ScriptCommand::GETLOWRESTIMER), "COMMAND_GETLOWRESTIMER");
    Register(0x51, HandlerAddress(&ScriptCommand::PRINTTOSCREEN), "COMMAND_PRINTTOSCREEN");
    Register(0x52, HandlerAddress(&ScriptCommand::PRINTTOLOGWINDOW), "COMMAND_PRINTTOLOGWINDOW");
    Register(0x2dd, HandlerAddress(&ScriptCommand::PRINTRESOURCE), "COMMAND_PRINTRESOURCE");
    Register(0xae, HandlerAddress(&ScriptCommand::IgnoreString), "COMMAND_SENDTORUNDB");
    Register(0xaf, HandlerAddress(&ScriptCommand::SENDGAMEEVENTTORUNDB), "COMMAND_SENDGAMEEVENTTORUNDB");
    Register(599, HandlerAddress(&ScriptCommand::TAKESCREENSHOT), "COMMAND_TAKESCREENSHOT");
    Register(0x334, HandlerAddress(&ScriptCommand::SCREENSHOT), "COMMAND_SCREENSHOT");
    Register(0x14b, HandlerAddress(&ScriptCommand::GETDEBUGHELPERSENABLED), "COMMAND_GETDEBUGHELPERSENABLED");
    Register(6, HandlerAddress(&ScriptCommand::ASSIGNFUNCTION), "COMMAND_ASSIGNFUNCTION");
    Register(7, HandlerAddress(&ScriptCommand::DELAYFUNCTION), "COMMAND_DELAYFUNCTION");
    Register(8, HandlerAddress(&ScriptCommand::EXECUTESCRIPT), "COMMAND_EXECUTESCRIPT");
    Register(9, HandlerAddress(&ScriptCommand::GETM2DASTRING), "COMMAND_GETM2DASTRING");
    Register(0xd, HandlerAddress(&ScriptCommand::GETM2DARESOURCE), "COMMAND_GETM2DARESOURCE");
    Register(0x29b, HandlerAddress(&ScriptCommand::GETM2DAINT), "COMMAND_GETM2DAINT");
    Register(0x8a, HandlerAddress(&ScriptCommand::GETM2DAFLOAT), "COMMAND_GETM2DAFLOAT");
    Register(0xb, HandlerAddress(&ScriptCommand::GETM2DAROWS), "COMMAND_GETM2DAROWS");
    Register(0xc, HandlerAddress(&ScriptCommand::GETM2DACOLUMNS), "COMMAND_GETM2DACOLUMNS");
    Register(0xe, HandlerAddress(&ScriptCommand::GETTLKTABLESTRING), "COMMAND_GETTLKTABLESTRING");
    Register(0xf, HandlerAddress(&ScriptCommand::GETGAMEDIFFICULTY), "COMMAND_GETGAMEDIFFICULTY");
    Register(0x353, HandlerAddress(&ScriptCommand::GETGRAPHICSDETAILLEVEL), "COMMAND_GETGRAPHICSDETAILLEVEL");
    Register(0x10, HandlerAddress(&ScriptCommand::DEBUGSPAWNDEBUGGER), "COMMAND_DEBUGSPAWNDEBUGGER");
    Register(0x2c0, HandlerAddress(&ScriptCommand::CONSOLECOMMAND), "COMMAND_CONSOLECOMMAND");
    Register(0x91, HandlerAddress(&ScriptCommand::GETCURRENTSCRIPTNAME), "COMMAND_GETCURRENTSCRIPTNAME");
    Register(0x134, HandlerAddress(&ScriptCommand::GETCURRENTSCRIPTRESOURCE), "COMMAND_GETCURRENTSCRIPTRESOURCE");
    Register(0x25a, HandlerAddress(&ScriptCommand::GETGAMEPLOTASSIST), "COMMAND_GETGAMEPLOTASSIST");
    Register(0x349, HandlerAddress(&ScriptCommand::GETHASHEDM2DAINT), "COMMAND_GETHASHEDM2DAINT");
    Register(0x358, HandlerAddress(&ScriptCommand::GETM2DAROWIDFROMROWINDEX), "COMMAND_GETM2DAROWIDFROMROWINDEX");
    Register(0x11, HandlerAddress(&ScriptCommand::GETFACING), "COMMAND_GETFACING");
    Register(0x12, HandlerAddress(&ScriptCommand::SETFACING), "COMMAND_SETFACING");
    Register(0x290, HandlerAddress(&ScriptCommand::GETORIENTATION), "COMMAND_GETORIENTATION");
    Register(0x291, HandlerAddress(&ScriptCommand::SETORIENTATION), "COMMAND_SETORIENTATION");
    Register(0x15, HandlerAddress(&ScriptCommand::GETPOSITION), "COMMAND_GETPOSITION");
    Register(0x16, HandlerAddress(&ScriptCommand::SETPOSITION), "COMMAND_SETPOSITION");
    Register(0x17, HandlerAddress(&ScriptCommand::SETFACINGPOSITION), "COMMAND_SETFACINGPOSITION");
    Register(0x18, HandlerAddress(&ScriptCommand::SETFACINGOBJECT), "COMMAND_SETFACINGOBJECT");
    Register(0xa1, HandlerAddress(&ScriptCommand::GETANGLEBETWEENOBJECTS), "COMMAND_GETANGLEBETWEENOBJECTS");
    Register(0x19, HandlerAddress(&ScriptCommand::RANDOM), "COMMAND_RANDOM");
    Register(0x2ff, HandlerAddress(&ScriptCommand::RANDOMFLOAT), "COMMAND_RANDOMFLOAT");
    Register(0x1a, HandlerAddress(&ScriptCommand::ABS), "COMMAND_ABS");
    Register(0x1b, HandlerAddress(&ScriptCommand::FABS), "COMMAND_FABS");
    Register(0x1c, HandlerAddress(&ScriptCommand::COS), "COMMAND_COS");
    Register(0x1d, HandlerAddress(&ScriptCommand::SIN), "COMMAND_SIN");
    Register(0x1e, HandlerAddress(&ScriptCommand::TAN), "COMMAND_TAN");
    Register(0x1f, HandlerAddress(&ScriptCommand::ACOS), "COMMAND_ACOS");
    Register(0x20, HandlerAddress(&ScriptCommand::ASIN), "COMMAND_ASIN");
    Register(0x21, HandlerAddress(&ScriptCommand::ATAN), "COMMAND_ATAN");
    Register(0x22, HandlerAddress(&ScriptCommand::LOG), "COMMAND_LOG");
    Register(0x23, HandlerAddress(&ScriptCommand::POW), "COMMAND_POW");
    Register(0x24, HandlerAddress(&ScriptCommand::SQRT), "COMMAND_SQRT");
    Register(0x25, HandlerAddress(&ScriptCommand::GETDISTANCEBETWEENOBJECTS), "COMMAND_GETDISTANCEBETWEENOBJECTS");
    Register(0x26, HandlerAddress(&ScriptCommand::GETDISTANCEBETWEENLOCATIONS), "COMMAND_GETDISTANCEBETWEENLOCATIONS");
    Register(0x27, HandlerAddress(&ScriptCommand::INTRIGGER), "COMMAND_INTRIGGER");
    Register(0x28, HandlerAddress(&ScriptCommand::ISVECTOREMPTY), "COMMAND_ISVECTOREMPTY");
    Register(0x29, HandlerAddress(&ScriptCommand::VECTOR), "COMMAND_VECTOR");
    Register(0x2a, HandlerAddress(&ScriptCommand::GETVECTORMAGNITUDE), "COMMAND_GETVECTORMAGNITUDE");
    Register(0x2b, HandlerAddress(&ScriptCommand::GETVECTORNORMALIZE), "COMMAND_GETVECTORNORMALIZE");
    Register(0x2c, HandlerAddress(&ScriptCommand::ANGLETOVECTOR), "COMMAND_ANGLETOVECTOR");
    Register(0x2d, HandlerAddress(&ScriptCommand::VECTORTOANGLE), "COMMAND_VECTORTOANGLE");
    Register(0x2e, HandlerAddress(&ScriptCommand::CHECKLINEOFSIGHTOBJECT), "COMMAND_CHECKLINEOFSIGHTOBJECT");
    Register(0x2f, HandlerAddress(&ScriptCommand::CHECKLINEOFSIGHTPOSITION), "COMMAND_CHECKLINEOFSIGHTPOSITION");
    Register(0x30, HandlerAddress(&ScriptCommand::INTTOFLOAT), "COMMAND_INTTOFLOAT");
    Register(0x31, HandlerAddress(&ScriptCommand::FLOATTOINT), "COMMAND_FLOATTOINT");
    Register(0x32, HandlerAddress(&ScriptCommand::INTTOSTRING), "COMMAND_INTTOSTRING");
    Register(0x95, HandlerAddress(&ScriptCommand::TOSTRING), "COMMAND_TOSTRING");
    Register(0x33, HandlerAddress(&ScriptCommand::StringToInt), "COMMAND_STRINGTOINT");
    Register(0x34, HandlerAddress(&ScriptCommand::FLOATTOSTRING), "COMMAND_FLOATTOSTRING");
    Register(0x35, HandlerAddress(&ScriptCommand::STRINGTOFLOAT), "COMMAND_STRINGTOFLOAT");
    Register(0x36, HandlerAddress(&ScriptCommand::OBJECTTOSTRING), "COMMAND_OBJECTTOSTRING");
    Register(0x37, HandlerAddress(&ScriptCommand::VECTORTOSTRING), "COMMAND_VECTORTOSTRING");
    Register(0x38, HandlerAddress(&ScriptCommand::STRINGTOVECTOR), "COMMAND_STRINGTOVECTOR");
    Register(0x39, HandlerAddress(&ScriptCommand::INTTOHEXSTRING), "COMMAND_INTTOHEXSTRING");
    Register(0x3a, HandlerAddress(&ScriptCommand::StringToInt), "COMMAND_HEXSTRINGTOINT");
    Register(0x3b, HandlerAddress(&ScriptCommand::CHARTOINT), "COMMAND_CHARTOINT");
    Register(0x3c, HandlerAddress(&ScriptCommand::INTTOCHAR), "COMMAND_INTTOCHAR");
    Register(0x3d, HandlerAddress(&ScriptCommand::FEETTOMETERS), "COMMAND_FEETTOMETERS");
    Register(0x3e, HandlerAddress(&ScriptCommand::YARDSTOMETERS), "COMMAND_YARDSTOMETERS");
    Register(0x2dc, HandlerAddress(&ScriptCommand::RESOURCETOSTRING), "COMMAND_RESOURCETOSTRING");
    Register(0x17f, HandlerAddress(&ScriptCommand::SPLITSTRING), "COMMAND_SPLITSTRING");
    Register(0x3f, HandlerAddress(&ScriptCommand::GETLOCALINT), "COMMAND_GETLOCALINT");
    Register(0x40, HandlerAddress(&ScriptCommand::SETLOCALINT), "COMMAND_SETLOCALINT");
    Register(0x42, HandlerAddress(&ScriptCommand::GETLOCALFLOAT), "COMMAND_GETLOCALFLOAT");
    Register(0x43, HandlerAddress(&ScriptCommand::SETLOCALFLOAT), "COMMAND_SETLOCALFLOAT");
    Register(0x45, HandlerAddress(&ScriptCommand::GETLOCALSTRING), "COMMAND_GETLOCALSTRING");
    Register(0x46, HandlerAddress(&ScriptCommand::SETLOCALSTRING), "COMMAND_SETLOCALSTRING");
    Register(0x48, HandlerAddress(&ScriptCommand::GETLOCALOBJECT), "COMMAND_GETLOCALOBJECT");
    Register(0x49, HandlerAddress(&ScriptCommand::SETLOCALOBJECT), "COMMAND_SETLOCALOBJECT");
    Register(0x4b, HandlerAddress(&ScriptCommand::GETLOCALLOCATION), "COMMAND_GETLOCALLOCATION");
    Register(0x4c, HandlerAddress(&ScriptCommand::SETLOCALLOCATION), "COMMAND_SETLOCALLOCATION");
    Register(0x4e, HandlerAddress(&ScriptCommand::GETLOCALPLAYER), "COMMAND_GETLOCALPLAYER");
    Register(0x4f, HandlerAddress(&ScriptCommand::SETLOCALPLAYER), "COMMAND_SETLOCALPLAYER");
    Register(0x54, HandlerAddress(&ScriptCommand::GETLOCALEVENT), "COMMAND_GETLOCALEVENT");
    Register(0x55, HandlerAddress(&ScriptCommand::SETLOCALEVENT), "COMMAND_SETLOCALEVENT");
    Register(0x57, HandlerAddress(&ScriptCommand::GETLOCALCOMMAND), "COMMAND_GETLOCALCOMMAND");
    Register(0x58, HandlerAddress(&ScriptCommand::SETLOCALCOMMAND), "COMMAND_SETLOCALCOMMAND");
    Register(0x5a, HandlerAddress(&ScriptCommand::GETLOCALEFFECT), "COMMAND_GETLOCALEFFECT");
    Register(0x5b, HandlerAddress(&ScriptCommand::SETLOCALEFFECT), "COMMAND_SETLOCALEFFECT");
    Register(0x5d, (void *)0, "COMMAND_GETLOCALITEMPROPERTY");
    Register(0x5e, (void *)0, "COMMAND_SETLOCALITEMPROPERTY");
    Register(0x2e0, HandlerAddress(&ScriptCommand::GETLOCALRESOURCE), "COMMAND_GETLOCALRESOURCE");
    Register(0x2e1, HandlerAddress(&ScriptCommand::SETLOCALRESOURCE), "COMMAND_SETLOCALRESOURCE");
    Register(0x60, HandlerAddress(&ScriptCommand::GETSTRINGLENGTH), "COMMAND_GETSTRINGLENGTH");
    Register(0x61, HandlerAddress(&ScriptCommand::STRINGUPPERCASE), "COMMAND_STRINGUPPERCASE");
    Register(0x62, HandlerAddress(&ScriptCommand::STRINGLOWERCASE), "COMMAND_STRINGLOWERCASE");
    Register(99, HandlerAddress(&ScriptCommand::STRINGRIGHT), "COMMAND_STRINGRIGHT");
    Register(100, HandlerAddress(&ScriptCommand::STRINGLEFT), "COMMAND_STRINGLEFT");
    Register(0x65, HandlerAddress(&ScriptCommand::INSERTSTRING), "COMMAND_INSERTSTRING");
    Register(0x66, HandlerAddress(&ScriptCommand::SUBSTRING), "COMMAND_SUBSTRING");
    Register(0x67, HandlerAddress(&ScriptCommand::FINDSUBSTRING), "COMMAND_FINDSUBSTRING");
    Register(0x68, HandlerAddress(&ScriptCommand::ISSTRINGEMPTY), "COMMAND_ISSTRINGEMPTY");
    Register(0xb3, HandlerAddress(&ScriptCommand::GETSTRINGBYSTRID), "COMMAND_GETSTRINGBYSTRID");
    Register(0x69, HandlerAddress(&ScriptCommand::SIGNALEVENT), "COMMAND_SIGNALEVENT");
    Register(0x6a, HandlerAddress(&ScriptCommand::EVENT), "COMMAND_EVENT");
    Register(0x6b, HandlerAddress(&ScriptCommand::ISEVENTVALID), "COMMAND_ISEVENTVALID");
    Register(0x6c, HandlerAddress(&ScriptCommand::GETCURRENTEVENT), "COMMAND_GETCURRENTEVENT");
    Register(0x6d, HandlerAddress(&ScriptCommand::GETEVENTCREATOR), "COMMAND_GETEVENTCREATOR");
    Register(0x6e, HandlerAddress(&ScriptCommand::SETEVENTCREATOR), "COMMAND_SETEVENTCREATOR");
    Register(0x6f, HandlerAddress(&ScriptCommand::GETEVENTTYPE), "COMMAND_GETEVENTTYPE");
    Register(0x70, HandlerAddress(&ScriptCommand::SETEVENTTYPE), "COMMAND_SETEVENTTYPE");
    Register(0x71, HandlerAddress(&ScriptCommand::GETEVENTINTEGER), "COMMAND_GETEVENTINTEGER");
    Register(0x72, HandlerAddress(&ScriptCommand::SETEVENTINTEGER), "COMMAND_SETEVENTINTEGER");
    Register(0x73, HandlerAddress(&ScriptCommand::GETEVENTFLOAT), "COMMAND_GETEVENTFLOAT");
    Register(0x74, HandlerAddress(&ScriptCommand::SETEVENTFLOAT), "COMMAND_SETEVENTFLOAT");
    Register(0x75, HandlerAddress(&ScriptCommand::GETEVENTOBJECT), "COMMAND_GETEVENTOBJECT");
    Register(0x76, HandlerAddress(&ScriptCommand::SETEVENTOBJECT), "COMMAND_SETEVENTOBJECT");
    Register(0x77, HandlerAddress(&ScriptCommand::GETEVENTSTRING), "COMMAND_GETEVENTSTRING");
    Register(0x78, HandlerAddress(&ScriptCommand::SETEVENTSTRING), "COMMAND_SETEVENTSTRING");
    Register(0x83, HandlerAddress(&ScriptCommand::GETEVENTLOCATION), "COMMAND_GETEVENTLOCATION");
    Register(0x84, HandlerAddress(&ScriptCommand::SETEVENTLOCATION), "COMMAND_SETEVENTLOCATION");
    Register(0x2df, HandlerAddress(&ScriptCommand::GETEVENTRESOURCE), "COMMAND_GETEVENTRESOURCE");
    Register(0x2de, HandlerAddress(&ScriptCommand::SETEVENTRESOURCE), "COMMAND_SETEVENTRESOURCE");
    Register(0x79, HandlerAddress(&ScriptCommand::HANDLEEVENT), "COMMAND_HANDLEEVENT");
    Register(0x7a, HandlerAddress(&ScriptCommand::SETEVENTSCRIPT), "COMMAND_SETEVENTSCRIPT");
    Register(0x7b, HandlerAddress(&ScriptCommand::ENABLEEVENT), "COMMAND_ENABLEEVENT");
    Register(0x7c, HandlerAddress(&ScriptCommand::REGISTEREVENTLISTENER), "COMMAND_REGISTEREVENTLISTENER");
    Register(0x7d, HandlerAddress(&ScriptCommand::UNREGISTEREVENTLISTENER), "COMMAND_UNREGISTEREVENTLISTENER");
    Register(0x7e, HandlerAddress(&ScriptCommand::GETEVENTTARGET), "COMMAND_GETEVENTTARGET");
    Register(0x80, HandlerAddress(&ScriptCommand::DELAYEVENT), "COMMAND_DELAYEVENT");
    Register(0x85, HandlerAddress(&ScriptCommand::HANDLEEVENT_STRING), "COMMAND_HANDLEEVENT_STRING");
    Register(0xce, HandlerAddress(&ScriptCommand::ISOBJECTVALID), "COMMAND_ISOBJECTVALID");
    Register(0xcf, HandlerAddress(&ScriptCommand::GETOBJECTTYPE), "COMMAND_GETOBJECTTYPE");
    Register(0xd0, HandlerAddress(&ScriptCommand::GETRESREF), "COMMAND_GETRESREF");
    Register(0x346, HandlerAddress(&ScriptCommand::GETNAMESTRREF), "COMMAND_GETNAMESTRREF");
    Register(0xd1, HandlerAddress(&ScriptCommand::GETTAG), "COMMAND_GETTAG");
    Register(0xd2, HandlerAddress(&ScriptCommand::SETTAG), "COMMAND_SETTAG");
    Register(0x132, HandlerAddress(&ScriptCommand::CREATEOBJECT), "COMMAND_CREATEOBJECT");
    Register(0xd3, HandlerAddress(&ScriptCommand::GETOBJECTBYTAG), "COMMAND_GETOBJECTBYTAG");
    Register(0xd4, HandlerAddress(&ScriptCommand::CREATEITEMONOBJECT), "COMMAND_CREATEITEMONOBJECT");
    Register(0xd5, HandlerAddress(&ScriptCommand::CREATEPOOL), "COMMAND_CREATEPOOL");
    Register(0xd6, HandlerAddress(&ScriptCommand::DESTROYOBJECT), "COMMAND_DESTROYOBJECT");
    Register(0xd7, HandlerAddress(&ScriptCommand::ISDESTROYABLE), "COMMAND_ISDESTROYABLE");
    Register(0xd8, HandlerAddress(&ScriptCommand::SETDESTROYABLE), "COMMAND_SETDESTROYABLE");
    Register(0xd9, HandlerAddress(&ScriptCommand::ISPLOT), "COMMAND_ISPLOT");
    Register(0xda, HandlerAddress(&ScriptCommand::SETPLOT), "COMMAND_SETPLOT");
    Register(0xdb, HandlerAddress(&ScriptCommand::ISIMMORTAL), "COMMAND_ISIMMORTAL");
    Register(0xdc, HandlerAddress(&ScriptCommand::SETIMMORTAL), "COMMAND_SETIMMORTAL");
    Register(0xdd, HandlerAddress(&ScriptCommand::GETAILEVEL), "COMMAND_GETAILEVEL");
    Register(0xde, HandlerAddress(&ScriptCommand::SETAILEVEL), "COMMAND_SETAILEVEL");
    Register(0xdf, HandlerAddress(&ScriptCommand::GetAreaOrAttackTarget), "COMMAND_GETAREA");
    Register(0xe0, HandlerAddress(&ScriptCommand::GETMODULE), "COMMAND_GETMODULE");
    Register(0xe2, HandlerAddress(&CSCommandHandler::AppearStart), "COMMAND_ISITEMIDENTIFIED");
    Register(0xe3, HandlerAddress(&CSCommandHandler::AppearStart), "COMMAND_SETITEMIDENTIFIED");
    Register(0xe4, HandlerAddress(&CSCommandHandler::AppearStart), "COMMAND_GETITEMIDENTIFYLOREDIFFICULTY");
    Register(0xe5, HandlerAddress(&CSCommandHandler::AppearStart), "COMMAND_SETITEMIDENTIFYLOREDIFFICULTY");
    Register(0xe6, HandlerAddress(&CSCommandHandler::AppearStart), "COMMAND_RESTOREOBJECT");
    Register(0xe7, HandlerAddress(&CSCommandHandler::AppearStart), "COMMAND_GETCREATURESTEALTHMODE");
    Register(0xe8, HandlerAddress(&CSCommandHandler::AppearStart), "COMMAND_ISCREATURESKILLSUCCESSFUL");
    Register(0x2db, HandlerAddress(&ScriptCommand::ISCONJURING), "COMMAND_ISCONJURING");
    Register(0x8d, HandlerAddress(&ScriptCommand::GetObjectProperty), "COMMAND_GETACTIVE");
    Register(0x8c, HandlerAddress(&ScriptCommand::SETACTIVE), "COMMAND_SETACTIVE");
    Register(0x18a, HandlerAddress(&ScriptCommand::SetAttackOrAimLoopDuration), "COMMAND_SETAIMLOOPDURATION");
    Register(0x161, HandlerAddress(&ScriptCommand::SetAttackOrAimLoopDuration), "COMMAND_SETATTACKDURATION");
    Register(0x2a1, HandlerAddress(&ScriptCommand::FilterOrGetObjectsInShape), "COMMAND_GETALLOBJECTSINSHAPE");
    Register(0xc5, HandlerAddress(&ScriptCommand::FilterOrGetObjectsInShape), "COMMAND_FILTEROBJECTSINSHAPE");
    Register(0xcd, HandlerAddress(&ScriptCommand::GETCREATURESINMELEERING), "COMMAND_GETCREATURESINMELEERING");
    Register(0x25e, HandlerAddress(&ScriptCommand::GETMELEERINGPOSITION), "COMMAND_GETMELEERINGPOSITION");
    Register(0xc4, HandlerAddress(&ScriptCommand::PLAYOVERLAYANIMATION), "COMMAND_PLAYOVERLAYANIMATION");
    Register(0xbb, HandlerAddress(&ScriptCommand::SETFORCEVISIBLE), "COMMAND_SETFORCEVISIBLE");
    Register(0xc1, HandlerAddress(&ScriptCommand::FireProjectile), "COMMAND_FIREPROJECTILE");
    Register(0x172, HandlerAddress(&ScriptCommand::FireProjectile), "COMMAND_FIREHOMINGPROJECTILE");
    Register(0x173, HandlerAddress(&ScriptCommand::SETPROJECTILEIMPACTEVENT), "COMMAND_SETPROJECTILEIMPACTEVENT");
    Register(0x2a4, HandlerAddress(&ScriptCommand::SetObjectProperty), "COMMAND_SETINTERACTIVE");
    Register(0x2a5, HandlerAddress(&ScriptCommand::GetObjectProperty), "COMMAND_GETINTERACTIVE");
    Register(0x16b, HandlerAddress(&ScriptCommand::GETISHUMANOID), "COMMAND_GETISHUMANOID");
    Register(0x182, HandlerAddress(&ScriptCommand::SCALEEQUIPPEDITEMS), "COMMAND_SCALEEQUIPPEDITEMS");
    Register(0x184, HandlerAddress(&ScriptCommand::ISMOVING), "COMMAND_ISMOVING");
    Register(0xcc, HandlerAddress(&ScriptCommand::UPDATETHREATTABLE), "COMMAND_UPDATETHREATTABLE");
    Register(0xcb, HandlerAddress(&ScriptCommand::CLEARENEMYTHREAT), "COMMAND_CLEARENEMYTHREAT");
    Register(0xca, HandlerAddress(&ScriptCommand::CLEARTHREATTABLE), "COMMAND_CLEARTHREATTABLE");
    Register(0xc9, HandlerAddress(&ScriptCommand::GETTHREATTABLESIZE), "COMMAND_GETTHREATTABLESIZE");
    Register(200, HandlerAddress(&ScriptCommand::GETTHREATENEMY), "COMMAND_GETTHREATENEMY");
    Register(199, HandlerAddress(&ScriptCommand::GETTHREATVALUEBYINDEX), "COMMAND_GETTHREATVALUEBYINDEX");
    Register(0xc6, HandlerAddress(&ScriptCommand::GETTHREATVALUEBYOBJECTID), "COMMAND_GETTHREATVALUEBYOBJECTID");
    Register(0xe9, HandlerAddress(&ScriptCommand::GETHEALTH), "COMMAND_GETHEALTH");
    Register(0xea, HandlerAddress(&ScriptCommand::SETHEALTH), "COMMAND_SETHEALTH");
    Register(0xeb, HandlerAddress(&ScriptCommand::GETMAXHEALTH), "COMMAND_GETMAXHEALTH");
    Register(0xec, HandlerAddress(&ScriptCommand::SETMAXHEALTH), "COMMAND_SETMAXHEALTH");
    Register(0xed, HandlerAddress(&ScriptCommand::ISDEAD), "COMMAND_ISDEAD");
    Register(0x146, HandlerAddress(&ScriptCommand::GetObjectProperty), "COMMAND_HASDEATHEFFECT");
    Register(0xee, HandlerAddress(&ScriptCommand::GetCreatureManaOrStamina), "COMMAND_GETCREATURESTAMINA");
    Register(0xef, HandlerAddress(&ScriptCommand::SetCreatureManaOrStamina), "COMMAND_SETCREATURESTAMINA");
    Register(0xf0, HandlerAddress(&ScriptCommand::GetCreatureMaxManaOrStamina), "COMMAND_GETCREATUREMAXSTAMINA");
    Register(0xf1, HandlerAddress(&ScriptCommand::SetCreatureMaxManaOrStamina), "COMMAND_SETCREATUREMAXSTAMINA");
    Register(0xf2, HandlerAddress(&ScriptCommand::GetCreatureManaOrStamina), "COMMAND_GETCREATUREMANA");
    Register(0xf3, HandlerAddress(&ScriptCommand::SetCreatureManaOrStamina), "COMMAND_SETCREATUREMANA");
    Register(0xf4, HandlerAddress(&ScriptCommand::GetCreatureMaxManaOrStamina), "COMMAND_GETCREATUREMAXMANA");
    Register(0xf5, HandlerAddress(&ScriptCommand::SetCreatureMaxManaOrStamina), "COMMAND_SETCREATUREMAXMANA");
    Register(0xf8, HandlerAddress(&ScriptCommand::GETCREATUREATTRIBUTE), "COMMAND_GETCREATUREATTRIBUTE");
    Register(0x2e2, HandlerAddress(&ScriptCommand::GETCREATUREPROPERTY), "COMMAND_GETCREATUREPROPERTY");
    Register(0x2e3, HandlerAddress(&ScriptCommand::GETCREATUREPROPERTYTYPE), "COMMAND_GETCREATUREPROPERTYTYPE");
    Register(0x2e4, HandlerAddress(&ScriptCommand::SETCREATUREPROPERTY), "COMMAND_SETCREATUREPROPERTY");
    Register(0x2e5, HandlerAddress(&ScriptCommand::UPDATECREATUREPROPERTY), "COMMAND_UPDATECREATUREPROPERTY");
    Register(0xf9, (void *)0, "COMMAND_HASSPELL");
    Register(0xfa, (void *)0, "COMMAND_ADDSPELL");
    Register(0xfb, (void *)0, "COMMAND_REMOVESPELL");
    Register(0xfc, HandlerAddress(&ScriptCommand::HasAddOrRemoveAbility), "COMMAND_GETHASABILITY");
    Register(0x262, HandlerAddress(&ScriptCommand::ISABILITYAVAILABLE), "COMMAND_ISABILITYAVAILABLE");
    Register(0xfd, HandlerAddress(&ScriptCommand::HasAddOrRemoveAbility), "COMMAND_ADDABILITY");
    Register(0xfe, HandlerAddress(&ScriptCommand::HasAddOrRemoveAbility), "COMMAND_REMOVEABILITY");
    Register(0x267, HandlerAddress(&ScriptCommand::GetObjectProperty), "COMMAND_GETABILITYCOUNT");
    Register(0x35b, HandlerAddress(&ScriptCommand::GETABILITYLIST), "COMMAND_GETABILITYLIST");
    Register(0xff, (void *)0, "COMMAND_GETCREATURESKILLRANK");
    Register(0x100, (void *)0, "COMMAND_SETCREATURESKILLRANK");
    Register(0x101, (void *)0, "COMMAND_SETCREATUREXP");
    Register(0x102, (void *)0, "COMMAND_GETCREATUREXP");
    Register(0x103, (void *)0, "COMMAND_ADDCREATUREXP");
    Register(0x104, (void *)0, "COMMAND_REMOVECREATUREXP");
    Register(0x105, (void *)0, "COMMAND_GETCREATUREALIGNMENT");
    Register(0x106, (void *)0, "COMMAND_SETCREATUREALIGNMENT");
    Register(0xb7, HandlerAddress(&ScriptCommand::GETCREATURERANK), "COMMAND_GETCREATURERANK");
    Register(0x2fe, HandlerAddress(&ScriptCommand::SETCREATURERANK), "COMMAND_SETCREATURERANK");
    Register(0xb8, HandlerAddress(&ScriptCommand::GETCANDIEPERMANENTLY), "COMMAND_GETCANDIEPERMANENTLY");
    Register(0x2fb, HandlerAddress(&ScriptCommand::GETCOMBATANTTYPE), "COMMAND_GETCOMBATANTTYPE");
    Register(0x13b, HandlerAddress(&ScriptCommand::GETCREATURETREASURECATEGORY), "COMMAND_GETCREATURETREASURECATEGORY");
    Register(0x145, HandlerAddress(&ScriptCommand::SETCLASSRANK), "COMMAND_SETCLASSRANK");
    Register(0x26f, HandlerAddress(&ScriptCommand::GETCLASSRANK), "COMMAND_GETCLASSRANK");
    Register(0x16c, HandlerAddress(&ScriptCommand::SHOWASALLYONMAP), "COMMAND_SHOWASALLYONMAP");
    Register(0x27d, HandlerAddress(&ScriptCommand::BACKGROUNDDEFAULTSINDEX), "COMMAND_BACKGROUNDDEFAULTSINDEX");
    Register(0x107, HandlerAddress(&ScriptCommand::GETCREATUREGENDER), "COMMAND_GETCREATUREGENDER");
    Register(0x108, HandlerAddress(&ScriptCommand::SETCREATUREGENDER), "COMMAND_SETCREATUREGENDER");
    Register(0x109, (void *)0, "COMMAND_GETCREATURESIZE");
    Register(0x10a, (void *)0, "COMMAND_SETCREATURESIZE");
    Register(0x10b, (void *)0, "COMMAND_GETCREATURESPEED");
    Register(0x10c, (void *)0, "COMMAND_SETCREATURESPEED");
    Register(0x10d, HandlerAddress(&ScriptCommand::GETCREATURERACIALTYPE), "COMMAND_GETCREATURERACIALTYPE");
    Register(0x10e, HandlerAddress(&ScriptCommand::SETCREATURERACIALTYPE), "COMMAND_SETCREATURERACIALTYPE");
    Register(0x10f, (void *)0, "COMMAND_GETCREATUREAGE");
    Register(0x110, (void *)0, "COMMAND_SETCREATUREAGE");
    Register(0x112, (void *)0, "COMMAND_SETCREATUREAPPEARANCE");
    Register(0x113, HandlerAddress(&ScriptCommand::GETNAME), "COMMAND_GETNAME");
    Register(0x114, HandlerAddress(&ScriptCommand::SETNAME), "COMMAND_SETNAME");
    Register(0x133, HandlerAddress(&ScriptCommand::SETLOCNAME), "COMMAND_SETLOCNAME");
    Register(0x115, (void *)0, "COMMAND_GETRANDOMNAME");
    Register(0x2cf, HandlerAddress(&ScriptCommand::GETCREATUREGORELEVEL), "COMMAND_GETCREATUREGORELEVEL");
    Register(0x2d0, HandlerAddress(&ScriptCommand::SETCREATUREGORELEVEL), "COMMAND_SETCREATUREGORELEVEL");
    Register(0x96, HandlerAddress(&ScriptCommand::GETAPPEARANCETYPE), "COMMAND_GETAPPEARANCETYPE");
    Register(0xb2, HandlerAddress(&ScriptCommand::SETAPPEARANCETYPE), "COMMAND_SETAPPEARANCETYPE");
    Register(0xab, HandlerAddress(&ScriptCommand::GETITEMHERALDRY), "COMMAND_GETITEMHERALDRY");
    Register(0xac, HandlerAddress(&ScriptCommand::SETITEMHERALDRY), "COMMAND_SETITEMHERALDRY");
    Register(0x283, HandlerAddress(&ScriptCommand::SetObjectProperty), "COMMAND_SETCREATUREISGHOST");
    Register(0x282, HandlerAddress(&ScriptCommand::SetObjectProperty), "COMMAND_SETCREATUREISSTATUE");
    Register(0x2be, HandlerAddress(&ScriptCommand::SETCREATURES_TIME_BEFORE_DECAY),
             "COMMAND_SETCREATURES_TIME_BEFORE_DECAY");
    Register(0x2ba, HandlerAddress(&ScriptCommand::SetObjectProperty), "COMMAND_SETBODYBAG_DECAY_DELAY");
    Register(0x116, (void *)0, "COMMAND_GETAREAPROPERTIES");
    Register(0x289, (void *)0, "COMMAND_SETAREAPROPERTIES");
    Register(0x2c3, HandlerAddress(&ScriptCommand::GetObjectsInAreaOrAOE), "COMMAND_GETOBJECTSINAREA");
    Register(0x2e9, HandlerAddress(&ScriptCommand::DOAREATRANSITION), "COMMAND_DOAREATRANSITION");
    Register(0x165, HandlerAddress(&ScriptCommand::LINKAREAMINIMAPS), "COMMAND_LINKAREAMINIMAPS");
    Register(0x35a, HandlerAddress(&ScriptCommand::SETSHAREDCHARAREANAME), "COMMAND_SETSHAREDCHARAREANAME");
    Register(0x118, (void *)0, "COMMAND_GETAREAOFEFFECTCREATOR");
    Register(0x1bd, HandlerAddress(&ScriptCommand::GETCLUSTERCENTER), "COMMAND_GETCLUSTERCENTER");
    Register(0x14e, HandlerAddress(&ScriptCommand::GetObjectProperty), "COMMAND_GETAOEFLAGS");
    Register(0x14f, HandlerAddress(&ScriptCommand::SetObjectProperty), "COMMAND_SETAOEFLAGS");
    Register(0x150, HandlerAddress(&ScriptCommand::IsPerceivingOrInAOE), "COMMAND_ISINAOE");
    Register(0x151, HandlerAddress(&ScriptCommand::GetObjectsInAreaOrAOE), "COMMAND_GETCREATURESINAOE");
    Register(0x185, HandlerAddress(&ScriptCommand::GETABILITIESDUETOAOES), "COMMAND_GETABILITIESDUETOAOES");
    Register(0x34d, HandlerAddress(&ScriptCommand::SETINDIVIDUALIMPACTAOEEVENT), "COMMAND_SETINDIVIDUALIMPACTAOEEVENT");
    Register(0x119, (void *)0, "COMMAND_GETOPENSTATE");
    Register(0x11a, (void *)0, "COMMAND_ISUSEABLE");
    Register(0x11b, (void *)0, "COMMAND_SETUSEABLE");
    Register(0x11c, (void *)0, "COMMAND_ISCONTAINER");
    Register(0x11d, (void *)0, "COMMAND_SETCONTAINER");
    Register(0x11e, HandlerAddress(&ScriptCommand::GETPLACEABLESTATE), "COMMAND_GETPLACEABLESTATE");
    Register(0x11f, HandlerAddress(&ScriptCommand::SETPLACEABLESTATE), "COMMAND_SETPLACEABLESTATE");
    Register(0x120, (void *)0, "COMMAND_GETTRANSITIONTARGET");
    Register(0x121, (void *)0, "COMMAND_SETTRANSITIONTARGET");
    Register(0x122, (void *)0, "COMMAND_ISDOORCOMMANDPOSSIBLE");
    Register(0x97, HandlerAddress(&ScriptCommand::SETPLACEABLEACTIONRESULT), "COMMAND_SETPLACEABLEACTIONRESULT");
    Register(0x98, HandlerAddress(&ScriptCommand::GETPLACEABLEACTION), "COMMAND_GETPLACEABLEACTION");
    Register(0x99, HandlerAddress(&ScriptCommand::GETPLACEABLEBASETYPE), "COMMAND_GETPLACEABLEBASETYPE");
    Register(0x9a, HandlerAddress(&ScriptCommand::GETPLACEABLEAUTOREMOVEKEY), "COMMAND_GETPLACEABLEAUTOREMOVEKEY");
    Register(0x9b, HandlerAddress(&ScriptCommand::GETPLACEABLEKEYREQUIRED), "COMMAND_GETPLACEABLEKEYREQUIRED");
    Register(0x9c, HandlerAddress(&ScriptCommand::GETPLACEABLEKEYTAG), "COMMAND_GETPLACEABLEKEYTAG");
    Register(0x9d, HandlerAddress(&ScriptCommand::GETPLACEABLEPICKLOCKLEVEL), "COMMAND_GETPLACEABLEPICKLOCKLEVEL");
    Register(0x332, HandlerAddress(&ScriptCommand::GETPLACEABLETREASURERANK), "COMMAND_GETPLACEABLETREASURERANK");
    Register(0x331, HandlerAddress(&ScriptCommand::GETPLACEABLETREASURECATEGORY),
             "COMMAND_GETPLACEABLETREASURECATEGORY");
    Register(0x164, HandlerAddress(&ScriptCommand::GETPLACEABLEPOPUPTEXT), "COMMAND_GETPLACEABLEPOPUPTEXT");
    Register(0x33b, HandlerAddress(&ScriptCommand::GETCREATUREBODYBAG), "COMMAND_GETCREATUREBODYBAG");
    Register(0x123, HandlerAddress(&ScriptCommand::GETITEMVALUE), "COMMAND_GETITEMVALUE");
    Register(0x124, (void *)0, "COMMAND_GETITEMTYPE");
    Register(0x125, (void *)0, "COMMAND_GETITEMDEFENSEVALUE");
    Register(0x126, (void *)0, "COMMAND_ISWEAPONRANGED");
    Register(0x127, HandlerAddress(&ScriptCommand::GetObjectProperty), "COMMAND_ISITEMDROPPABLE");
    Register(0x128, HandlerAddress(&ScriptCommand::SetObjectProperty), "COMMAND_SETITEMDROPPABLE");
    Register(0x129, (void *)0, "COMMAND_ISITEMSTOLEN");
    Register(0x12a, (void *)0, "COMMAND_SETITEMSTOLEN");
    Register(299, HandlerAddress(&ScriptCommand::GetItemStackSizes), "COMMAND_GETMAXITEMSTACKSIZE");
    Register(0x28a, (void *)0, "COMMAND_SETMAXITEMSTACKSIZE");
    Register(300, HandlerAddress(&ScriptCommand::GetItemStackSizes), "COMMAND_GETITEMSTACKSIZE");
    Register(0x12d, HandlerAddress(&ScriptCommand::SETITEMSTACKSIZE), "COMMAND_SETITEMSTACKSIZE");
    Register(0x12e, (void *)0, "COMMAND_HASITEMPROPERTY");
    Register(0x86, HandlerAddress(&ScriptCommand::GETITEMATTACKRATING), "COMMAND_GETITEMATTACKRATING");
    Register(0x87, HandlerAddress(&ScriptCommand::GETBASEITEMTYPE), "COMMAND_GETBASEITEMTYPE");
    Register(0x88, HandlerAddress(&ScriptCommand::GETITEMMATERIALTYPE), "COMMAND_GETITEMMATERIALTYPE");
    Register(0x89, HandlerAddress(&ScriptCommand::SETITEMMATERIALTYPE), "COMMAND_SETITEMMATERIALTYPE");
    Register(0x171, HandlerAddress(&ScriptCommand::GETITEMMATERIALPROGRESSION), "COMMAND_GETITEMMATERIALPROGRESSION");
    Register(0xb4, HandlerAddress(&ScriptCommand::GETITEMSININVENTORY), "COMMAND_GETITEMSININVENTORY");
    Register(0xbe, HandlerAddress(&ScriptCommand::GetObjectProperty), "COMMAND_GETITEMABILITYID");
    Register(0xbf, HandlerAddress(&ScriptCommand::SETITEMABILITYID), "COMMAND_SETITEMABILITYID");
    Register(0x131, HandlerAddress(&ScriptCommand::GETITEMSTAT), "COMMAND_GETITEMSTAT");
    Register(0x32c, HandlerAddress(&ScriptCommand::CANUSEITEM), "COMMAND_CANUSEITEM");
    Register(0x32d, HandlerAddress(&ScriptCommand::SetObjectProperty), "COMMAND_SETCRREATURECANUSEITEM");
    Register(0x285, HandlerAddress(&ScriptCommand::SetObjectProperty), "COMMAND_SETITEMDAMAGED");
    Register(0x286, HandlerAddress(&ScriptCommand::GetObjectProperty), "COMMAND_GETITEMDAMAGED");
    Register(0x281, HandlerAddress(&ScriptCommand::GetObjectProperty), "COMMAND_ISITEMSTEALABLE");
    Register(0x170, HandlerAddress(&ScriptCommand::GetObjectProperty), "COMMAND_GETITEMUNIQUE");
    Register(0x335, HandlerAddress(&ScriptCommand::GETITEMSUBITEMS), "COMMAND_GETITEMSUBITEMS");
    Register(0x336, HandlerAddress(&ScriptCommand::ADDITEMSUBITEM), "COMMAND_ADDITEMSUBITEM");
    Register(0x337, HandlerAddress(&ScriptCommand::REMOVEITEMSUBITEM), "COMMAND_REMOVEITEMSUBITEM");
    Register(0x154, HandlerAddress(&ScriptCommand::LOADITEMSFROMTEMPLATE), "COMMAND_LOADITEMSFROMTEMPLATE");
    Register(0x166, HandlerAddress(&ScriptCommand::GETITEMEQUIPSLOT), "COMMAND_GETITEMEQUIPSLOT");
    Register(0x177, HandlerAddress(&ScriptCommand::SETITEMIRREMOVABLE), "COMMAND_SETITEMIRREMOVABLE");
    Register(0x178, HandlerAddress(&ScriptCommand::ISITEMIRREMOVABLE), "COMMAND_ISITEMIRREMOVABLE");
    Register(0x179, HandlerAddress(&ScriptCommand::SETITEMINDESTRUCTIBLE), "COMMAND_SETITEMINDESTRUCTIBLE");
    Register(0x17a, HandlerAddress(&ScriptCommand::ISITEMINDESTRUCTIBLE), "COMMAND_ISITEMINDESTRUCTIBLE");
    Register(0x12f, HandlerAddress(&ScriptCommand::ADDITEMPROPERTY), "COMMAND_ADDITEMPROPERTY");
    Register(0x130, HandlerAddress(&ScriptCommand::REMOVEITEMPROPERTY), "COMMAND_REMOVEITEMPROPERTY");
    Register(0x13c, HandlerAddress(&ScriptCommand::GETITEMPROPERTIES), "COMMAND_GETITEMPROPERTIES");
    Register(0x310, HandlerAddress(&ScriptCommand::GETITEMPROPERTYPOWER), "COMMAND_GETITEMPROPERTYPOWER");
    Register(0x18b, HandlerAddress(&ScriptCommand::GETPARTYPOOLLIST), "COMMAND_GETPARTYPOOLLIST");
    Register(0x18c, HandlerAddress(&ScriptCommand::ADDTOPARTY), "COMMAND_ADDTOPARTY");
    Register(0x18d, HandlerAddress(&ScriptCommand::REMOVEFROMPARTY), "COMMAND_REMOVEFROMPARTY");
    Register(0x18e, HandlerAddress(&ScriptCommand::GETPARTYSIZE), "COMMAND_GETPARTYSIZE");
    Register(0x1f8, HandlerAddress(&ScriptCommand::GETPARTYLIST), "COMMAND_GETPARTYLIST");
    Register(399, HandlerAddress(&ScriptCommand::GETFOLLOWERSTATE), "COMMAND_GETFOLLOWERSTATE");
    Register(0x2c2, HandlerAddress(&ScriptCommand::SETFOLLOWERSTATE), "COMMAND_SETFOLLOWERSTATE");
    Register(400, HandlerAddress(&ScriptCommand::GETFOLLOWERSUBSTATE), "COMMAND_GETFOLLOWERSUBSTATE");
    Register(0x90, HandlerAddress(&ScriptCommand::SETFOLLOWERSUBSTATE), "COMMAND_SETFOLLOWERSUBSTATE");
    Register(0x92, HandlerAddress(&ScriptCommand::ISFOLLOWERLOCKED), "COMMAND_ISFOLLOWERLOCKED");
    Register(0x93, HandlerAddress(&ScriptCommand::SETFOLLOWERLOCKED), "COMMAND_SETFOLLOWERLOCKED");
    Register(0x300, HandlerAddress(&ScriptCommand::GETFOLLOWPARTYLEADER), "COMMAND_GETFOLLOWPARTYLEADER");
    Register(0x301, HandlerAddress(&ScriptCommand::SETFOLLOWPARTYLEADER), "COMMAND_SETFOLLOWPARTYLEADER");
    Register(0x81, HandlerAddress(&ScriptCommand::ISFOLLOWER), "COMMAND_ISFOLLOWER");
    Register(0x2ca, HandlerAddress(&ScriptCommand::ISCONTROLLED), "COMMAND_ISCONTROLLED");
    Register(0x303, HandlerAddress(&ScriptCommand::SHOWDEATHSCREEN), "COMMAND_SHOWDEATHSCREEN");
    Register(0x141, HandlerAddress(&ScriptCommand::SETDEATHHINT), "COMMAND_SETDEATHHINT");
    Register(0x142, HandlerAddress(&ScriptCommand::SETLOADHINT), "COMMAND_SETLOADHINT");
    Register(0x169, HandlerAddress(&ScriptCommand::IgnoreString), "COMMAND_SETLOADIMAGE");
    Register(0x32e, HandlerAddress(&ScriptCommand::SETCONTROLLABLE), "COMMAND_SETCONTROLLABLE");
    Register(0x32f, HandlerAddress(&ScriptCommand::SETPRIMARYCONTROLLED), "COMMAND_SETPRIMARYCONTROLLED");
    Register(0x144, HandlerAddress(&ScriptCommand::ADJUSTFOLLOWERAPPROVAL), "COMMAND_ADJUSTFOLLOWERAPPROVAL");
    Register(0x26e, HandlerAddress(&ScriptCommand::GETFOLLOWERAPPROVAL), "COMMAND_GETFOLLOWERAPPROVAL");
    Register(0x17e, HandlerAddress(&ScriptCommand::SETFOLLOWERAPPROVALENABLED), "COMMAND_SETFOLLOWERAPPROVALENABLED");
    Register(0x33d, HandlerAddress(&ScriptCommand::SETFOLLOWERAPPROVALDESCRIPTION),
             "COMMAND_SETFOLLOWERAPPROVALDESCRIPTION");
    Register(0x270, HandlerAddress(&ScriptCommand::GETPARTYLEADER), "COMMAND_GETPARTYLEADER");
    Register(0x271, HandlerAddress(&ScriptCommand::SETPARTYLEADER), "COMMAND_SETPARTYLEADER");
    Register(0x15f, HandlerAddress(&ScriptCommand::ADDNONPARTYFOLLOWER), "COMMAND_ADDNONPARTYFOLLOWER");
    Register(0x160, HandlerAddress(&ScriptCommand::REMOVENONPARTYFOLLOWER), "COMMAND_REMOVENONPARTYFOLLOWER");
    Register(0x2d8, HandlerAddress(&ScriptCommand::GETFOLLOWERWOULDBELOCATION), "COMMAND_GETFOLLOWERWOULDBELOCATION");
    Register(0x351, HandlerAddress(&ScriptCommand::SETCAMERAZOOM), "COMMAND_SETCAMERAZOOM");
    Register(0x13d, HandlerAddress(&ScriptCommand::GETPACKAGE), "COMMAND_GETPACKAGE");
    Register(0x13e, HandlerAddress(&ScriptCommand::GETPACKAGEAI), "COMMAND_GETPACKAGEAI");
    Register(0x313, HandlerAddress(&ScriptCommand::ISPARTYAIENABLED), "COMMAND_ISPARTYAIENABLED");
    Register(0x304, HandlerAddress(&ScriptCommand::GETNUMTACTICS), "COMMAND_GETNUMTACTICS");
    Register(0x305, HandlerAddress(&ScriptCommand::SETNUMTACTICS), "COMMAND_SETNUMTACTICS");
    Register(0x306, HandlerAddress(&ScriptCommand::ISTACTICENABLED), "COMMAND_ISTACTICENABLED");
    Register(0x307, HandlerAddress(&ScriptCommand::GETTACTICTARGETTYPE), "COMMAND_GETTACTICTARGETTYPE");
    Register(0x174, HandlerAddress(&ScriptCommand::GETTACTICTARGETOBJECT), "COMMAND_GETTACTICTARGETOBJECT");
    Register(0x308, HandlerAddress(&ScriptCommand::GETTACTICCONDITION), "COMMAND_GETTACTICCONDITION");
    Register(0x175, HandlerAddress(&ScriptCommand::GETTACTICCONDITIONOBJECT), "COMMAND_GETTACTICCONDITIONOBJECT");
    Register(0x309, HandlerAddress(&ScriptCommand::GETTACTICCOMMAND), "COMMAND_GETTACTICCOMMAND");
    Register(0x30a, HandlerAddress(&ScriptCommand::GETTACTICCOMMANDPARAM), "COMMAND_GETTACTICCOMMANDPARAM");
    Register(0x176, HandlerAddress(&ScriptCommand::GETTACTICCOMMANDITEM), "COMMAND_GETTACTICCOMMANDITEM");
    Register(0x13f, HandlerAddress(&ScriptCommand::SETTACTICENTRY), "COMMAND_SETTACTICENTRY");
    Register(0x16d, HandlerAddress(&ScriptCommand::GETTACTICPRESETID), "COMMAND_GETTACTICPRESETID");
    Register(0x16e, HandlerAddress(&ScriptCommand::SETTACTICPRESETID), "COMMAND_SETTACTICPRESETID");
    Register(0x16f, HandlerAddress(&ScriptCommand::ADDTACTICPRESETID), "COMMAND_ADDTACTICPRESETID");
    Register(0x191, HandlerAddress(&ScriptCommand::GETITEMINEQUIPSLOT), "COMMAND_GETITEMINEQUIPSLOT");
    Register(0x192, (void *)0, "COMMAND_ADDITEMTOINVENTORY");
    Register(0x193, HandlerAddress(&ScriptCommand::REMOVEITEMFROMINVENTORY), "COMMAND_REMOVEITEMFROMINVENTORY");
    Register(0x17b, HandlerAddress(&ScriptCommand::REMOVEITEMSBYTAG), "COMMAND_REMOVEITEMSBYTAG");
    Register(0x17c, HandlerAddress(&ScriptCommand::COUNTITEMSBYTAG), "COMMAND_COUNTITEMSBYTAG");
    Register(0x196, HandlerAddress(&ScriptCommand::ADDGOLD), "COMMAND_ADDGOLD");
    Register(0x197, (void *)0, "COMMAND_REMOVEGOLD");
    Register(0x198, HandlerAddress(&ScriptCommand::GETGOLD), "COMMAND_GETGOLD");
    Register(0x199, HandlerAddress(&ScriptCommand::SETGOLD), "COMMAND_SETGOLD");
    Register(0x19a, HandlerAddress(&ScriptCommand::OPENINVENTORY), "COMMAND_OPENINVENTORY");
    Register(0x2a3, HandlerAddress(&ScriptCommand::GETITEMPOSSESSEDBY), "COMMAND_GETITEMPOSSESSEDBY");
    Register(0x111, HandlerAddress(&ScriptCommand::SWITCHWEAPONSET), "COMMAND_SWITCHWEAPONSET");
    Register(0xa7, HandlerAddress(&ScriptCommand::GETACTIVEWEAPONSET), "COMMAND_GETACTIVEWEAPONSET");
    Register(0x188, HandlerAddress(&ScriptCommand::EquipOrUnequipItem), "COMMAND_EQUIPITEM");
    Register(0x189, HandlerAddress(&ScriptCommand::EquipOrUnequipItem), "COMMAND_UNEQUIPITEM");
    Register(0xa0, HandlerAddress(&ScriptCommand::GetObjectProperty), "COMMAND_GETWEAPONSUNSHEATHEDSTATUS");
    Register(0x187, HandlerAddress(&ScriptCommand::SETCANCHANGEEQUIPMENT), "COMMAND_SETCANCHANGEEQUIPMENT");
    Register(0x194, HandlerAddress(&ScriptCommand::GETMAXINVENTORYSIZE), "COMMAND_GETMAXINVENTORYSIZE");
    Register(0x195, HandlerAddress(&ScriptCommand::SETMAXINVENTORYSIZE), "COMMAND_SETMAXINVENTORYSIZE");
    Register(0x159, HandlerAddress(&ScriptCommand::STOREPARTYINVENTORY), "COMMAND_STOREPARTYINVENTORY");
    Register(0x15a, HandlerAddress(&ScriptCommand::STOREFOLLOWERINVENTORY), "COMMAND_STOREFOLLOWERINVENTORY");
    Register(0x15b, HandlerAddress(&ScriptCommand::RESTOREPARTYINVENTORY), "COMMAND_RESTOREPARTYINVENTORY");
    Register(0x15c, HandlerAddress(&ScriptCommand::RESTOREFOLLOWERINVENTORY), "COMMAND_RESTOREFOLLOWERINVENTORY");
    Register(0x15d, HandlerAddress(&ScriptCommand::MOVEITEM), "COMMAND_MOVEITEM");
    Register(0x15e, HandlerAddress(&ScriptCommand::MOVEALLITEMS), "COMMAND_MOVEALLITEMS");
    Register(0x19b, HandlerAddress(&ScriptCommand::GetObjectProperty), "COMMAND_GETTRAPDETECTIONDIFFICULTY");
    Register(0x19c, (void *)0, "COMMAND_SETTRAPDETECTIONDIFFICULTY");
    Register(0x19d, HandlerAddress(&ScriptCommand::GetObjectProperty), "COMMAND_GETTRAPDISARMDIFFICULTY");
    Register(0x19e, (void *)0, "COMMAND_SETTRAPDISARMDIFFICULTY");
    Register(0x19f, (void *)0, "COMMAND_ISTRAPDETECTED");
    Register(0x1a0, HandlerAddress(&ScriptCommand::SETTRAPDETECTED), "COMMAND_SETTRAPDETECTED");
    Register(0x1a1, (void *)0, "COMMAND_ISTRAPDISARMED");
    Register(0x1a2, (void *)0, "COMMAND_SETTRAPDISARMED");
    Register(0x1a3, (void *)0, "COMMAND_ISTRAPPED");
    Register(0x1a4, (void *)0, "COMMAND_SETTRAPPED");
    Register(0x1a5, (void *)0, "COMMAND_ISLOCKED");
    Register(0x1a6, (void *)0, "COMMAND_SETLOCKED");
    Register(0x1a7, (void *)0, "COMMAND_GETUNLOCKDIFFICULTY");
    Register(0x1a8, (void *)0, "COMMAND_SETUNLOCKDIFFICULTY");
    Register(0x1a9, (void *)0, "COMMAND_ISKEYREQUIRED");
    Register(0x1aa, (void *)0, "COMMAND_SETKEYREQUIRED");
    Register(0x1ab, (void *)0, "COMMAND_ISREMOVEKEYAFTERUSE");
    Register(0x1ac, (void *)0, "COMMAND_SETREMOVEKEYAFTERUSE");
    Register(0x1ad, (void *)0, "COMMAND_GETUNLOCKKEYTAG");
    Register(0x1ae, (void *)0, "COMMAND_SETUNLOCKKEYTAG");
    Register(0x1af, (void *)0, "COMMAND_GETTRAPCREATOR");
    Register(0x1b0, (void *)0, "COMMAND_SETTRAPCREATOR");
    Register(0x1b1, HandlerAddress(&ScriptCommand::GetNearestObjects), "COMMAND_GETNEARESTOBJECT");
    Register(0x1b2, HandlerAddress(&ScriptCommand::GetNearestObjects), "COMMAND_GETNEARESTOBJECTTOLOCATION");
    Register(0x1b3, HandlerAddress(&ScriptCommand::GetNearestObjects), "COMMAND_GETNEARESTOBJECTBYTAG");
    Register(0x1b4, HandlerAddress(&ScriptCommand::GetNearestObjects), "COMMAND_GETNEARESTOBJECTBYGROUP");
    Register(0x7f, HandlerAddress(&ScriptCommand::GetNearestObjects), "COMMAND_GETNEARESTOBJECTBYHOSTILITY");
    Register(0x168, HandlerAddress(&ScriptCommand::GETSINGLENEARESTOBJECTBYTAG), "COMMAND_GETSINGLENEARESTOBJECTBYTAG");
    Register(0xa4, HandlerAddress(&ScriptCommand::GetObjectProperty), "COMMAND_ISPERCEIVINGHOSTILE");
    Register(0xa5, HandlerAddress(&ScriptCommand::GetObjectProperty), "COMMAND_ISPARTYPERCEIVINGHOSTILE");
    Register(0xa6, HandlerAddress(&ScriptCommand::TRIGGERPERCEPTION), "COMMAND_TRIGGERPERCEPTION");
    Register(0xa9, HandlerAddress(&ScriptCommand::GETPERCEIVEDCREATURELIST), "COMMAND_GETPERCEIVEDCREATURELIST");
    Register(0xaa, HandlerAddress(&ScriptCommand::IsPerceivingOrInAOE), "COMMAND_ISPERCEIVING");
    Register(0x1be, HandlerAddress(&ScriptCommand::CLEARPERCEPTIONLIST), "COMMAND_CLEARPERCEPTIONLIST");
    Register(0x1b5, (void *)0, "COMMAND_SPEAKONELINERCONVERSATION");
    Register(0x1b6, HandlerAddress(&ScriptCommand::GETPCSPEAKER), "COMMAND_GETPCSPEAKER");
    Register(0x1b7, (void *)0, "COMMAND_GETLASTSPEAKER");
    Register(0x1b8, HandlerAddress(&ScriptCommand::BEGINCONVERSATION), "COMMAND_BEGINCONVERSATION");
    Register(0x1b9, (void *)0, "COMMAND_SETCUSTOMTOKEN");
    Register(0x1ba, (void *)0, "COMMAND_INCONVERSATION");
    Register(0x1bb, HandlerAddress(&ScriptCommand::GETCONVERSATIONENTRYPARAMETER),
             "COMMAND_GETCONVERSATIONENTRYPARAMETER");
    Register(0x1bc, HandlerAddress(&ScriptCommand::HASCONVERSATION), "COMMAND_HASCONVERSATION");
    Register(0x158, HandlerAddress(&ScriptCommand::DIALOGISAMBIENT), "COMMAND_DIALOGISAMBIENT");
    Register(0x278, HandlerAddress(&ScriptCommand::BEGINSLIDESHOW), "COMMAND_BEGINSLIDESHOW");
    Register(0x272, HandlerAddress(&ScriptCommand::CLEARAMBIENTDIALOGS), "COMMAND_CLEARAMBIENTDIALOGS");
    Register(0x1bf, HandlerAddress(&ScriptCommand::OPENSTORE), "COMMAND_OPENSTORE");
    Register(0x1c0, HandlerAddress(&ScriptCommand::STOREGETMONEY_STORESETMONEY), "COMMAND_STOREGETMONEY");
    Register(0x1c1, HandlerAddress(&ScriptCommand::STOREGETMONEY_STORESETMONEY), "COMMAND_STORESETMONEY");
    Register(0x1c2, HandlerAddress(&ScriptCommand::STOREGETMAXBUYPRICE), "COMMAND_STOREGETMAXBUYPRICE");
    Register(0x1c3, HandlerAddress(&ScriptCommand::STORESETMAXBUYPRICE), "COMMAND_STORESETMAXBUYPRICE");
    Register(0x1c4, HandlerAddress(&ScriptCommand::STOREGETMARKUP_STOREGETMARKDOWN), "COMMAND_STOREGETMARKUP");
    Register(0x1c5, HandlerAddress(&ScriptCommand::STORESETMARKUP), "COMMAND_STORESETMARKUP");
    Register(0x139, HandlerAddress(&ScriptCommand::STOREGETMARKUP_STOREGETMARKDOWN), "COMMAND_STOREGETMARKDOWN");
    Register(0x13a, HandlerAddress(&ScriptCommand::STORESETMARKDOWN), "COMMAND_STORESETMARKDOWN");
    Register(0x27c, HandlerAddress(&ScriptCommand::OPENITEMUPGRADEGUI), "COMMAND_OPENITEMUPGRADEGUI");
    Register(0x1c6, HandlerAddress(&ScriptCommand::LOCATION), "COMMAND_LOCATION");
    Register(0x1c7, HandlerAddress(&ScriptCommand::ISLOCATIONVALID), "COMMAND_ISLOCATIONVALID");
    Register(0x1c8, HandlerAddress(&ScriptCommand::ISLOCATIONSAFE), "COMMAND_ISLOCATIONSAFE");
    Register(0x293, HandlerAddress(&ScriptCommand::GETSAFELOCATION), "COMMAND_GETSAFELOCATION");
    Register(0x1c9, HandlerAddress(&ScriptCommand::GETLOCATION), "COMMAND_GETLOCATION");
    Register(0x1ca, HandlerAddress(&ScriptCommand::SETLOCATION), "COMMAND_SETLOCATION");
    Register(0x1cb, HandlerAddress(&ScriptCommand::GETPOSITIONFROMLOCATION), "COMMAND_GETPOSITIONFROMLOCATION");
    Register(0x1cc, HandlerAddress(&ScriptCommand::SETLOCATIONPOSITION), "COMMAND_SETLOCATIONPOSITION");
    Register(0x1cd, HandlerAddress(&ScriptCommand::GETAREAFROMLOCATION), "COMMAND_GETAREAFROMLOCATION");
    Register(0x1ce, HandlerAddress(&ScriptCommand::SETLOCATIONAREA), "COMMAND_SETLOCATIONAREA");
    Register(0x1cf, HandlerAddress(&ScriptCommand::GETFACINGFROMLOCATION), "COMMAND_GETFACINGFROMLOCATION");
    Register(0x292, HandlerAddress(&ScriptCommand::SETLOCATIONFACING), "COMMAND_SETLOCATIONFACING");
    Register(0x1d0, HandlerAddress(&ScriptCommand::GETORIENTATIONFROMLOCATION), "COMMAND_GETORIENTATIONFROMLOCATION");
    Register(0x1d1, HandlerAddress(&ScriptCommand::SETLOCATIONORIENTATION), "COMMAND_SETLOCATIONORIENTATION");
    Register(0x1d2, HandlerAddress(&ScriptCommand::GETGROUPHOSTILITY), "COMMAND_GETGROUPHOSTILITY");
    Register(0x1d3, HandlerAddress(&ScriptCommand::SETGROUPHOSTILITY), "COMMAND_SETGROUPHOSTILITY");
    Register(0x1d4, HandlerAddress(&ScriptCommand::ISHOSTILE), "COMMAND_ISHOSTILE");
    Register(0x1d5, HandlerAddress(&ScriptCommand::GETGROUPID), "COMMAND_GETGROUPID");
    Register(0x1d6, HandlerAddress(&ScriptCommand::SETGROUPID), "COMMAND_SETGROUPID");
    Register(0x1d7, HandlerAddress(&ScriptCommand::SETREACTIONOVERRIDE), "COMMAND_SETREACTIONOVERRIDE");
    Register(0x29d, HandlerAddress(&ScriptCommand::RESETREACTION), "COMMAND_RESETREACTION");
    Register(0x326, HandlerAddress(&ScriptCommand::SETTEAMID), "COMMAND_SETTEAMID");
    Register(0x327, HandlerAddress(&ScriptCommand::GETTEAMID), "COMMAND_GETTEAMID");
    Register(0x328, HandlerAddress(&ScriptCommand::GETTEAM), "COMMAND_GETTEAM");
    Register(0x1d8, (void *)0, "COMMAND_SENDMESSAGETOPLAYER");
    Register(0x1d9, (void *)0, "COMMAND_SENDMESSAGETOPLAYERBYSTRREF");
    Register(0x1da, (void *)0, "COMMAND_SENDMESSAGETOGM");
    Register(0x1db, (void *)0, "COMMAND_SENDFEEDBACKTOPLAYER");
    Register(0x1dc, (void *)0, "COMMAND_SENDFEEDBACKTOPLAYERBYSTRREF");
    Register(0x1dd, HandlerAddress(&ScriptCommand::PLAYSOUND), "COMMAND_PLAYSOUND");
    Register(0x1de, HandlerAddress(&ScriptCommand::STOPSOUND), "COMMAND_STOPSOUND");
    Register(0x1df, HandlerAddress(&ScriptCommand::PLAYSOUNDSET), "COMMAND_PLAYSOUNDSET");
    Register(0x1e0, HandlerAddress(&ScriptCommand::SOUNDOBJECTPLAY), "COMMAND_SOUNDOBJECTPLAY");
    Register(0x1e1, HandlerAddress(&ScriptCommand::SOUNDOBJECTSTOP), "COMMAND_SOUNDOBJECTSTOP");
    Register(0x1e2, (void *)0, "COMMAND_SOUND_NOTUSED1");
    Register(0x1e3, (void *)0, "COMMAND_SOUND_NOTUSED2");
    Register(0x1e4, HandlerAddress(&ScriptCommand::PlayOrStopMusic), "COMMAND_PLAYMUSIC");
    Register(0x1e5, HandlerAddress(&ScriptCommand::PlayOrStopMusic), "COMMAND_STOPMUSIC");
    Register(0x1e6, HandlerAddress(&ScriptCommand::MUSIC_SETINTENSITY), "COMMAND_MUSIC_SETINTENSITY");
    Register(0x1e7, HandlerAddress(&ScriptCommand::ACTIVATE_SOUND_BY_TAG), "COMMAND_ACTIVATE_SOUND_BY_TAG");
    Register(0x1e8, HandlerAddress(&ScriptCommand::SET_MUSIC_VOLUME_STATE_BY_TAG),
             "COMMAND_SET_MUSIC_VOLUME_STATE_BY_TAG");
    Register(0x1e9, (void *)0, "COMMAND_SOUND_NOTUSED5");
    Register(0x1ea, (void *)0, "COMMAND_SOUND_NOTUSED6");
    Register(0x1eb, (void *)0, "COMMAND_SOUND_NOTUSED7");
    Register(0x1ec, (void *)0, "COMMAND_SOUND_NOTUSED8");
    Register(0x1ed, (void *)0, "COMMAND_SOUND_NOTUSED9");
    Register(0x1ee, (void *)0, "COMMAND_SOUND_NOTUSED10");
    Register(0xb6, HandlerAddress(&ScriptCommand::SETSOUNDSET), "COMMAND_SETSOUNDSET");
    Register(0x1ef, (void *)0, "COMMAND_SETTIME");
    Register(0x1f0, (void *)0, "COMMAND_GETTIMEHOUR");
    Register(0x1f1, (void *)0, "COMMAND_GETTIMEMINUTE");
    Register(0x1f2, (void *)0, "COMMAND_GETTIMESECOND");
    Register(499, (void *)0, "COMMAND_GETTIMEMILLISECOND");
    Register(0x33e, HandlerAddress(&ScriptCommand::GETTIMEPLAYEDSECOND), "COMMAND_GETTIMEPLAYEDSECOND");
    Register(500, HandlerAddress(&ScriptCommand::ISHERO), "COMMAND_ISHERO");
    Register(0x1f5, (void *)0, "COMMAND_ISGM");
    Register(0x1f6, HandlerAddress(&ScriptCommand::GETHERO), "COMMAND_GETHERO");
    Register(0xa8, HandlerAddress(&ScriptCommand::GETCONTROLLED), "COMMAND_GETCONTROLLED");
    Register(0x1f7, (void *)0, "COMMAND_ISPLAYERVALID");
    Register(0x53, HandlerAddress(&ScriptCommand::GETPARTY), "COMMAND_GETPARTY");
    Register(0x1f9, (void *)0, "COMMAND_GETPLAYERPUBLICCDKEY");
    Register(0x1fa, (void *)0, "COMMAND_GETPLAYERIPADDRESS");
    Register(0x1fb, (void *)0, "COMMAND_GETPLAYERNAME");
    Register(0x1fc, (void *)0, "COMMAND_GETSTARTLOCATION");
    Register(0x1fd, (void *)0, "COMMAND_KICKPLAYER");
    Register(0x1fe, (void *)0, "COMMAND_BANPLAYER");
    Register(0x1ff, (void *)0, "COMMAND_UNBANPLAYER");
    Register(0x200, (void *)0, "COMMAND_ENDGAME");
    Register(0x201, HandlerAddress(&ScriptCommand::AUTOSAVE), "COMMAND_AUTOSAVE");
    Register(0x202, (void *)0, "COMMAND_SAVEGAME");
    Register(0x203, (void *)0, "COMMAND_EXPORTCHARACTER");
    Register(0x204, (void *)0, "COMMAND_EXPORTALLCHARACTERS");
    Register(0x205, (void *)0, "COMMAND_EXPLOREAREA");
    Register(0x206, (void *)0, "COMMAND_UNEXPLOREAREA");
    Register(0x207, (void *)0, "COMMAND_DISABLEMINIMAP");
    Register(0x208, (void *)0, "COMMAND_EXPLOREOBJECTRADIUS");
    Register(0x209, (void *)0, "COMMAND_UNEXPLOREOBJECTRADIUS");
    Register(0x340, HandlerAddress(&ScriptCommand::SAVEGAMEPOSTCAMPAIGN), "COMMAND_SAVEGAMEPOSTCAMPAIGN");
    Register(0x2f0, HandlerAddress(&ScriptCommand::SETWORLDMAPGUISTATUS), "COMMAND_SETWORLDMAPGUISTATUS");
    Register(0x2f1, HandlerAddress(&ScriptCommand::SETWORLDMAPLOCATIONSTATUS), "COMMAND_SETWORLDMAPLOCATIONSTATUS");
    Register(0x2f2, HandlerAddress(&ScriptCommand::SETWORLDMAPPLAYERLOCATION), "COMMAND_SETWORLDMAPPLAYERLOCATION");
    Register(0x2f3, HandlerAddress(&ScriptCommand::SETWORLDMAPPRIMARY), "COMMAND_SETWORLDMAPPRIMARY");
    Register(0x2f4, HandlerAddress(&ScriptCommand::SETWORLDMAPSECONDARY), "COMMAND_SETWORLDMAPSECONDARY");
    Register(0x2f5, HandlerAddress(&ScriptCommand::OPENPRIMARYWORLDMAP), "COMMAND_OPENPRIMARYWORLDMAP");
    Register(0x183, HandlerAddress(&ScriptCommand::CLOSEPRIMARYWORLDMAP), "COMMAND_CLOSEPRIMARYWORLDMAP");
    Register(0x135, HandlerAddress(&ScriptCommand::OPENFADEMAP), "COMMAND_OPENFADEMAP");
    Register(0x14c, HandlerAddress(&ScriptCommand::REVEALCURRENTMAP), "COMMAND_REVEALCURRENTMAP");
    Register(0x2b8, HandlerAddress(&ScriptCommand::WORLDMAPSTARTTRAVELLING), "COMMAND_WORLDMAPSTARTTRAVELLING");
    Register(0x2b9, HandlerAddress(&ScriptCommand::WORLDMAPCOMPLETERANDOMENCOUNTER),
             "COMMAND_WORLDMAPCOMPLETERANDOMENCOUNTER");
    Register(600, HandlerAddress(&ScriptCommand::SETWORLDMAPLOCATIONLOCNAME), "COMMAND_SETWORLDMAPLOCATIONLOCNAME");
    Register(0x20b, (void *)0, "COMMAND_GETSPELLTARGETOBJECT");
    Register(0x20c, (void *)0, "COMMAND_GETSPELLTARGETLOCATION");
    Register(0x20a, HandlerAddress(&ScriptCommand::GetAreaOrAttackTarget), "COMMAND_GETATTACKTARGET");
    Register(0x20d, HandlerAddress(&ScriptCommand::SETCOMBATSTATE), "COMMAND_SETCOMBATSTATE");
    Register(0x20e, HandlerAddress(&ScriptCommand::GETCOMBATSTATE), "COMMAND_GETCOMBATSTATE");
    Register(0x2d5, HandlerAddress(&ScriptCommand::SETMODALABILITY), "COMMAND_SETMODALABILITY");
    Register(0x2d6, HandlerAddress(&ScriptCommand::ISMODALABILITYACTIVE), "COMMAND_ISMODALABILITYACTIVE");
    Register(0x2b5, HandlerAddress(&ScriptCommand::GetWeaponCombatStat), "COMMAND_GETWEAPONATTACKRATING");
    Register(699, HandlerAddress(&ScriptCommand::GetWeaponCombatStat), "COMMAND_GETWEAPONBASEDAMAGE");
    Register(700, HandlerAddress(&ScriptCommand::GetWeaponCombatStat), "COMMAND_GETCREATURESTRENGTHMODIFIER");
    Register(0x2bd, HandlerAddress(&ScriptCommand::GetWeaponCombatStat), "COMMAND_GETWEAPONSTRENGTHMODIFIER");
    Register(0x2bf, HandlerAddress(&ScriptCommand::GetWeaponCombatStat), "COMMAND_GETWEAPONARMOURPENETRATION");
    Register(0x2b3, HandlerAddress(&ScriptCommand::SETATTACKRESULT), "COMMAND_SETATTACKRESULT");
    Register(0x2cb, HandlerAddress(&ScriptCommand::SETABILITYRESULT), "COMMAND_SETABILITYRESULT");
    Register(0x2b7, HandlerAddress(&ScriptCommand::RETRIEVEATTACKIMPACTDAMAGEEFFECT),
             "COMMAND_RETRIEVEATTACKIMPACTDAMAGEEFFECT");
    Register(0x2a0, HandlerAddress(&ScriptCommand::SPAWNBODYBAG), "COMMAND_SPAWNBODYBAG");
    Register(0xb9, HandlerAddress(&ScriptCommand::ENABLEWEAPONTRAIL), "COMMAND_ENABLEWEAPONTRAIL");
    Register(0xc2, HandlerAddress(&ScriptCommand::SETCOOLDOWN), "COMMAND_SETCOOLDOWN");
    Register(0xc3, HandlerAddress(&ScriptCommand::GETREMAININGCOOLDOWN), "COMMAND_GETREMAININGCOOLDOWN");
    Register(0x330, HandlerAddress(&ScriptCommand::GETCONDITIONEDABILITIES), "COMMAND_GETCONDITIONEDABILITIES");
    Register(0x333, HandlerAddress(&ScriptCommand::CANUSECONDITIONEDABILITY), "COMMAND_CANUSECONDITIONEDABILITY");
    Register(0x140, HandlerAddress(&ScriptCommand::CLEARABILITYLIST), "COMMAND_CLEARABILITYLIST");
    Register(0x162, HandlerAddress(&ScriptCommand::GetObjectProperty), "COMMAND_GETWEAPONSTYLE");
    Register(0x211, HandlerAddress(&ScriptCommand::GETGAMEMODE), "COMMAND_GETGAMEMODE");
    Register(0x212, HandlerAddress(&ScriptCommand::SETGAMEMODE), "COMMAND_SETGAMEMODE");
    Register(0x16a, HandlerAddress(&ScriptCommand::SHOWSTARTMENU), "COMMAND_SHOWSTARTMENU");
    Register(0xbc, HandlerAddress(&ScriptCommand::TOGGLEGAMEPAUSE), "COMMAND_TOGGLEGAMEPAUSE");
    Register(0xbd, HandlerAddress(&ScriptCommand::GETAUTOPAUSECOMBATSTATUS), "COMMAND_GETAUTOPAUSECOMBATSTATUS");
    Register(0x213, (void *)0, "COMMAND_COMMAND");
    Register(0x214, (void *)0, "COMMAND_ISCOMMANDVALID");
    Register(0x215, HandlerAddress(&ScriptCommand::ADDCOMMAND), "COMMAND_ADDCOMMAND");
    Register(0x274, HandlerAddress(&ScriptCommand::ISCOMMANDPLAYERISSUED), "COMMAND_ISCOMMANDPLAYERISSUED");
    Register(0x216, HandlerAddress(&ScriptCommand::REMOVECOMMANDBYINDEX), "COMMAND_REMOVECOMMANDBYINDEX");
    Register(0x217, HandlerAddress(&ScriptCommand::REMOVECOMMAND), "COMMAND_REMOVECOMMAND");
    Register(0x219, (void *)0, "COMMAND_INSERTCOMMAND");
    Register(0x21a, HandlerAddress(&ScriptCommand::CLEARALLCOMMANDS), "COMMAND_CLEARALLCOMMANDS");
    Register(0x14, HandlerAddress(&ScriptCommand::GETPREVIOUSCOMMAND), "COMMAND_GETPREVIOUSCOMMAND");
    Register(0x21b, HandlerAddress(&ScriptCommand::GETCURRENTCOMMAND), "COMMAND_GETCURRENTCOMMAND");
    Register(0x21c, HandlerAddress(&ScriptCommand::CLEARCURRENTCOMMAND), "COMMAND_CLEARCURRENTCOMMAND");
    Register(0x218, HandlerAddress(&ScriptCommand::GETCOMMANDBYINDEX), "COMMAND_GETCOMMANDBYINDEX");
    Register(0x2d4, HandlerAddress(&ScriptCommand::GETCOMMANDQUEUESIZE), "COMMAND_GETCOMMANDQUEUESIZE");
    Register(0x21d, HandlerAddress(&ScriptCommand::GETCOMMANDTYPE), "COMMAND_GETCOMMANDTYPE");
    Register(0x21e, (void *)0, "COMMAND_SETCOMMANDTYPE");
    Register(0x2da, HandlerAddress(&ScriptCommand::GETCOMMANDPRIORITY), "COMMAND_GETCOMMANDPRIORITY");
    Register(0x21f, (void *)0, "COMMAND_GETCOMMANDID");
    Register(0x220, HandlerAddress(&ScriptCommand::GETCOMMANDINT), "COMMAND_GETCOMMANDINT");
    Register(0x221, HandlerAddress(&ScriptCommand::SETCOMMANDINT), "COMMAND_SETCOMMANDINT");
    Register(0x222, HandlerAddress(&ScriptCommand::GETCOMMANDFLOAT), "COMMAND_GETCOMMANDFLOAT");
    Register(0x223, HandlerAddress(&ScriptCommand::SETCOMMANDFLOAT), "COMMAND_SETCOMMANDFLOAT");
    Register(0x224, (void *)0, "COMMAND_GETCOMMANDBOOL");
    Register(0x225, (void *)0, "COMMAND_SETCOMMANDBOOL");
    Register(0x226, HandlerAddress(&ScriptCommand::GETCOMMANDOBJECT), "COMMAND_GETCOMMANDOBJECT");
    Register(0x227, HandlerAddress(&ScriptCommand::SETCOMMANDOBJECT), "COMMAND_SETCOMMANDOBJECT");
    Register(0x228, (void *)0, "COMMAND_GETCOMMANDSTRING");
    Register(0x229, (void *)0, "COMMAND_SETCOMMANDSTRING");
    Register(0x22a, (void *)0, "COMMAND_GETCOMMANDVECTOR");
    Register(0x22b, (void *)0, "COMMAND_SETCOMMANDVECTOR");
    Register(0x22e, (void *)0, "COMMAND_COMMANDRANDOMWALK");
    Register(0x22f, HandlerAddress(&ScriptCommand::COMMANDMOVETOLOCATION), "COMMAND_COMMANDMOVETOLOCATION");
    Register(0x284, HandlerAddress(&ScriptCommand::COMMANDMOVETOMULTILOCATIONS), "COMMAND_COMMANDMOVETOMULTILOCATIONS");
    Register(0x230, HandlerAddress(&ScriptCommand::COMMANDMOVETOOBJECT), "COMMAND_COMMANDMOVETOOBJECT");
    Register(0x231, HandlerAddress(&ScriptCommand::COMMANDMOVEAWAYFROMOBJECT), "COMMAND_COMMANDMOVEAWAYFROMOBJECT");
    Register(0x32b, HandlerAddress(&ScriptCommand::COMMANDFLY), "COMMAND_COMMANDFLY");
    Register(0x232, HandlerAddress(&ScriptCommand::CommandEquipOrUnequipItem), "COMMAND_COMMANDEQUIPITEM");
    Register(0x233, HandlerAddress(&ScriptCommand::CommandEquipOrUnequipItem), "COMMAND_COMMANDUNEQUIPITEM");
    Register(0x234, (void *)0, "COMMAND_COMMANDPICKUPITEM");
    Register(0x235, (void *)0, "COMMAND_COMMANDPUTDOWNITEM");
    Register(0x9e, HandlerAddress(&ScriptCommand::CommandSheatheOrUnsheatheWeapons), "COMMAND_COMMANDSHEATHEWEAPONS");
    Register(0x9f, HandlerAddress(&ScriptCommand::CommandSheatheOrUnsheatheWeapons), "COMMAND_COMMANDUNSHEATHEWEAPONS");
    Register(0xa2, HandlerAddress(&ScriptCommand::COMMANDSWITCHWEAPONSET), "COMMAND_COMMANDSWITCHWEAPONSET");
    Register(0x236, HandlerAddress(&ScriptCommand::COMMANDATTACK), "COMMAND_COMMANDATTACK");
    Register(0x237, (void *)0, "COMMAND_COMMANDSPEAKSTRING");
    Register(0x238, (void *)0, "COMMAND_COMMANDSPEAKSTRINGBYSTRREF");
    Register(0x239, HandlerAddress(&ScriptCommand::COMMANDPLAYANIMATION), "COMMAND_COMMANDPLAYANIMATION");
    Register(0x23a, (void *)0, "COMMAND_COMMANDOPENDOOR");
    Register(0x23b, (void *)0, "COMMAND_COMMANDCLOSEDOOR");
    Register(0x23c, (void *)0, "COMMAND_COMMANDUNLOCK");
    Register(0x23d, (void *)0, "COMMAND_COMMANDLOCK");
    Register(0x23e, (void *)0, "COMMAND_COMMANDCASTSPELLATOBJECT");
    Register(0x23f, (void *)0, "COMMAND_COMMANDCASTSPELLATLOCATION");
    Register(0x240, (void *)0, "COMMAND_COMMANDGIVEITEM");
    Register(0x241, (void *)0, "COMMAND_COMMANDTAKEITEM");
    Register(0x242, HandlerAddress(&ScriptCommand::COMMANDWAIT), "COMMAND_COMMANDWAIT");
    Register(0x243, HandlerAddress(&ScriptCommand::COMMANDSTARTCONVERSATION), "COMMAND_COMMANDSTARTCONVERSATION");
    Register(0x244, HandlerAddress(&ScriptCommand::COMMANDJUMPTOOBJECT), "COMMAND_COMMANDJUMPTOOBJECT");
    Register(0x245, HandlerAddress(&ScriptCommand::COMMANDJUMPTOLOCATION), "COMMAND_COMMANDJUMPTOLOCATION");
    Register(0x246, HandlerAddress(&ScriptCommand::COMMANDUSEABILITY), "COMMAND_COMMANDUSEABILITY");
    Register(0x247, (void *)0, "COMMAND_COMMANDUSESKILL");
    Register(0x248, (void *)0, "COMMAND_COMMANDUSEITEM");
    Register(0x249, HandlerAddress(&ScriptCommand::COMMANDDOFUNCTION), "COMMAND_COMMANDDOFUNCTION");
    Register(0x24a, HandlerAddress(&ScriptCommand::COMMANDUSEOBJECT), "COMMAND_COMMANDUSEOBJECT");
    Register(0x24c, (void *)0, "COMMAND_COMMANDMOVEAWAYFROMLOCATION");
    Register(0x24d, (void *)0, "COMMAND_COMMANDFORCEMOVETOLOCATION");
    Register(0x24e, (void *)0, "COMMAND_COMMANDFORCEMOVETOOBJECT");
    Register(0x24f, (void *)0, "COMMAND_COMMANDFORCEFOLLOWOBJECT");
    Register(0x250, (void *)0, "COMMAND_COMMANDEXAMINE");
    Register(0x2cc, HandlerAddress(&ScriptCommand::SETCOMMANDRESULT), "COMMAND_SETCOMMANDRESULT");
    Register(0x2d1, HandlerAddress(&ScriptCommand::COMMANDDOEVENT), "COMMAND_COMMANDDOEVENT");
    Register(0xf6, HandlerAddress(&ScriptCommand::COMMANDDEATHBLOW), "COMMAND_COMMANDDEATHBLOW");
    Register(0x147, HandlerAddress(&ScriptCommand::COMMANDTURN), "COMMAND_COMMANDTURN");
    Register(0x338, HandlerAddress(&ScriptCommand::SETROAMLOCATION), "COMMAND_SETROAMLOCATION");
    Register(0x339, HandlerAddress(&ScriptCommand::SETROAMRADIUS), "COMMAND_SETROAMRADIUS");
    Register(0x33a, HandlerAddress(&ScriptCommand::GETROAMLOCATION), "COMMAND_GETROAMLOCATION");
    Register(0x24b, HandlerAddress(&ScriptCommand::INTERACTWITHOBJECT), "COMMAND_INTERACTWITHOBJECT");
    Register(0x13, HandlerAddress(&ScriptCommand::EFFECT), "COMMAND_EFFECT");
    Register(0x253, HandlerAddress(&ScriptCommand::GETEFFECTVALID), "COMMAND_GETEFFECTVALID");
    Register(0x254, HandlerAddress(&ScriptCommand::APPLYEFFECTATLOCATION), "COMMAND_APPLYEFFECTATLOCATION");
    Register(0x255, HandlerAddress(&ScriptCommand::APPLYEFFECTONOBJECT), "COMMAND_APPLYEFFECTONOBJECT");
    Register(0x94, HandlerAddress(&ScriptCommand::APPLYEFFECTONPARTY), "COMMAND_APPLYEFFECTONPARTY");
    Register(0x256, HandlerAddress(&ScriptCommand::REMOVEEFFECT), "COMMAND_REMOVEEFFECT");
    Register(0x251, HandlerAddress(&ScriptCommand::REMOVEEFFECTSBYPARAMETERS), "COMMAND_REMOVEEFFECTSBYPARAMETERS");
    Register(0x252, HandlerAddress(&ScriptCommand::REMOVEALLEFFECTS), "COMMAND_REMOVEALLEFFECTS");
    Register(0x8b, HandlerAddress(&ScriptCommand::REMOVEEFFECTSBYCREATOR), "COMMAND_REMOVEEFFECTSBYCREATOR");
    Register(0x25c, HandlerAddress(&ScriptCommand::GetEffectProperty), "COMMAND_GETEFFECTTYPE");
    Register(0x260, HandlerAddress(&ScriptCommand::GetEffectProperty), "COMMAND_GETEFFECTDURATIONTYPE");
    Register(0x264, HandlerAddress(&ScriptCommand::GetEffectProperty), "COMMAND_GETEFFECTCREATOR");
    Register(0x265, HandlerAddress(&ScriptCommand::SetEffectProperty), "COMMAND_SETEFFECTCREATOR");
    Register(0x266, HandlerAddress(&ScriptCommand::GetEffectProperty), "COMMAND_GETEFFECTID");
    Register(0x25d, HandlerAddress(&ScriptCommand::GetEffectProperty), "COMMAND_GETEFFECTFLAGS");
    Register(0x25f, HandlerAddress(&ScriptCommand::GetEffectProperty), "COMMAND_GETEFFECTANIMATION");
    Register(0x26c, HandlerAddress(&ScriptCommand::GetEffectProperty), "COMMAND_GETEFFECTABILITYID");
    Register(0x26d, HandlerAddress(&ScriptCommand::SetEffectProperty), "COMMAND_SETEFFECTABILITYID");
    Register(0x261, HandlerAddress(&ScriptCommand::SetEffectProperty), "COMMAND_SETEFFECTFLAGS");
    Register(0x263, HandlerAddress(&ScriptCommand::SetEffectProperty), "COMMAND_SETEFFECTANIMATION");
    Register(0x2a9, HandlerAddress(&ScriptCommand::GETCURRENTEFFECT), "COMMAND_GETCURRENTEFFECT");
    Register(0x2aa, HandlerAddress(&ScriptCommand::SETISCURRENTEFFECTVALID), "COMMAND_SETISCURRENTEFFECTVALID");
    Register(0x2ab, HandlerAddress(&ScriptCommand::GetEffectValue), "COMMAND_GETEFFECTINTEGER");
    Register(0x2ad, HandlerAddress(&ScriptCommand::GetEffectValue), "COMMAND_GETEFFECTFLOAT");
    Register(0x2af, HandlerAddress(&ScriptCommand::GetEffectValue), "COMMAND_GETEFFECTOBJECT");
    Register(0x2b1, HandlerAddress(&ScriptCommand::GetEffectValue), "COMMAND_GETEFFECTSTRING");
    Register(0x2ac, HandlerAddress(&ScriptCommand::SetEffectValue), "COMMAND_SETEFFECTINTEGER");
    Register(0x2ae, HandlerAddress(&ScriptCommand::SetEffectValue), "COMMAND_SETEFFECTFLOAT");
    Register(0x2b0, HandlerAddress(&ScriptCommand::SetEffectValue), "COMMAND_SETEFFECTOBJECT");
    Register(0x2b2, HandlerAddress(&ScriptCommand::SetEffectValue), "COMMAND_SETEFFECTSTRING");
    Register(0x2c8, HandlerAddress(&ScriptCommand::GetEffectsOrHasEffects), "COMMAND_GETEFFECTS");
    Register(0xc0, HandlerAddress(&ScriptCommand::GetObjectProperty), "COMMAND_GETEFFECTSFLAGS");
    Register(0xb1, HandlerAddress(&ScriptCommand::GetEffectsOrHasEffects), "COMMAND_GETHASEFFECT");
    Register(0x2c9, HandlerAddress(&ScriptCommand::GETEFFECTSBYCREATOR), "COMMAND_GETEFFECTSBYCREATOR");
    Register(0xba, HandlerAddress(&ScriptCommand::GETVISUALEFFECTLOCATION), "COMMAND_GETVISUALEFFECTLOCATION");
    Register(0x2f9, HandlerAddress(&ScriptCommand::SetEffectEngineValue), "COMMAND_SETEFFECTENGINEFLOAT");
    Register(0x28f, HandlerAddress(&ScriptCommand::SetEffectEngineValue), "COMMAND_SETEFFECTENGINEINTEGER");
    Register(0x2fa, HandlerAddress(&ScriptCommand::SetEffectEngineValue), "COMMAND_SETEFFECTENGINEOBJECT");
    Register(0x2d7, HandlerAddress(&ScriptCommand::SetEffectEngineValue), "COMMAND_SETEFFECTENGINEVECTOR");
    Register(0x27a, HandlerAddress(&ScriptCommand::EFFECTAREAOFEFFECT), "COMMAND_EFFECTAREAOFEFFECT");
    Register(0x27b, HandlerAddress(&ScriptCommand::EFFECTVISUALEFFECT), "COMMAND_EFFECTVISUALEFFECT");
    Register(0x30c, HandlerAddress(&ScriptCommand::ADDITEMVFX), "COMMAND_ADDITEMVFX");
    Register(0x30d, HandlerAddress(&ScriptCommand::GETITEMVFXS), "COMMAND_GETITEMVFXS");
    Register(0x30e, HandlerAddress(&ScriptCommand::REMOVEITEMVFX), "COMMAND_REMOVEITEMVFX");
    Register(0x30f, HandlerAddress(&ScriptCommand::REMOVEALLITEMVFXS), "COMMAND_REMOVEALLITEMVFXS");
    Register(0x341, HandlerAddress(&ScriptCommand::EFFECTDAMAGE), "COMMAND_EFFECTDAMAGE");
    Register(0x342, HandlerAddress(&ScriptCommand::EFFECTIMPACT), "COMMAND_EFFECTIMPACT");
    Register(0x343, HandlerAddress(&ScriptCommand::EffectModifyProperty), "COMMAND_EFFECTMODIFYPROPERTY");
    Register(0x347, HandlerAddress(&ScriptCommand::SetObjectProperty), "COMMAND_SETPHYSICSCONTROLLER");
    Register(0x34f, HandlerAddress(&ScriptCommand::EffectModifyProperty), "COMMAND_EFFECTMODIFYPROPERTYHOSTILE");
    Register(0x356, HandlerAddress(&ScriptCommand::ApplyOrRemoveEffectModifyProperty),
             "COMMAND_APPLYEFFECTMODIFYPROPERTY");
    Register(0x357, HandlerAddress(&ScriptCommand::ApplyOrRemoveEffectModifyProperty),
             "COMMAND_REMOVEEFFECTMODIFYPROPERTY");
    Register(0x287, HandlerAddress(&ScriptCommand::LOADCUTSCENE), "COMMAND_LOADCUTSCENE");
    Register(0x288, HandlerAddress(&ScriptCommand::PLAYCUTSCENE), "COMMAND_PLAYCUTSCENE");
    Register(0xad, HandlerAddress(&ScriptCommand::PLAYMOVIE), "COMMAND_PLAYMOVIE");
    Register(0x28c, HandlerAddress(&ScriptCommand::SETMAPPINSTATE), "COMMAND_SETMAPPINSTATE");
    Register(0x28d, HandlerAddress(&ScriptCommand::GETMAPPINSTATE), "COMMAND_GETMAPPINSTATE");
    Register(0x294, HandlerAddress(&ScriptCommand::GetPartyPlotFlag), "COMMAND_GETPARTYPLOTFLAG");
    Register(0x295, HandlerAddress(&ScriptCommand::SetPartyPlotFlag), "COMMAND_SETPARTYPLOTFLAG");
    Register(0x296, HandlerAddress(&ScriptCommand::GetPartyPlotFlag), "COMMAND_GETPARTYPLOTVAR");
    Register(0x297, HandlerAddress(&ScriptCommand::SetPartyPlotFlag), "COMMAND_SETPARTYPLOTVAR");
    Register(0x2e6, HandlerAddress(&ScriptCommand::GETPLOTRESREF), "COMMAND_GETPLOTRESREF");
    Register(0x355, HandlerAddress(&ScriptCommand::GETPLOTGUID), "COMMAND_GETPLOTGUID");
    Register(0x2e7, HandlerAddress(&ScriptCommand::GETPLOTFLAGNAME), "COMMAND_GETPLOTFLAGNAME");
    Register(0xb5, HandlerAddress(&ScriptCommand::GETPLOTREWARDID), "COMMAND_GETPLOTREWARDID");
    Register(0x2ee, HandlerAddress(&ScriptCommand::SETSTORYPLOT), "COMMAND_SETSTORYPLOT");
    Register(0x2ef, HandlerAddress(&ScriptCommand::SETPLOTGIVER), "COMMAND_SETPLOTGIVER");
    Register(0x17d, HandlerAddress(&ScriptCommand::GETPLOTSUMMARY), "COMMAND_GETPLOTSUMMARY");
    Register(0x298, (void *)0, "COMMAND_GETPLOTENTRY2DA");
    Register(0x299, HandlerAddress(&ScriptCommand::GETPLOTNAME), "COMMAND_GETPLOTNAME");
    Register(0x29a, (void *)0, "COMMAND_GETPLOTPRIORITY");
    Register(0x34e, HandlerAddress(&ScriptCommand::CLOSEQUESTGROUP), "COMMAND_CLOSEQUESTGROUP");
    Register(0x352, HandlerAddress(&ScriptCommand::REMOVEQUEST), "COMMAND_REMOVEQUEST");
    Register(0x2c4, HandlerAddress(&ScriptCommand::GETARRAYSIZE), "COMMAND_GETARRAYSIZE");
    Register(0x302, HandlerAddress(&ScriptCommand::DISPLAYPORTRAITMESSAGE), "COMMAND_DISPLAYPORTRAITMESSAGE");
    Register(0x2e8, HandlerAddress(&ScriptCommand::DISPLAYFLOATYMESSAGE), "COMMAND_DISPLAYFLOATYMESSAGE");
    Register(0x167, HandlerAddress(&ScriptCommand::SIGNALDAMAGE), "COMMAND_SIGNALDAMAGE");
    Register(0x2ea, HandlerAddress(&ScriptCommand::STARTCHARGEN), "COMMAND_STARTCHARGEN");
    Register(0x186, HandlerAddress(&ScriptCommand::PRELOADCHARGEN), "COMMAND_PRELOADCHARGEN");
    Register(0x2eb, HandlerAddress(&ScriptCommand::DISPLAYSTATUSMESSAGE), "COMMAND_DISPLAYSTATUSMESSAGE");
    Register(0x2ec, HandlerAddress(&ScriptCommand::SETQUICKSLOT), "COMMAND_SETQUICKSLOT");
    Register(0x14a, HandlerAddress(&ScriptCommand::GETQUICKSLOT), "COMMAND_GETQUICKSLOT");
    Register(0x148, HandlerAddress(&ScriptCommand::SetObjectProperty), "COMMAND_SETQUICKSLOTBAR");
    Register(0x149, HandlerAddress(&ScriptCommand::SetObjectProperty), "COMMAND_LOCKQUICKSLOTBAR");
    Register(0x2ed, HandlerAddress(&ScriptCommand::SHOWFLOATYICON), "COMMAND_SHOWFLOATYICON");
    Register(0x2f8, HandlerAddress(&ScriptCommand::SETCANLEVELUP), "COMMAND_SETCANLEVELUP");
    Register(0x279, HandlerAddress(&ScriptCommand::GETCANLEVELUP), "COMMAND_GETCANLEVELUP");
    Register(0x181, HandlerAddress(&ScriptCommand::SETAUTOLEVELUP), "COMMAND_SETAUTOLEVELUP");
    Register(0x180, HandlerAddress(&ScriptCommand::GETAUTOLEVELUP), "COMMAND_GETAUTOLEVELUP");
    Register(0x348, HandlerAddress(&ScriptCommand::GETMAXLEVEL), "COMMAND_GETMAXLEVEL");
    Register(0x14d, HandlerAddress(&ScriptCommand::SetObjectProperty), "COMMAND_CLEARPROPERTIES");
    Register(0x30b, HandlerAddress(&ScriptCommand::OPENCHANTERSGUI), "COMMAND_OPENCHANTERSGUI");
    Register(0x314, HandlerAddress(&ScriptCommand::SHOWGENERALSCOREBOARDGUI), "COMMAND_SHOWGENERALSCOREBOARDGUI");
    Register(0x315, HandlerAddress(&ScriptCommand::SHOWCHAMPIONSHIPSCOREBOARDGUI),
             "COMMAND_SHOWCHAMPIONSHIPSCOREBOARDGUI");
    Register(0x316, HandlerAddress(&ScriptCommand::SHOWTOURNAMENTSCOREBOARDGUI), "COMMAND_SHOWTOURNAMENTSCOREBOARDGUI");
    Register(0x317, HandlerAddress(&ScriptCommand::ADDGENERALSCOREBOARDENTRY), "COMMAND_ADDGENERALSCOREBOARDENTRY");
    Register(0x318, HandlerAddress(&ScriptCommand::SETCHAMPIONSHIPSCOREBOARDENTRY),
             "COMMAND_SETCHAMPIONSHIPSCOREBOARDENTRY");
    Register(0x319, HandlerAddress(&ScriptCommand::SETTOURNAMENTSCOREBOARDENTRY),
             "COMMAND_SETTOURNAMENTSCOREBOARDENTRY");
    Register(0x31a, HandlerAddress(&ScriptCommand::SHOWPARTYPICKERGUI), "COMMAND_SHOWPARTYPICKERGUI");
    Register(0x137, HandlerAddress(&ScriptCommand::SETPARTYPICKERGUISTATUS), "COMMAND_SETPARTYPICKERGUISTATUS");
    Register(0x138, HandlerAddress(&ScriptCommand::GETPARTYPICKERGUISTATUS), "COMMAND_GETPARTYPICKERGUISTATUS");
    Register(0x136, HandlerAddress(&ScriptCommand::SHOWTUTORIAL), "COMMAND_SHOWTUTORIAL");
    Register(0x34a, HandlerAddress(&ScriptCommand::SETTRAININGMODE), "COMMAND_SETTRAININGMODE");
    Register(0x34b, HandlerAddress(&ScriptCommand::BEGINTRAININGSTEP), "COMMAND_BEGINTRAININGSTEP");
    Register(0x143, HandlerAddress(&ScriptCommand::SHOWPOPUP), "COMMAND_SHOWPOPUP");
    Register(0x163, HandlerAddress(&ScriptCommand::SHOWCRAFTINGGUI), "COMMAND_SHOWCRAFTINGGUI");
    Register(0x2d2, HandlerAddress(&ScriptCommand::SHOWSPECUNLOCKEDNOTIFICATION),
             "COMMAND_SHOWSPECUNLOCKEDNOTIFICATION");
    Register(0x2d3, HandlerAddress(&ScriptCommand::SHOWAREAUNLOCKEDNOTIFICATION),
             "COMMAND_SHOWAREAUNLOCKEDNOTIFICATION");
    Register(0x34c, HandlerAddress(&ScriptCommand::SETGAMECOMPLETIONPERCENTAGE), "COMMAND_SETGAMECOMPLETIONPERCENTAGE");
    Register(0x350, HandlerAddress(&ScriptCommand::HIGHLIGHTGUIELEMENT), "COMMAND_HIGHLIGHTGUIELEMENT");
    Register(0x35c, HandlerAddress(&ScriptCommand::REQUESTTARGET), "COMMAND_REQUESTTARGET");
    Register(800, HandlerAddress(&ScriptCommand::SETATMOSPHERE), "COMMAND_SETATMOSPHERE");
    Register(0x321, HandlerAddress(&ScriptCommand::SETATMOSPHERE_RGB), "COMMAND_SETATMOSPHERE_RGB");
    Register(0x322, HandlerAddress(&ScriptCommand::RESETATMOSPHERE), "COMMAND_RESETATMOSPHERE");
    Register(0x323, HandlerAddress(&ScriptCommand::FB_SETEFFECTRESOURCE), "COMMAND_FB_SETEFFECTRESOURCE");
    Register(0x324, HandlerAddress(&ScriptCommand::FB_SETEFFECTENABLED), "COMMAND_FB_SETEFFECTENABLED");
    Register(0x325, HandlerAddress(&ScriptCommand::SetObjectProperty), "COMMAND_SETLOOKATENABLED");
    Register(0x2f6, HandlerAddress(&ScriptCommand::SetObjectProperty), "COMMAND_SETSTEALTHENABLED");
    Register(0x2f7, HandlerAddress(&ScriptCommand::GetObjectProperty), "COMMAND_GETSTEALTHENABLED");
    Register(0x329, HandlerAddress(&ScriptCommand::READINIENTRY), "COMMAND_READINIENTRY");
    Register(0x2b6, HandlerAddress(&ScriptCommand::GETPLATFORM), "COMMAND_GETPLATFORM");
    Register(0x273, HandlerAddress(&ScriptCommand::SETCHEATUSEDFLAG), "COMMAND_SETCHEATUSEDFLAG");
    Register(0x26b, HandlerAddress(&ScriptCommand::SHOWALLCODEXENTRIES), "COMMAND_SHOWALLCODEXENTRIES");
    Register(0x35e, HandlerAddress(&ScriptCommand::ISPACKAGELOADED), "COMMAND_ISPACKAGELOADED");
    Register(0x2fc, HandlerAddress(&ScriptCommand::SetObjectProperty), "COMMAND_SETCREATURECANBETRACKED");
    Register(0x2fd, HandlerAddress(&ScriptCommand::GetObjectProperty), "COMMAND_GETCREATURECANBETRACKED");
    Register(0x32a, HandlerAddress(&ScriptCommand::SETPLOTACTIONSET), "COMMAND_SETPLOTACTIONSET");
    Register(0x31b, HandlerAddress(&ScriptCommand::SETPLOTACTIONSENABLED), "COMMAND_SETPLOTACTIONSENABLED");
    Register(0x31c, HandlerAddress(&ScriptCommand::SETPLOTACTIONSTATE), "COMMAND_SETPLOTACTIONSTATE");
    Register(0x31d, HandlerAddress(&ScriptCommand::GETPLOTACTIONSTATE), "COMMAND_GETPLOTACTIONSTATE");
    Register(0x31e, HandlerAddress(&ScriptCommand::SETPLOTACTIONCOUNT), "COMMAND_SETPLOTACTIONCOUNT");
    Register(799, HandlerAddress(&ScriptCommand::GETPLOTACTIONCOUNT), "COMMAND_GETPLOTACTIONCOUNT");
    Register(0x35d, HandlerAddress(&ScriptCommand::SETPLOTACTIONCOOLDOWN), "COMMAND_SETPLOTACTIONCOOLDOWN");
    Register(0x152, HandlerAddress(&ScriptCommand::DEBUGSENDRAWINPUTEVENT), "COMMAND_DEBUGSENDRAWINPUTEVENT");
    Register(0x153, HandlerAddress(&ScriptCommand::DEBUGSETCURSORPOSITION), "COMMAND_DEBUGSETCURSORPOSITION");
    Register(0x155, HandlerAddress(&ScriptCommand::GETAUTOLEVELFOLLOWERS), "COMMAND_GETAUTOLEVELFOLLOWERS");
    Register(0x259, HandlerAddress(&ScriptCommand::GETSHOWSPECIALMOVEFLOATIES), "COMMAND_GETSHOWSPECIALMOVEFLOATIES");
    Register(0x156, HandlerAddress(&ScriptCommand::INITHEARTBEAT), "COMMAND_INITHEARTBEAT");
    Register(0x157, HandlerAddress(&ScriptCommand::ENDHEARTBEAT), "COMMAND_ENDHEARTBEAT");
    Register(0x27e, HandlerAddress(&ScriptCommand::UnlockAchievement), "COMMAND_UNLOCKACHIEVEMENT");
    Register(0x268, HandlerAddress(&ScriptCommand::UnlockAchievement), "COMMAND_UNLOCKACHIEVEMENTBYID");
    Register(0x275, HandlerAddress(&ScriptCommand::GetHasAchievement), "COMMAND_GETHASACHIEVEMENT");
    Register(0x25b, HandlerAddress(&ScriptCommand::GetHasAchievement), "COMMAND_GETHASACHIEVEMENTBYID");
    Register(0x26a, HandlerAddress(&ScriptCommand::GETACHIEVEMENTCOUNT), "COMMAND_GETACHIEVEMENTCOUNT");
    Register(0x269, HandlerAddress(&ScriptCommand::INCREMENTACHIEVEMENTCOUNT), "COMMAND_INCREMENTACHIEVEMENTCOUNT");
    Register(0x27f, HandlerAddress(&ScriptCommand::UPDATESTAT), "COMMAND_UPDATESTAT");
    Register(0x280, HandlerAddress(&ScriptCommand::GETSTAT), "COMMAND_GETSTAT");
    Register(0x276, HandlerAddress(&ScriptCommand::SENDTELEMTRY), "COMMAND_SENDTELEMTRY");
    Register(0x277, HandlerAddress(&ScriptCommand::UPLOADSCREENSHOT), "COMMAND_UPLOADSCREENSHOT");
    Register(0x345, HandlerAddress(&ScriptCommand::LOGSTORYEVENT), "COMMAND_LOGSTORYEVENT");
    Register(0x33c, HandlerAddress(&ScriptCommand::GETPRCENABLED), "COMMAND_GETPRCENABLED");
    Register(0x33f, HandlerAddress(&ScriptCommand::BUYDOWNLOAD), "COMMAND_BUYDOWNLOAD");
    Register(0x344, HandlerAddress(&ScriptCommand::ISPRCAVAILABLE), "COMMAND_ISPRCAVAILABLE");
    Register(0x354, HandlerAddress(&ScriptCommand::OPENJOURNALPRCTAB), "COMMAND_OPENJOURNALPRCTAB");
    Register(0x359, HandlerAddress(&ScriptCommand::ISPRC), "COMMAND_ISPRC");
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

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CVirtualMachineCommands::vf64()
{
}
