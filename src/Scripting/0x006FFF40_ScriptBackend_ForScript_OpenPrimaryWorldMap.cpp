namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class CClientExoApp {
public:
    char pad0[0x114];
    void* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

class Messages {
public:
    static bool Send(void* param_1, void* param_2);
};

class SetFullScreenGUIMessage {
public:
    char pad0[0x20];
    SetFullScreenGUIMessage(const std::wstring& n);
    ~SetFullScreenGUIMessage();
};

class ScriptBackend {
public:
    int pad0[1];
    void ForScript_OpenPrimaryWorldMap();
};

// FUNCTION: 0x006FFF40
void ScriptBackend::ForScript_OpenPrimaryWorldMap()
{
    SetFullScreenGUIMessage msg(L"WorldMap");
    void* mode = g_clientExoApp->gameModeController;
    Messages::Send(&msg, mode);
}
