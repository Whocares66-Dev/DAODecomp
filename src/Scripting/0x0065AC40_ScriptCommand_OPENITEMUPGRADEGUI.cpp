#include <windows.h>
#include "SetFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)

__forceinline void* operator new(unsigned int, void* storage, int) { return storage; }

template<class T> class LocalObject {
    int storage[sizeof(T) / sizeof(int)];
public:
    template<class A> __forceinline LocalObject(const A& arg) { new (storage, 0) T(arg); }
    __forceinline ~LocalObject() { get().T::~T(); }
    __forceinline T& get() { return *reinterpret_cast<T*>(storage); }
};

namespace Messages {
    int Send(void* param_1, void* param_2);
}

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
    LocalObject<std::wstring> name(L"ItemUpgrade");
    Messages::Send(&SetFullScreenGUIMessage(name.get()), GuiSystemOf(g_clientExoApp));
    return 0;
}
