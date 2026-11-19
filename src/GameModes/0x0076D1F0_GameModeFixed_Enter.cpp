// Candidate for 0x0076D1F0 GameModeFixed::Enter.

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad0[7];
};
}

class GameMode {
public:
    void Enter();
};

class InputModes {
public:
    static void* Get();
    void Activate(int* slot, std::wstring* name);
};

class GameModeFixed : public GameMode {
public:
    void Enter();
};

// FUNCTION: 0x0076D1F0
void GameModeFixed::Enter()
{
    GameMode::Enter();
    std::wstring name(L"GameModeFixed");
    int slot = 0;
    ((InputModes*)InputModes::Get())->Activate(&slot, &name);
}
