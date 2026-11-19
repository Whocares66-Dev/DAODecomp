namespace std {
struct wstring {
    int pad[7];
    ~wstring();
};
}

struct GameModeLoadingState {
    int failCode;
    unsigned char begun;
    char pad5[3];
    int saveSlot;
    int saveKind;
    std::wstring copyToPath;
    std::wstring saveName;
    std::wstring moduleName;
    int gameLoadStep;
    unsigned char loadedFromSave;
    char pad69[3];
    int listSwapStep;
    int saveStep;
    int areaStep;
    ~GameModeLoadingState();
};

// FUNCTION: 0x006C5170
GameModeLoadingState::~GameModeLoadingState()
{
}
