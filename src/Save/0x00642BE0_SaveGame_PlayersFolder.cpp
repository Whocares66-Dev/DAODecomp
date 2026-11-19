namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};
}

namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    std::wstring* Find(const std::wstring& name);
};
}

class SaveGame {
public:
    static std::wstring __cdecl PlayersFolder();
};

// FUNCTION: 0x00642BE0
std::wstring __cdecl SaveGame::PlayersFolder()
{
    std::wstring name(L"PLAYERS");
    return std::wstring(*ECFileAccess::Aliases::Get()->Find(name));
}
