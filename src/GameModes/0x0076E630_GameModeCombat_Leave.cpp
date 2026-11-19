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
    void Deactivate(int* slot, std::wstring* name);
};

class GameModeExplore {
public:
    void Leave(int arg);
};

class GameModeCombat : public GameModeExplore {
public:
    void Leave(int arg);
};

// FUNCTION: 0x0076E630
void GameModeCombat::Leave(int arg)
{
    {
        std::wstring name("GameModeCombat");
        int slot = 0;
        ((InputModes*)InputModes::Get())->Deactivate(&slot, &name);
    }
    GameModeExplore::Leave(arg);
}
