// Candidate for 0x006DBDA0 GameModeMovie::Enter.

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

class GameModeMovie : public GameMode {
public:
    void Enter();
};

// FUNCTION: 0x006DBDA0
void GameModeMovie::Enter()
{
    GameMode::Enter();
    std::wstring name(L"GameModeMovie");
    int slot = 0;
    ((InputModes*)InputModes::Get())->Activate(&slot, &name);
}
