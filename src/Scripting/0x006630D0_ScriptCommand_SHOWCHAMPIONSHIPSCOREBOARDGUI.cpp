struct GuiSystem;
namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class SetFullScreenGUIMessage {
public:
    int pad[7];
    SetFullScreenGUIMessage(const std::wstring& n);
    virtual ~SetFullScreenGUIMessage();
};

namespace Messages {
bool Send(const SetFullScreenGUIMessage& m, struct GuiSystem* param_2);
}

struct CClientExoApp {
    int pad0[0x158 / 4];
    struct GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

static __forceinline GuiSystem* GetGui() { return g_clientExoApp->guiSystem; }

class ScriptCommand {
public:
    int SHOWCHAMPIONSHIPSCOREBOARDGUI(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x006630D0
int ScriptCommand::SHOWCHAMPIONSHIPSCOREBOARDGUI(int, int)
{
    std::wstring name(L"ChampionshipScoreboard");
    Messages::Send(SetFullScreenGUIMessage(name), GetGui());
    return 0;
}
