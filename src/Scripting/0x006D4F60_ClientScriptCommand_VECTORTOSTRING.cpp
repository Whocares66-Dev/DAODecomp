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

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int VECTORTOSTRING(int commandId, int argumentCount);
};

__declspec(align(16)) struct Vec4f {
    float v[3];
};

// FUNCTION: 0x006D4F60
int ClientScriptCommand::VECTORTOSTRING(int commandId, int argumentCount)
{
    Vec4f vec;
    vec.v[0] = 0.0;
    vec.v[1] = 0.0;
    vec.v[2] = 0.0;
    std::wstring s;
    if (g_VirtualMachine->StackPopVector(vec.v) == 0)
        return -0x27f;
    ECBase::ECString::Format(&s, L"%f, %f, %f", vec.v[0], vec.v[1], vec.v[2]);
    if (g_VirtualMachine->StackPushString(&s) == 0)
        return -0x27e;
    return 0;
}
