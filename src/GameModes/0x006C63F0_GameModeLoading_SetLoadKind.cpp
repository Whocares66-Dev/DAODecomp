// Candidate for 0x006C63F0 GameModeLoading::SetLoadKind.

struct Stub {
    void SetDword_0x64(int v);
    void SetDword_0x70(int v);
    void SetDword_0x6C(int v);
};

struct GameModeLoadingState {
    int pad0;
    bool begun;
    void Begin();
};

class GameModeLoading {
public:
    bool SetLoadKind(unsigned short kind);
    void SetScreen(int newScreen);
    bool UseWorldMapAsScreen();
    void BeginFade();

    char pad0[0x84];
    unsigned short loadKind;
    char pad1[0x130 - 0x86];
    GameModeLoadingState* state;
};

// FUNCTION: 0x006C63F0
bool GameModeLoading::SetLoadKind(unsigned short kind)
{
    loadKind = kind;
    switch (kind) {
    case 2:
    case 8:
        state->Begin();
        ((Stub*)state)->SetDword_0x64(1);
        SetScreen(0xe);
        return true;
    case 3:
        state->Begin();
        ((Stub*)state)->SetDword_0x70(1);
        SetScreen(0x24);
        return true;
    case 4:
        state->Begin();
        ((Stub*)state)->SetDword_0x6C(1);
        if (!UseWorldMapAsScreen()) {
            SetScreen(0xe);
        }
        break;
    case 5:
        state->Begin();
        ((Stub*)state)->SetDword_0x6C(1);
        if (!UseWorldMapAsScreen()) {
            SetScreen(0x21);
        }
        return true;
    case 6:
        BeginFade();
        return true;
    case 7:
        UseWorldMapAsScreen();
        state->Begin();
        return true;
    case 0:
    case 1:
        state->begun = false;
        return true;
    default:
        return false;
    }
    return true;
}
