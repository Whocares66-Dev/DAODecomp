// Candidate for 0x0076D270 GameModeFixed::Leave.

// Use the verified string layout while retaining the out-of-line literal
// constructor and destructor used by this function.
#include "InputModes.h"  // verified class header (tools/adopt.py)

// The input mode names are the caller's temporaries (no /GS buffer cookie, as the original): inline helpers
// taking them by const reference (AGENTS.md's string rules).
__forceinline void DeactivateInputMode(int slotIndex, const ECBase::ECString& name)
{
    int slot = slotIndex;
    static_cast<InputModes*>(InputModes::Get())->Deactivate(&slot, name);
}


namespace std {
class wstring : public InputModesWString {
public:
    wstring(const wchar_t* s);
    ~wstring();
};
}

class GameMode {
public:
    void Leave(int arg);
};

class GameModeFixed : public GameMode {
public:
    void Leave(int arg);
};

// FUNCTION: 0x0076D270
void GameModeFixed::Leave(int arg)
{
    {
        DeactivateInputMode(0, L"GameModeFixed");
    }
    GameMode::Leave(arg);
}
