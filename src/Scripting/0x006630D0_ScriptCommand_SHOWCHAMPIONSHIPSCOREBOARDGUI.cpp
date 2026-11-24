#include "SetFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)
struct GuiSystem;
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

// Integer-aligned storage preserves the original stack allocation with this compiler.
class LocalWString {
    unsigned int storage[sizeof(ECBase::ECString) / sizeof(unsigned int)];
public:
    __forceinline LocalWString(const wchar_t* text) { reinterpret_cast<ECBase::ECString*>(storage)->ECBase::ECString::ECString(text); }
    __forceinline ~LocalWString() { reinterpret_cast<ECBase::ECString*>(storage)->~ECString(); }
    __forceinline operator const ECBase::ECString&() const { return *reinterpret_cast<const ECBase::ECString*>(storage); }
};

// FUNCTION: 0x006630D0
int ScriptCommand::SHOWCHAMPIONSHIPSCOREBOARDGUI(int, int)
{
    LocalWString name(L"ChampionshipScoreboard");
    Messages::Send(SetFullScreenGUIMessage(name), GetGui());
    return 0;
}
