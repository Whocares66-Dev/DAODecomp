// Candidate for 0x0076E5B0 GameModeCombat::Enter. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring(const char* s);
    ~wstring();
    int pad0[7];
};
}

class InputModes {
public:
    static void* Get();
    void Activate(int* slot, std::wstring* name);
};

class GameModeExplore {
public:
    void Enter();
};

class GameModeCombat : public GameModeExplore {
public:
    void Enter();
};

// FUNCTION: 0x0076E5B0
void GameModeCombat::Enter()
{
    GameModeExplore::Enter();
    std::wstring name("GameModeCombat");
    int slot = 0;
    ((InputModes*)InputModes::Get())->Activate(&slot, &name);
}
