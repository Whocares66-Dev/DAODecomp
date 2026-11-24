// Candidate for 0x00694730 GameMode::UpdateInputContext. Check: python tools/daocheck.py <this file>

#include <windows.h>
#include "InputModes.h"  // verified class header (tools/adopt.py)

// The verified string declaration does not expose the wide-literal constructor.
#pragma warning(disable: 4483)
extern "C" void __cdecl __identifier("??0wstring@std@@QAE@PB_W@Z")(void*, const wchar_t*);
typedef void (__thiscall *WideStringLiteralCtor)(void*, const wchar_t*);
class InputContextName {
public:
    __forceinline InputContextName(const wchar_t* s) {
        reinterpret_cast<WideStringLiteralCtor>(&__identifier("??0wstring@std@@QAE@PB_W@Z"))(storage, s);
    }
    __forceinline ~InputContextName() { get()->~ECString(); }
    __forceinline ECBase::ECString* get() { return reinterpret_cast<ECBase::ECString*>(storage); }
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
};

class GuiSystem {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual unsigned char IsCursorOverGUI();
};

class ClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};

extern ClientExoApp* g_clientExoApp;

class GameMode {
public:
    virtual void UpdateInputContext();
    virtual ~GameMode();
};

// FUNCTION: 0x00694730
void GameMode::UpdateInputContext()
{
    if (g_clientExoApp->guiSystem->IsCursorOverGUI() != 0) {
        InputContextName name(L"CursorOverGUI");
        int slot = 2;
        static_cast<InputModes*>(InputModes::Get())->Activate(&slot, *name.get());
    } else {
        InputContextName name(L"CursorOverGUI");
        int slot = 2;
        static_cast<InputModes*>(InputModes::Get())->Deactivate(&slot, *name.get());
    }
}
