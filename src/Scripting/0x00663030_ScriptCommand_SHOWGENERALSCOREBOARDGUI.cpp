#include <windows.h>

#include "SetFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)

struct StorageTag {};
__forceinline void* operator new(size_t, void* storage, StorageTag) throw() { return storage; }

template<class T>
class ScopedStorage {
    void* storage[(sizeof(T) + sizeof(void*) - 1) / sizeof(void*)];
public:
    template<class U> __forceinline ScopedStorage(const U& value) {
        new (storage, StorageTag()) T(value);
    }
    __forceinline ~ScopedStorage() { get().T::~T(); }
    __forceinline T& get() { return *reinterpret_cast<T*>(storage); }
};
namespace Messages {
    bool Send(void* param_1, void* param_2);
}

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
    ScopedStorage<ECBase::ECString> name(L"GeneralScoreboard");
    Messages::Send(&SetFullScreenGUIMessage(name.get()), g_clientExoApp->GetGui());
    return 0;
}
