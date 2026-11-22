#include <windows.h>
#include "CRules.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

// Keep the verified string layout and the game's out-of-line lifetime routines.
class StringTemporary {
    wchar_t storage[sizeof(std::wstring) / sizeof(wchar_t)];
    void FUN_004C0D90();
    void FUN_004C0DB0();
public:
    StringTemporary() { FUN_004C0D90(); }
    ~StringTemporary() { FUN_004C0DB0(); }
};
typedef StringTemporary (ECBase::ECString::*TrimWithGameLifetime)(void*);
class String {
public:
    StringTemporary ToLowerAscii();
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
    StringTemporary popped;
    StringTemporary result;
    int tableId;
    int rowId;
    tableId = -1;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString((std::wstring*)&popped) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&rowId) == 0)
        return -0x27f;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTable(tableId);
    if (table != 0) {
        table->GetStringByRowId(rowId, ((ECBase::ECString*)&((String*)&(((ECBase::ECString*)&popped)->*reinterpret_cast<TrimWithGameLifetime>(&ECBase::ECString::Trim))(DAT_00adee0c))->ToLowerAscii())->Crc32(), &result);
    }
    if (g_VirtualMachine->StackPushString((std::wstring*)&result) == 0)
        return -0x27e;
    return 0;
}

