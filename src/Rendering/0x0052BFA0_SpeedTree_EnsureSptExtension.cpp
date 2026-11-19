namespace std {
struct wstring {
    char pad[0x1c];
    ~wstring();
    void* append(const wchar_t* ptr);
};
}

struct String {
    std::wstring ToLowerAscii();
};

namespace ECBase {
struct ECString {
    int Find(const wchar_t* s, int start);
};
}

// FUNCTION: 0x0052BFA0
namespace SpeedTree {
void __stdcall EnsureSptExtension(void* wstr)
{
    std::wstring lower = ((String*)wstr)->ToLowerAscii();
    if (((ECBase::ECString*)&lower)->Find(L".spt", 0) == -1) {
        ((std::wstring*)wstr)->append(L".spt");
    }
}
}
