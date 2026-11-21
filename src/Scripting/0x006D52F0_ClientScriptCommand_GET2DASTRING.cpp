#include <windows.h>

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    wstring(int) {}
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
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void GetStringByRowId(int rowId, unsigned int crc, std::wstring* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
};
extern CRules* g_rules;

class CVirtualMachine {
public:
    int StackPopInteger(int* out);
    int StackPopString(std::wstring* out);
    int StackPushString(std::wstring* s);
};
extern CVirtualMachine* g_VirtualMachine;
extern wchar_t DAT_00adee0c[];

class ClientScriptCommand {
public:
    int GET2DASTRING(int commandId, int argumentCount);
};

typedef void (__thiscall *GetStringFn)(void* self, int rowId, unsigned int crc, std::wstring* out);

// FUNCTION: 0x006D52F0
int ClientScriptCommand::GET2DASTRING(int commandId, int argumentCount)
{
    std::wstring popped;
    std::wstring result;
    int tableId;
    int rowId;
    tableId = -1;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&popped) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&rowId) == 0)
        return -0x27f;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTable(tableId);
    if (table != 0) {
        table->GetStringByRowId(rowId, ((ECBase::ECString*)&popped)->Trim(DAT_00adee0c).ToLowerAscii().Crc32(), &result);
    }
    if (g_VirtualMachine->StackPushString(&result) == 0)
        return -0x27e;
    return 0;
}

