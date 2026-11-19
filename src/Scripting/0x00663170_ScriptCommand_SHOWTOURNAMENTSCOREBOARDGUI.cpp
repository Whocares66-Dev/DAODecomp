#include <windows.h>

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

class SetFullScreenGUIMessage {
public:
    SetFullScreenGUIMessage(const std::wstring& n);
    ~SetFullScreenGUIMessage();
    SetFullScreenGUIMessage* operator&() { return this; }
    int pad[8];
};

class Stub {
public:
    void DestroyMessage_WString_0x4();
};

inline SetFullScreenGUIMessage::~SetFullScreenGUIMessage()
{
    reinterpret_cast<Stub*>(this)->DestroyMessage_WString_0x4();
}

class CClientExoApp {
public:
    char pad0[0x158];
    void* guiSystem;
    __forceinline void* GetGui() { return guiSystem; }
};

extern CClientExoApp* g_clientExoApp;

namespace Messages {
bool Send(void* param_1, void* param_2);

}

class ScriptCommand {
public:
    int SHOWTOURNAMENTSCOREBOARDGUI(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00663170
int ScriptCommand::SHOWTOURNAMENTSCOREBOARDGUI(int, int)
{
    std::wstring name(L"TournamentScoreboard");
    Messages::Send(&SetFullScreenGUIMessage(name), g_clientExoApp->GetGui());
    return 0;
}
