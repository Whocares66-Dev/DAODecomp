#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* out);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_pVirtualMachine;
extern wchar_t DAT_00adee0c[];

namespace ECBase { class ECString; }
class String : public std::wstring {
public:
    ECBase::ECString ToLowerAscii();
};

namespace ECBase {
class ECString : public String {
public:
    String Trim(const wchar_t* chars);
    unsigned int Crc32();
};
}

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
    virtual void GetStringByRowId(int row, unsigned int hash, std::wstring* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
    C2DASource* FindTableByName(std::wstring* name);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
};

extern CRules* g_rules;

class ScriptCommand {
public:
    int GETM2DASTRING(int, int argc);
    int unk0;
    int mode;
};

// FUNCTION: 0x00653EF0
int ScriptCommand::GETM2DASTRING(int, int argc)
{
    std::wstring columnName;
    std::wstring result;
    int handle = -1;
    std::wstring tableName;
    int row;
    if (g_pVirtualMachine->StackPopInteger(&handle) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&columnName) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&row) == 0)
        return -639;
    if (argc > 3) {
        if (g_pVirtualMachine->StackPopString(&tableName) == 0)
            return -639;
    }
    if (g_rules != 0) {
        C2DASource* table;
        if (handle != -1) {
            GdaStore* store = g_rules->gdaStore;
            table = store->FindTable(handle);
        } else {
            GdaStore* store = g_rules->gdaStore;
            table = store->FindTableByName(&tableName);
        }
        if (table != 0) {
            table->GetStringByRowId(row, ((ECBase::ECString*)&columnName)->Trim(DAT_00adee0c).ToLowerAscii().Crc32(), &result);
        }
    }
    if (g_pVirtualMachine->StackPushString(&result) == 0)
        return -638;
    return 0;
}
