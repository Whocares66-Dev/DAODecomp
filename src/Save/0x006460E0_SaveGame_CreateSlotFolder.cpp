namespace std {
class wstring {
public:
    ~wstring();
    void operator=(const wstring& other);
    wchar_t buf[10];
    unsigned int size;
    unsigned int res;
};
}

namespace ECFileAccess {
bool __cdecl CreateDirectory(const std::wstring& path, bool recursive);
}

class SaveGame {
public:
    bool CreateSlotFolder(int slot, int kind);
    static std::wstring __stdcall MakeNewHeroFolderName();
    static std::wstring __cdecl SlotFolder(std::wstring* name, int slot, int kind);
    char pad0[0x18];
    std::wstring characterFolderName;
};

// FUNCTION: 0x006460E0
bool SaveGame::CreateSlotFolder(int slot, int kind)
{
    if (characterFolderName.size == 0) {
        characterFolderName = MakeNewHeroFolderName();
    }
    std::wstring folder = SlotFolder(&characterFolderName, slot, kind);
    if (!ECFileAccess::CreateDirectory(folder, true)) {
        return false;
    }
    return true;
}
