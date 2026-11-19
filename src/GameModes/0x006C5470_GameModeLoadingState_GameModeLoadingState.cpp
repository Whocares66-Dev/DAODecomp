namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    int pad[7];
    void Assign(const wchar_t* s);
};
}

extern const wchar_t DAT_00adef14[];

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
    GameModeLoadingState();
    ~GameModeLoadingState();
};

// FUNCTION: 0x006C5470
GameModeLoadingState::GameModeLoadingState() : begun(0)
{
    this->failCode = 0;
    this->saveSlot = 0;
    this->saveKind = 0;
    ((ECBase::ECString*)&this->copyToPath)->Assign(DAT_00adef14);
    ((ECBase::ECString*)&this->moduleName)->Assign(DAT_00adef14);
    this->listSwapStep = 0;
    this->gameLoadStep = 0;
    this->saveStep = 0;
    this->areaStep = 0;
    this->loadedFromSave = 0;
}
