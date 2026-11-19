// Candidate for 0x0076D270 GameModeFixed::Leave.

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
    void Leave(int arg);
};

class InputModes {
public:
    static void* Get();
    void Deactivate(int* slot, std::wstring* name);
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
