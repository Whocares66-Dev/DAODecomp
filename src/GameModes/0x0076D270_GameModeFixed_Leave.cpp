// Candidate for 0x0076D270 GameModeFixed::Leave.

// Use the verified string layout while retaining the out-of-line literal
// constructor and destructor used by this function.
#define wstring InputModesWString
#include "InputModes.h"  // verified class header (tools/adopt.py)
#undef wstring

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
        std::wstring name(L"GameModeFixed");
        int slot = 0;
        ((InputModes*)InputModes::Get())->Deactivate(&slot, &name);
    }
    GameMode::Leave(arg);
}
