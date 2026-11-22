#include <windows.h>
#define wstring VerifiedWString
#include "GUI/InvokeCallbackMessage.h"  // verified class header (tools/adopt.py)
#undef wstring

// Keep the caller's 28-byte string storage and out-of-line operations while
// using the verified string type at the message boundary.
namespace std {
class wstring : public VerifiedWString {
public:
    char padding[8];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    void reserve(unsigned int n);
    void append(void* p);
    void append(const wchar_t* p);
    void append(const wstring& p);
    void append(int n);
};
}

__forceinline std::VerifiedWString* PortraitArgument(const std::wstring& s)
{
    return const_cast<std::wstring*>(&s);
}

namespace Messages {
bool Send(void* param_1, void* param_2);
}

class CVirtualMachine {
public:
    int StackPopObject(void** out);
    int StackPopString(std::wstring* out);
    int StackPopInteger(int* out);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    int pad[0x158 / 4];
    void* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int DISPLAYPORTRAITMESSAGE(int, int);
};

// FUNCTION: 0x00661F40
int ScriptCommand::DISPLAYPORTRAITMESSAGE(int, int)
{
    void* obj = (void*)-1;
    std::wstring s;
    int n = 0xffffff;
    if (g_pVirtualMachine->StackPopObject((void**)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return -639;
    void* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        std::wstring text;
        text.reserve(10);
        text.append(obj);
        text.append(L" ");
        text.append(n);
        text.append(L" ");
        text.append(s);
        Messages::Send(&GUI::InvokeCallbackMessage(PortraitArgument(L"Portraits"), PortraitArgument(L"SharedLibrary.Portrait.DisplayPortraitMessage"), &text), gui);
    }
    return 0;
}





