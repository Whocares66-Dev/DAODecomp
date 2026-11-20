namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    void operator=(const wstring& other);
    void append(const wchar_t* s);
    int pad0;
    wchar_t buf[8];
    unsigned int size;
    unsigned int res;
    const wchar_t* c_str() const { return res >= 8 ? *(const wchar_t* const*)buf : buf; }
};
}

namespace ECFileAccess {
bool __cdecl CreateDirectory(const std::wstring& path, bool recursive);
class Aliases {
public:
    static unsigned int Get();
    const std::wstring* Find(const std::wstring& name);
};
}

class SaveGame {
public:
    bool CreateCharacterFolder();
    static std::wstring __stdcall MakeNewHeroFolderName();
    char pad0[0x18];
    std::wstring characterFolderName;
};

// FUNCTION: 0x00645FC0
bool SaveGame::CreateCharacterFolder()
{
    if (characterFolderName.size == 0) {
        characterFolderName = MakeNewHeroFolderName();
    }
    std::wstring folder(((ECFileAccess::Aliases*)ECFileAccess::Aliases::Get())->Find(L"PLAYERS")->c_str());
    folder.append(characterFolderName.c_str());
    if (!ECFileAccess::CreateDirectory(folder, true)) {
        return false;
    }
    return true;
}
