namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class EclipseGame {
public:
    static EclipseGame* Get();
    char pad0[0x1ee];
    bool unk1EE;
};

// 0x00401F30: a 6-byte thunk to EclipseGame::Get at 0x00402CA0 (the library gives the same name to both
// addresses, so the call site that goes through the thunk is declared as the unnamed function it is).
EclipseGame* FUN_00401F30();

class Stub {
public:
    bool GetByte_0x270();
};

class InputModes {
public:
    static InputModes* Get();
    void Push(std::wstring* name);
};

namespace Console {
class Console {
public:
    static void* Get();
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC(unsigned short key);
};
}

extern unsigned short DAT_00AF02C0;

class GameModeController {
public:
    char pad0[0xd8 - 0x10];
    bool HandleMessage_OpenConsoleMessage(void* msg);
};

// FUNCTION: 0x006401A0
bool GameModeController::HandleMessage_OpenConsoleMessage(void* msg) {
    if (EclipseGame::Get() != 0) {
        if (reinterpret_cast<Stub*>(EclipseGame::Get())->GetByte_0x270() == false) {
            return true;
        }
    }
    {
        std::wstring name(L"Console");
        InputModes::Get()->Push(&name);
    }
    FUN_00401F30()->unk1EE = true;
    static_cast<Console::Console*>(Console::Console::Get())->vfC(DAT_00AF02C0);
    return true;
}
