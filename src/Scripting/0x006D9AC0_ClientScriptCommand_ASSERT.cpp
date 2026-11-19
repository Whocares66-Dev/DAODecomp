#include <windows.h>

namespace std {
class wstring {
public:
    int unk0;
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    } storage;
    int unk14;
    unsigned capacity;
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& s);
    ~wstring();
    const wchar_t* c_str() const { return capacity >= 8 ? storage.ptr : storage.buf; }
};
}

namespace ECBase {
namespace ECString {
void __cdecl Format(void* dest, unsigned short* format, ...);
}
}

class CVirtualMachineScript {
public:
    char pad0[0x220];
    std::wstring name;
    char pad1[4];
};

class CVirtualMachine {
public:
    char pad0[0x64];
    int nestingLevel;
    CVirtualMachineScript scripts[1];
    int StackPopInteger(int* out);
    int StackPopString(std::wstring* out);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int ASSERT(int commandId, int argumentCount);
};

// FUNCTION: 0x006D9AC0
int ClientScriptCommand::ASSERT(int commandId, int argumentCount)
{
    std::wstring message;
    int line;
    if (g_VirtualMachine->StackPopInteger(&line) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&message) == 0)
        return -0x27f;
    CVirtualMachineScript* script = &g_VirtualMachine->scripts[g_VirtualMachine->nestingLevel];
    std::wstring source(script != 0 ? script->name : std::wstring(L""));
    ECBase::ECString::Format(&message, (unsigned short*)L"SCRIPT ASSERT (%s.nsc):%s",
                             source.c_str(), message.c_str());
    return 0;
}
