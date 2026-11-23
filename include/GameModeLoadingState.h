#pragma once

#if !defined(DAO_ADOPT_AREA_LOAD_TYPES) && !defined(DAO_LIST_SWAP_TYPES)
namespace std {
struct wstring {
    int pad[7];
    ~wstring();
wstring();
};
}

#endif

class GameModeLoadingState {
public:
    void SetListSwapStep(int);
    __forceinline int GetFailCode() const { return failCode; }
    __forceinline int GetListSwapStep() const { return listSwapStep; }
    void SetAreaStep(int);
    void Begin();
    ~GameModeLoadingState();
    GameModeLoadingState();
    int failCode;  // +0x0 own, 4 files
    unsigned char begun;  // +0x4 own, 3 files; also: bool begun (used, 8 files), uint8_t begun (structs.csv, 1 files)
    char pad_0005[0x3];  // +0x5 unproven
    int saveSlot;  // +0x8 own, 3 files; also: int unk8 (own, 1 files)
    int saveKind;  // +0xC own, 4 files
    std::wstring copyToPath;  // +0x10 own, 3 files; also: ECBase::ECString copyToPath (own, 1 files)
    std::wstring saveName;  // +0x2C own, 3 files
    std::wstring moduleName;  // +0x48 own, 3 files; also: ECBase::ECString moduleName (own, 1 files)
    int gameLoadStep;  // +0x64 own, 3 files
    unsigned char loadedFromSave;  // +0x68 own, 4 files; also: uint8_t loadedFromSave (structs.csv, 1 files)
    char pad_0069[0x3];  // +0x69 unproven
    int listSwapStep;  // +0x6C own, 3 files
    int saveStep;  // +0x70 own, 3 files
    int areaStep;  // +0x74 own, 3 files
};
