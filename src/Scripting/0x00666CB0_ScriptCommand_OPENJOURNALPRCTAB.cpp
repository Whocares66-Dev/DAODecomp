#include <windows.h>
#include "GUI/GoToJournalPRCTabMessage.h"  // verified class header (tools/adopt.py)

// The shared string declaration is opaque; reserve its 28-byte runtime storage.
__forceinline void* operator new(unsigned int, void* storage, int) { return storage; }
template<class T, unsigned int Size> class LocalObject {
    wchar_t storage[Size / sizeof(wchar_t)];
public:
    __forceinline LocalObject() { new (storage, 0) T(); }
    __forceinline ~LocalObject() { get().T::~T(); }
    __forceinline T& get() { return *reinterpret_cast<T*>(storage); }
};
struct StringAssignment {
    std::wstring& FUN_004C2AB0(const std::wstring& other);
};
struct MessageDestruction {
    void FUN_00722970();
};
template<> __forceinline LocalObject<GUI::GoToJournalPRCTabMessage, 32>::~LocalObject() {
    reinterpret_cast<MessageDestruction*>(&get())->FUN_00722970();
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    char pad0[0x158];
    void* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

namespace Messages {
bool Send(void* param_1, void* param_2);
}

class ScriptCommand {
public:
    int OPENJOURNALPRCTAB(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00666CB0
int ScriptCommand::OPENJOURNALPRCTAB(int, int count)
{
    LocalObject<std::wstring, 28> text;
    if (0 < count) {
        if (g_pVirtualMachine->StackPopString(&text.get()) == 0)
            return 0xfffffd81;
    }
    LocalObject<GUI::GoToJournalPRCTabMessage, 32> msg;
    reinterpret_cast<StringAssignment*>(&msg.get().name)->FUN_004C2AB0(text.get());
    void* gui = g_clientExoApp->guiSystem;
    Messages::Send(&msg.get(), gui);
    return 0;
}
