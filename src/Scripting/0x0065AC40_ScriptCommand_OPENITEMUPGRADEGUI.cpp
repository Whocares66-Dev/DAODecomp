#include <windows.h>

namespace std {
    struct wstring {
        int pad[7];
        wstring(const wchar_t* s);
        ~wstring();
    };
}

class SetFullScreenGUIMessage {
public:
    SetFullScreenGUIMessage(const std::wstring& n);
    int pad[8];
    ~SetFullScreenGUIMessage();
};

class Messages {
public:
    static int Send(void* param_1, void* param_2);
};

class CClientExoApp {
public:
    char pad0[0x158];
    void* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

__forceinline void* GuiSystemOf(CClientExoApp* app) { return app->guiSystem; }

class ScriptCommand {
public:
    int OPENITEMUPGRADEGUI(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065AC40
int ScriptCommand::OPENITEMUPGRADEGUI(int, int)
{
    std::wstring name(L"ItemUpgrade");
    Messages::Send(&SetFullScreenGUIMessage(name), GuiSystemOf(g_clientExoApp));
    return 0;
}
