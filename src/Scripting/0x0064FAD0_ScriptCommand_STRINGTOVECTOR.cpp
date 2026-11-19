#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring(const wchar_t* s);
    wstring();
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    static void __cdecl Format(void* dest, unsigned short* format, ...);
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* value);
    int StackPushVector(float* v);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int STRINGTOVECTOR(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0064FAD0
int ScriptCommand::STRINGTOVECTOR(int, int)
{
    __declspec(align(16)) float v[4];
    std::wstring s;
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    ECBase::ECString::Format(&s, (unsigned short*)L"%f %f %f", &v[0], &v[1], &v[2]);
    if (g_pVirtualMachine->StackPushVector(v) == 0)
        return -638;
    return 0;
}
