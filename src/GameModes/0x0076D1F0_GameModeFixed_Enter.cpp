// Candidate for 0x0076D1F0 GameModeFixed::Enter.

#include "InputModes.h"  // verified class header (tools/adopt.py)
// The verified string declaration omits the wide-literal construction entry.
// Reuse its layout and destruction, binding the omitted overload at 0x004C2480.
class FUN_004C2480 : public ECBase::ECString {
public:
    FUN_004C2480(const wchar_t* s);
};
#pragma comment(linker, "/alternatename:??0FUN_004C2480@@QAE@PB_W@Z=??0wstring@std@@QAE@PB_W@Z")

class GameMode {
public:
    void Enter();
};

class GameModeFixed : public GameMode {
public:
    void Enter();
};

// FUNCTION: 0x0076D1F0
void GameModeFixed::Enter()
{
    GameMode::Enter();
    FUN_004C2480 name(L"GameModeFixed");
    int slot = 0;
    ((InputModes*)InputModes::Get())->Activate(&slot, name);
}
