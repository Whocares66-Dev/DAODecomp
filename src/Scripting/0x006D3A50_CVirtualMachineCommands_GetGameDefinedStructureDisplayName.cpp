// Candidate for 0x006D3A50 CVirtualMachineCommands::GetGameDefinedStructureDisplayName.

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
}

class CTlkTable {
public:
    int pad0[7];
    unsigned char flag1C;
    void GetString(int id, std::wstring* out, int flag);
    void GetText(int id, std::wstring* out);
};

extern CTlkTable* g_tlkTable;
extern unsigned char DAT_00AF1110;

inline void CTlkTable::GetText(int id, std::wstring* out)
{
    flag1C = DAT_00AF1110;
    GetString(id, out, 0);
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
    g_tlkTable->flag1C = DAT_00AF1110;
    g_tlkTable->GetString(id, &tmp, 0);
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
    g_tlkTable->GetText(id, &tmp);
    std::wstring ret(tmp);
    return ret;
}
