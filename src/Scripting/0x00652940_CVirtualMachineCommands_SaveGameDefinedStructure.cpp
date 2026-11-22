#include "CScriptLocation.h"  // verified class header (tools/adopt.py)
#include "Command.h"  // verified class header (tools/adopt.py)
// Command.h does not yet declare the DWORD writer.
namespace SaveGameGff {
class CResGFF : public ::CResGFF {
public:
    int WriteFieldDWORD(void* structRef, unsigned int value, const char* label);
};
}

class CScriptEvent {
public:
    int WriteToResGFF(void* resGff, unsigned int structId);
};





class CGameEffect {
public:
    void WriteToSave(void* resGff, unsigned int parentStruct, void* blockRef);
};

class CVirtualMachineCommands {
public:
    virtual ~CVirtualMachineCommands();
    virtual void InitializeCommands();
    virtual int ExecuteCommand(int index, int arg);
    virtual void ReportMessage(void* text);
    virtual void ReportError(void* scriptName, int error);
    int selfValid;
    unsigned int selfId;
    void** commandTable;
    int SaveGameDefinedStructure(int type, void* structure, void* gff, void* gffStruct);
};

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
        ((SaveGameGff::CResGFF*)gff)->WriteFieldDWORD(gffStruct, (unsigned int)structure, "PlayerID");
        return kind - 4;
    }
    return 0;
}
