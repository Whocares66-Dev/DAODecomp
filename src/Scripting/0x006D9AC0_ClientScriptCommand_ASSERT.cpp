#include <windows.h>
#include "CVirtualMachineScript.h"  // verified class header (tools/adopt.py)

// The verified header provides the opaque string storage. Declare the missing
// operations under the corresponding standard basic_string name.
namespace std {
template<class T> class basic_string : public wstring {
public:
    wchar_t gsBuffer[0];
    basic_string();
    basic_string(const wchar_t* s);
    basic_string(const basic_string& s);
    ~basic_string();
    const wchar_t* c_str() const {
        return (unsigned)pad[6] >= 8 ? (const wchar_t*)pad[1] : (const wchar_t*)&pad[1];
    }
};
}

namespace ECBase {
namespace ECString {
void __cdecl Format(void* dest, unsigned short* format, ...);
}
}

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
    std::basic_string<wchar_t> message;
    int line;
    if (g_VirtualMachine->StackPopInteger(&line) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&message) == 0)
        return -0x27f;
    CVirtualMachineScript* script = &g_VirtualMachine->scripts[g_VirtualMachine->nestingLevel];
    std::basic_string<wchar_t> source(script != 0 ? (const std::basic_string<wchar_t>&)script->name : std::basic_string<wchar_t>(L""));
    ECBase::ECString::Format(&message, (unsigned short*)L"SCRIPT ASSERT (%s.nsc):%s",
                             source.c_str(), message.c_str());
    return 0;
}
