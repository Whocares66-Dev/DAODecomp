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
    int StackPopObject(unsigned int* out);
    int StackPopString(std::wstring* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CItemPossessor {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual int unk0C(std::wstring* tag);
};

class CClientExoApp {
public:
    CItemPossessor* GetItemPossessorById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int RANDOM(int, int);
    int SETCOMMANDFLOAT(int, int);
    int COUNTITEMSBYTAG(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00666210
int ScriptCommand::COUNTITEMSBYTAG(int, int)
{
    unsigned int id;
    int value;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    std::wstring tag;
    value = 0;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return -639;
    CItemPossessor* p = g_clientExoApp->GetItemPossessorById(id);
    if (p != 0)
        value = p->unk0C(&tag);
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    return 0;
}
