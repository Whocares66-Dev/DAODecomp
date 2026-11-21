#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class String;
namespace ECBase {
class ECString : public std::wstring {
public:
    String Trim(const wchar_t* chars);
    unsigned int Crc32();
};
}
class String : public ECBase::ECString {
public:
    ECBase::ECString ToLowerAscii();
};

class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void GetStringByRowId(int rowId, unsigned int hash, std::wstring* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
    void* FindTableByName(void* name);
};

class CRulesData {
public:
    int unk0;
    GdaStore* gdaStore;
};

class CRules {
public:
    CRulesData CRules_data;
};

extern CRules* g_rules;
extern wchar_t DAT_00adee0c;

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* out);
    int StackPushResource(std::wstring* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETM2DARESOURCE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00654150
int ScriptCommand::GETM2DARESOURCE(int, int argc)
{
    std::wstring column;
    std::wstring result;
    int tableId = -1;
    std::wstring name;
    int row;
    if (g_pVirtualMachine->StackPopInteger(&tableId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&column) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&row) == 0)
        return -639;
    if (argc > 3) {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return -639;
    }
    C2DASource* table;
    if (tableId != -1)
        table = g_rules->CRules_data.gdaStore->FindTable(tableId);
    else
        { CRules* rules = g_rules; GdaStore* store = rules->CRules_data.gdaStore; table = (C2DASource*)store->FindTableByName(&name); }
    if (table != 0) {
        unsigned int hash = ((ECBase::ECString*)&column)->Trim(&DAT_00adee0c).ToLowerAscii().Crc32();
        table->GetStringByRowId(row, hash, &result);
    }
    if (g_pVirtualMachine->StackPushResource(&result) == 0)
        return -638;
    return 0;
}
