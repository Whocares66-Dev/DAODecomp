#include <windows.h>

namespace std {
class wstring {
public:
    int unk0;
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    } storage;
    int size;
    unsigned capacity;
    wstring();
    ~wstring();
    const wchar_t* c_str() const {
        const wchar_t* p = storage.ptr;
        if (capacity < 8)
            p = storage.buf;
        return p;
    }
};
}

namespace ECBase {
namespace ECString {
void __cdecl Format(void* dest, const wchar_t* format, ...);
}
}

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopFloat(float* value);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int FLOATTOSTRING(int, int);
};

// FUNCTION: 0x00669100
int ScriptCommand::FLOATTOSTRING(int, int)
{
    std::wstring fmt;
    std::wstring out;
    float f;
    int width;
    int prec;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&width) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&prec) == 0)
        return -639;
    if (width <= 0x12) {
        if (width < 0)
            width = 0;
    } else {
        width = 0x12;
    }
    if (prec <= 9) {
        if (prec < 0)
            prec = 0;
    } else {
        prec = 9;
    }
    if (width >= 10)
        ECBase::ECString::Format(&fmt, L"%%%2d.%02df", width, prec);
    else
        ECBase::ECString::Format(&fmt, L"%%%1d.%02df", width, prec);
    ECBase::ECString::Format(&out, fmt.c_str(), (double)f);
    if (g_pVirtualMachine->StackPushString(&out) == 0)
        return -638;
    return 0;
}
