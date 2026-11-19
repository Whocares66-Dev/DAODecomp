namespace ECBase {
class ECString {
public:
    int pad[7];
    void Assign(const wchar_t* s);
};
}

extern const wchar_t DAT_00adef14[];

struct GameModeLoadingState {
    int pad0;
    unsigned char begun;
    char pad5[3];
    int unk8;
    int saveKind;
    ECBase::ECString copyToPath;
    int pad2C[7];
    ECBase::ECString moduleName;
    int gameLoadStep;
    unsigned char loadedFromSave;
    char pad69[3];
    int listSwapStep;
    int saveStep;
    int areaStep;
    void Begin();
};

// FUNCTION: 0x006C50B0
void GameModeLoadingState::Begin()
{
    if (this->begun == 0) {
        this->pad0 = 0;
        this->unk8 = 0;
        this->saveKind = 0;
        this->copyToPath.Assign(DAT_00adef14);
        this->moduleName.Assign(DAT_00adef14);
        this->listSwapStep = 0;
        this->gameLoadStep = 0;
        this->saveStep = 0;
        this->areaStep = 0;
        this->loadedFromSave = 0;
        this->begun = 1;
    }
}
