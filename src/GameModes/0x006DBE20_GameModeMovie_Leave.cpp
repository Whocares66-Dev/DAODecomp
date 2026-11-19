namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad0[7];
};
}

namespace GameModeController {
void RequestCameraReset();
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

class GameModeMovie : public GameMode {
public:
    void Leave(int arg);
};

// FUNCTION: 0x006DBE20
void GameModeMovie::Leave(int arg)
{
    GameModeController::RequestCameraReset();
    GameMode::Leave(arg);
    std::wstring name(L"GameModeMovie");
    arg = 0;
    ((InputModes*)InputModes::Get())->Deactivate(&arg, &name);
}
