#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
    void operator=(const wstring& other);
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    char pad0[0x158];
    void* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

namespace Messages {
bool Send(void* param_1, void* param_2);
}

namespace GUI {
class GoToJournalPRCTabMessage {
public:
    GoToJournalPRCTabMessage();
    ~GoToJournalPRCTabMessage();
    int unk0;
    std::wstring str;
};
}

class ScriptCommand {
public:
    int OPENJOURNALPRCTAB(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00666CB0
int ScriptCommand::OPENJOURNALPRCTAB(int, int count)
{
    std::wstring text;
    if (0 < count) {
        if (g_pVirtualMachine->StackPopString(&text) == 0)
            return 0xfffffd81;
    }
    GUI::GoToJournalPRCTabMessage msg;
    msg.str = text;
    void* gui = g_clientExoApp->guiSystem;
    Messages::Send(&msg, gui);
    return 0;
}
