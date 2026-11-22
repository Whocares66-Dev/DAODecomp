#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int size;
    int cap;
    int pad;
    wstring();
    ~wstring();
};
}

namespace ECBase {
namespace ECString {
void __cdecl Format(void* dest, unsigned short* format, ...);
}
}

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopObject(int* value);
    int StackPopString(std::wstring* out);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int SENDGAMEEVENTTORUNDB(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0064E4E0
int ScriptCommand::SENDGAMEEVENTTORUNDB(int, int argc)
{
    std::wstring w0;
    int v0, v1, v2, v3, v4;
    v3 = -1;
    v0 = -1;
    std::wstring wA;
    std::wstring wB;
    std::wstring wC;
    std::wstring wD;
    std::wstring wE;
    std::wstring wF;
    v1 = 0;
    v2 = 0;
    v4 = 0;
    if (!g_pVirtualMachine->StackPopInteger(&v1)) return -639;
    if (!g_pVirtualMachine->StackPopObject(&v3)) return -639;
    if (!g_pVirtualMachine->StackPopObject(&v0)) return -639;
    if (!g_pVirtualMachine->StackPopInteger(&v2)) return -639;
    if (!g_pVirtualMachine->StackPopInteger(&v4)) return -639;
    if (!g_pVirtualMachine->StackPopString(&wD)) return -639;
    if (!g_pVirtualMachine->StackPopString(&wE)) return -639;
    if (argc >= 8) {
        if (!g_pVirtualMachine->StackPopString(&wA)) return -639;
    } else {
        ECBase::ECString::Format(&wA, (unsigned short*)L"xE");
    }
    return 0;
}
