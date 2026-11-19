namespace std {
class wstring {
public:
    int pad0;
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    } u;
    unsigned int size;
    unsigned int res;
    wstring(const wchar_t* s);
    ~wstring();
};
}

class HideGUIScreenMessage {
public:
    virtual void GetType();
    ~HideGUIScreenMessage();
    std::wstring screenNameStr;
    HideGUIScreenMessage(const std::wstring& screenName);
};

class Messages {
public:
    static bool Send(void* param_1, void* param_2);
};

class CClientExoApp {
public:
    char pad0[0x114];
    void* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

class ScriptBackend {
public:
    static void ForScript_ClosePrimaryWorldMap();
};

// FUNCTION: 0x006FFFF0
void ScriptBackend::ForScript_ClosePrimaryWorldMap()
{
    HideGUIScreenMessage msg(L"WorldMap");
    void* mode = g_clientExoApp->gameModeController;
    Messages::Send(&msg, mode);
}
