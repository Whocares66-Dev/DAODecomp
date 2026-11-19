#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class CTlkTable {
public:
    int pad0[7];
    unsigned char unk1C;
    void GetString(int id, std::wstring* out, int flag);
};

extern CTlkTable* g_tlkTable;
extern unsigned char DAT_00AF1110;
extern unsigned char DAT_00AF1111;

class ScriptCommand {
public:
    int GETTLKTABLESTRING(int, int);
    int unk0;
    int mode;
};

static __forceinline void SetTlkFlagAndGet(CTlkTable* t, unsigned char flag, int id, std::wstring* out)
{
    t->unk1C = flag;
    t->GetString(id, out, 0);
}

// FUNCTION: 0x00654B50
int ScriptCommand::GETTLKTABLESTRING(int, int)
{
    std::wstring s1;
    std::wstring s2;
    int flag;
    int id;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    if (flag != DAT_00AF1110 && flag != DAT_00AF1111)
        flag = DAT_00AF1110;
    SetTlkFlagAndGet(g_tlkTable, (unsigned char)flag, id, &s1);
    s2 = s1;
    if (g_pVirtualMachine->StackPushString(&s2) == 0)
        return -638;
    return 0;
}
