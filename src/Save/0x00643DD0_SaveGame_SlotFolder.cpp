namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    const wchar_t* c_str() const { return 8 <= _Myres ? _Bx._Ptr : (const wchar_t*)_Bx._Buf; }
    void* _Alproxy;
    union {
        int _Buf[4];
        wchar_t* _Ptr;
    } _Bx;
    unsigned int _Mysize;
    unsigned int _Myres;
};
}

namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    std::wstring* Find(const std::wstring& name);
};
}

namespace ECBase {
namespace ECString {
void __cdecl Format(void* dest, const wchar_t* format, ...);
}
}

class SaveGame {
public:
    static std::wstring __cdecl SlotPrefix(int kind);
    static std::wstring __cdecl SlotFolder(const std::wstring& character, int slot, int kind);
};

// FUNCTION: 0x00643DD0
std::wstring __cdecl SaveGame::SlotFolder(const std::wstring& character, int slot, int kind)
{
    char scratch[8];
    scratch[0] = 0;
    std::wstring result;
    std::wstring players(L"PLAYERS");
    ECBase::ECString::Format(&result, L"%ls%ls\\Saves\\%ls%d",
        ECFileAccess::Aliases::Get()->Find(players)->c_str(), character.c_str(), SlotPrefix(kind).c_str(), slot);
    return result;
}


