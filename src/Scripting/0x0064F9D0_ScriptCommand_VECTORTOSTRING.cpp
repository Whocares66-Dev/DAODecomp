#include <windows.h>

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
private:
    wchar_t bx[8];
    int size;
    int capacity;
    int extra;
};
}

namespace ECBase {
class ECString {
public:
    static void Format(void* dest, const wchar_t* format, ...);
};
}

class CVirtualMachine {
public:
    int StackPopVector(float* v);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int VECTORTOSTRING(int, int);
};

__declspec(align(16)) struct Vec4f {
    float v[3];
};

// FUNCTION: 0x0064F9D0
int ScriptCommand::VECTORTOSTRING(int, int)
{
    Vec4f vec;
    vec.v[0] = 0.0;
    vec.v[1] = 0.0;
    vec.v[2] = 0.0;
    std::wstring s;
    if (g_pVirtualMachine->StackPopVector(vec.v) == 0)
        return -0x27f;
    ECBase::ECString::Format(&s, L"%f %f %f", vec.v[0], vec.v[1], vec.v[2]);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return -0x27e;
    return 0;
}
