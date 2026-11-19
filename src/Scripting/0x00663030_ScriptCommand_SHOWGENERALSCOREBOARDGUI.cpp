#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class SetFullScreenGUIMessage {
public:
    SetFullScreenGUIMessage(const std::wstring& n);
    ~SetFullScreenGUIMessage();
    int pad[8];
};

class Messages {
public:
    static bool Send(void* param_1, void* param_2);
};

struct CClientExoApp {
    char* pad0[0x158 / 4];
    void* guiSystem;
    __forceinline void* GetGui() { return guiSystem; }
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SHOWGENERALSCOREBOARDGUI(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00663030
int ScriptCommand::SHOWGENERALSCOREBOARDGUI(int, int)
{
    std::wstring name(L"GeneralScoreboard");
    Messages::Send(&SetFullScreenGUIMessage(name), g_clientExoApp->GetGui());
    return 0;
}
