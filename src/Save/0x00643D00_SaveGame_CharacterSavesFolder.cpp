// Candidate for 0x00643D00 SaveGame::CharacterSavesFolder.

namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    unsigned int pad[7];
    const wchar_t* c_str() const {
        return pad[6] >= 8 ? (const wchar_t*)pad[1] : (const wchar_t*)&pad[1];
    }
};
}

namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    const std::wstring* Find(const std::wstring& name);
};
}

namespace ECBase {
class ECString {
public:
    static void __cdecl Format(void* dest, unsigned short* format, ...);
};
}

class SaveGame {
public:
    static std::wstring __cdecl CharacterSavesFolder(const std::wstring* characterFolder);
};

// FUNCTION: 0x00643D00
std::wstring __cdecl SaveGame::CharacterSavesFolder(const std::wstring* characterFolder)
{
    const std::wstring* folder = characterFolder;
    char scratch[8];
    scratch[0] = 0;
    std::wstring result;
    std::wstring name(L"PLAYERS");
    const wchar_t* folderStr = folder->c_str();
    const wchar_t* alias = ECFileAccess::Aliases::Get()->Find(name)->c_str();
    ECBase::ECString::Format(&result, (unsigned short*)L"%ls%ls\\Saves", alias, folderStr);
    return result;
}



