#include <windows.h>

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& s);
};
}

namespace GUI {
class PrintToLogWindowMessage {
public:
    int pad[16];
    PrintToLogWindowMessage(const std::wstring& text, const std::wstring& logType, bool flag);
    ~PrintToLogWindowMessage();
};
}


namespace Messages {
bool Send(void* param_1, void* param_2);
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* s);
};

extern CVirtualMachine* g_VirtualMachine;

class CClientExoAppData {
public:
    char pad[0x158];
    void* guiSystem; __forceinline void* GetGUI() { return guiSystem; }
};

class CClientExoApp {
public:
    CClientExoAppData CClientExoApp_data;
};

extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int PRINTTOLOGWINDOW(int id, int nArgs);
};

// FUNCTION: 0x006D4230
int ClientScriptCommand::PRINTTOLOGWINDOW(int id, int nArgs)
{
    std::wstring text;
    if (g_VirtualMachine->StackPopString(&text) == 0)
        return -0x27f;
    std::wstring logType;
    if (nArgs >= 2) {
        if (g_VirtualMachine->StackPopString(&logType) == 0)
            return -0x27f;
    }
    Messages::Send(&GUI::PrintToLogWindowMessage(text, logType, true), g_clientExoApp->CClientExoApp_data.GetGUI());
    return 0;
}
