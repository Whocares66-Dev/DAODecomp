// best attempt, score 8 (0 = match), Claude Haiku 5.5: 0 bytes differ (score 8 = only name warnings). Copy ctor: `StringHandlePair(const StringHandlePair& source) : text(source.text), res(source.res) {}`, with stand-in wstring(const wstring&) and FollowerAniHackEntry(const FollowerAniHackEntry&). NAME: 0x004C2510 std::wstring::wstring_copy cannot be right because the call is the implicit copy constructor std::wstring(const wstring&) (called with ecx=this, push &source.text); NAME: 0x004D58E0 EC::Cutscene::Actor::FollowerAniHackEntry::FollowerAniHackEntry_copy cannot be right because it is the copy constructor FollowerAniHackEntry(const FollowerAniHackEntry&) (ecx=this+0x1c, push &source.res). Both library names should become copy-ctor names.
namespace std {
struct wstring {
    wstring(const wstring& other);
    ~wstring();
};
}

class FollowerAniHackEntry {
public:
    FollowerAniHackEntry(const FollowerAniHackEntry& other);
};

class StringHandlePair {
public:
    StringHandlePair(const StringHandlePair& source);
    std::wstring text;
    int pad0[6];
    FollowerAniHackEntry res;
    ~StringHandlePair();
};

// FUNCTION: 0x007D7740
StringHandlePair::StringHandlePair(const StringHandlePair& source)
    : text(source.text), res(source.res)
{
}
