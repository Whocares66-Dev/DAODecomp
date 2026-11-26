#include <windows.h>
#include "InputModes.h"  // verified class header (tools/adopt.py)
#include "GameMode.h"
#include "InputModes.h"
#include <GameModeExplore.h>

class GameModePartyPicker {
public:
    GameModePartyPicker(const GameModePartyPicker& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterMessageHandlers();
    virtual ~GameModePartyPicker();

    char pad0[0x1b0 - 0x04];
};

// Supply the omitted literal-constructor declaration at the end of the
// header's string fields, retaining the verified layout and all its members.

// The input mode names are the caller's temporaries (no /GS buffer cookie, as the original): inline helpers
// taking them by const reference (AGENTS.md's string rules).
__forceinline void DeactivateInputMode(int slotIndex, const ECBase::ECString& name)
{
    int slot = slotIndex;
    static_cast<InputModes*>(InputModes::Get())->Deactivate(&slot, name);
}


class GuiSystem {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vfA(); virtual void vfB();
    virtual void vfC(); virtual void vfD(); virtual void vfE(); virtual void vfF();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19(); virtual void vf1A(); virtual void vf1B();
    virtual void vf1C(); virtual void vf1D(); virtual void vf1E(); virtual void vf1F();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf2A(); virtual void vf2B();
    virtual void vf2C(); virtual void vf2D(); virtual void vf2E(); virtual void vf2F();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33();
    virtual void vf34(); virtual void vf35(); virtual void vf36(); virtual void vf37();
    virtual void vf38(); virtual void vf39(); virtual void vf3A(); virtual void vf3B();
    virtual void vf3C(); virtual void vf3D(); virtual void vf3E(); virtual void vf3F();
    virtual void vf40(); virtual void vf41();
};

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;


class GameModeDead : public GameMode {
public:
    void Leave(int arg);
};

#undef GetClassInfo
#undef RegisterClass

// The game's narrow-string constructor initializes a wstring in place.
class CombatInputName {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
    void FUN_004C4140(const char* text);
public:
    explicit CombatInputName(const char* text) { FUN_004C4140(text); }
    ~CombatInputName() { value()->~ECString(); }
    ECBase::ECString* value() { return reinterpret_cast<ECBase::ECString*>(storage); }
};


class GameModeCombat : public GameModeExplore {
public:
    void Enter();
};

// From src/GameModes/0x0076C6B0_GameModePartyPicker_Clone.cpp
// FUNCTION: 0x0076C6B0
void* GameModePartyPicker::Clone()
{
    return new GameModePartyPicker(*this);
}

// From src/GameModes/0x0076E2D0_GameModeDead_Leave.cpp
// FUNCTION: 0x0076E2D0
void GameModeDead::Leave(int arg)
{
    g_clientExoApp->guiSystem->vf41();
    g_clientExoApp->guiSystem->vf10();
    {
        DeactivateInputMode(0, L"GameModeDead");
    }
    GameMode::Leave(arg);
}

// From src/GameModes/0x0076E5B0_GameModeCombat_Enter.cpp
// FUNCTION: 0x0076E5B0
void GameModeCombat::Enter()
{
    GameModeExplore::Enter();
    CombatInputName name("GameModeCombat");
    int slot = 0;
    ((InputModes*)InputModes::Get())->Activate(&slot, *name.value());
}
