#include <windows.h>
#include "SetFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)

inline void* operator new(unsigned int, void* p) { return p; }

template<class T> class StackObject {
    int storage[(sizeof(T) + sizeof(int) - 1) / sizeof(int)];
public:
    template<class U> StackObject(const U& value) { new (storage) T(value); }
    ~StackObject() { get().T::~T(); }
    T& get() { return *reinterpret_cast<T*>(storage); }
    T* operator&() { return reinterpret_cast<T*>(storage); }
};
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
    StackObject<std::wstring> name(L"TournamentScoreboard");
    Messages::Send(&SetFullScreenGUIMessage(name.get()), g_clientExoApp->GetGui());
    return 0;
}
