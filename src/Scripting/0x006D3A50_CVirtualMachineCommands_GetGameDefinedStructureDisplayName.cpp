// Candidate for 0x006D3A50 CVirtualMachineCommands::GetGameDefinedStructureDisplayName.

#include "CTlkTable.h"  // verified class header (tools/adopt.py)
extern CTlkTable* g_tlkTable;
extern unsigned char DAT_00AF1110;

__forceinline void GetText(CTlkTable* table, int id, std::wstring* out)
{
    table->unk1C = DAT_00AF1110;
    table->GetString(id, static_cast<ECBase::ECString*>(out), 0);
}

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
    std::wstring GetGameDefinedStructureDisplayName(int type);
};

__forceinline std::wstring LookupText(int id)
{
    std::wstring tmp;
    g_tlkTable->unk1C = DAT_00AF1110;
    g_tlkTable->GetString(id, static_cast<ECBase::ECString*>(&tmp), 0);
    return tmp;
}

// FUNCTION: 0x006D3A50
std::wstring CVirtualMachineCommands::GetGameDefinedStructureDisplayName(int type)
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
    std::wstring tmp;
    GetText(g_tlkTable, id, &tmp);
    std::wstring ret(tmp);
    return ret;
}
