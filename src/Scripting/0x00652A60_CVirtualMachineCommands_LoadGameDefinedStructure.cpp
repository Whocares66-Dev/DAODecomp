// Candidate for 0x00652A60 CVirtualMachineCommands::LoadGameDefinedStructure.
#include "CScriptLocation.h"
#include "CVirtualMachineCmdImplementer.h"
// Retain the verified GFF layout while supplementing its reader interface below.
#define CResGFF CResGFFBase
#include "Command.h"  // verified class header (tools/adopt.py)
#undef CResGFF
// Keep CommandPool's older dependency declarations separate from Command.h.
#define Command CommandPoolCommand
#define vector CommandPoolVector
#include "CommandPool.h"  // verified class header (tools/adopt.py)
#undef vector
#undef Command

class CScriptEvent {
public:
    int pad0[0x50 / 4];
    CScriptEvent();
    int ReadFromResGFF(void* resGff, unsigned int structId);
};

class AiMaster {
public:
    char pad0[0x6c];
    CommandPool* commandHandler;
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AiMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CResGFF;

class CGameEffect {
public:
    int pad0[0x7c / 4];
    CGameEffect(int param_1);
    void ReadFromSave(CResGFF* resGff, unsigned int parentStruct, Gff4::BlockRef* blockRef);
};

// Supplemental reader operation absent from the verified Command header.
class CResGFF : public CResGFFBase {
public:
    int GetStruct(int* outStruct, unsigned int* structHandle, char* label);
    unsigned int ReadFieldDWORD(void* structRef, char* label, int* success, unsigned int defaultValue);
};

void* operator_new(unsigned int size);

class CVirtualMachineCommands : public CVirtualMachineCmdImplementer {
public:
    int LoadGameDefinedStructure(int type, void** out, void* reader, int fieldId);
};

// FUNCTION: 0x00652A60
int CVirtualMachineCommands::LoadGameDefinedStructure(int type, void** out, void* reader, int fieldId)
{
    Gff4::BlockRef b;
    int parent = (volatile int&)fieldId;
    CResGFF* gff = (CResGFF*)(void* volatile&)reader;
    gff->GetStruct(&fieldId, (unsigned int*)parent, "GameDefinedStrct");
    if (type == 0) {
        CScriptEvent* p = new CScriptEvent();
        *out = p;
        return p->ReadFromResGFF(gff, (unsigned int)&fieldId);
    }
    if (type == 1) {
        CScriptLocation* p = new CScriptLocation();
        *out = p;
        return p->ReadFromGff(gff, (unsigned int)&fieldId);
    }
    if (type == 2) {
        CommandPool* pool = g_clientExoApp->aiMaster->commandHandler;
        reader = 0;
        if (pool != 0) {
            Command* c = reinterpret_cast<Command*>(pool->New());
            *out = c;
            b.unk0 = 0;
            b.unk4 = 0;
            b.offset = 0;
            reader = (void*)c->Read(gff, (int)&fieldId, b);
        }
        return (int)reader;
    }
    else if (type == 3) {
        CGameEffect* p = new CGameEffect(0);
        *out = p;
        b.unk0 = 0;
        b.unk4 = 0;
        b.offset = 0;
        p->ReadFromSave(gff, (unsigned int)&fieldId, &b);
        return 1;
    }
    else if (type == 4) {
        CGameEffect* p = new CGameEffect(0);
        *out = p;
        Gff4::BlockRef b;
        b.unk0 = 0;
        b.unk4 = 0;
        b.offset = 0;
        p->ReadFromSave(gff, (unsigned int)&fieldId, &b);
        return 1;
    }
    else if (type == 5) {
        *out = (void*)gff->ReadFieldDWORD(
            (void*)parent, "PlayerID", (int*)&reader, 0);
        return 1;
    }
    return 0;
}
