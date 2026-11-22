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
inline void* operator new(unsigned int, void* p) { return p; }
class LocalWString {
    unsigned int storage[sizeof(std::wstring) / sizeof(unsigned int)];
public:
    __forceinline LocalWString(const wchar_t* text) { new (storage) std::wstring(text); }
    __forceinline ~LocalWString() { reinterpret_cast<std::wstring*>(storage)->~wstring(); }
    __forceinline operator const std::wstring&() const { return *reinterpret_cast<const std::wstring*>(storage); }
};

// FUNCTION: 0x006630D0
int ScriptCommand::SHOWCHAMPIONSHIPSCOREBOARDGUI(int, int)
{
    LocalWString name(L"ChampionshipScoreboard");
    Messages::Send(SetFullScreenGUIMessage(name), GetGui());
    return 0;
}
