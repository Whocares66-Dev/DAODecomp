namespace ECBase {
class ECString {
public:
    int pad[7];
    void Assign(const wchar_t* s);
};
}

class GameModeLoadingData {
public:
    int pad0[2];
    bool unk8;
    ECBase::ECString moduleName;   // +0xC
    int pad1[19];
    ECBase::ECString unk74;        // +0x74
    int pad2[16];
    int saveSlot;                  // +0xD0
    int saveKind;                  // +0xD4
    ECBase::ECString copyToPath;   // +0xD8
    ECBase::ECString saveName;     // +0xF4

    void InitDefaults();
};

// FUNCTION: 0x006C5110
void GameModeLoadingData::InitDefaults()
{
    unk8 = false;
    moduleName.Assign(L"");
    unk74.Assign(L"");
    saveSlot = 0;
    saveKind = 0;
    copyToPath.Assign(L"");
    saveName.Assign(L"");
}
