namespace std {
struct wstring {
    int al;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } bx;
    unsigned mysize;
    unsigned myres;
    wstring();
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
    unsigned find(const wstring& s, unsigned pos);
    unsigned size() const { return mysize; }
    wstring substr(unsigned pos, unsigned len);
    void FUN_004C1ED0(unsigned n);
    void append(const wstring& s);
};
}

namespace ECBase {
struct ECString : public std::wstring {
    ECString() {}
    ECString(const std::wstring& other) : std::wstring(other) {}
    ECString& operator=(const std::wstring& other) {
        std::wstring::operator=(other);
        return *this;
    }
    ECString Left(unsigned n);
    ECString Right(unsigned n);
};
}

namespace SmartData {
class TokenPath {
public:
    std::wstring text;
    int unk1C[(0x8c - 0x1c) / 4];
    TokenPath(const std::wstring& path, int separatorMode);
};
}

namespace std {
template<class T> struct vector {
    int pad[4];
    void push_back(const T& value);
};
}

namespace SmartData {
class TokenManager {
public:
    char pad0[4];
    static ECBase::ECString s_openBracket;
    static ECBase::ECString s_closeBracket;
    std::wstring GetTokenText(const TokenPath& tokenPath);
    std::wstring ReplaceTokens(const std::wstring& text, std::vector<TokenPath>* outTokenPaths);
};
}

// FUNCTION: 0x005C7050
std::wstring SmartData::TokenManager::ReplaceTokens(const std::wstring& text, std::vector<TokenPath>* outTokenPaths)
{
    ECBase::ECString s(text);
    unsigned searchPos = 0;
    unsigned pos;
    while ((pos = s.find(s_openBracket, searchPos)) != 0xffffffff) {
        unsigned start = pos + s_openBracket.size();
        unsigned close = s.find(s_closeBracket, start);
        if (close == 0xffffffff)
            return s;
        unsigned after = close + s_closeBracket.size();
        std::wstring name = s.substr(start, close - start);
        std::wstring value = GetTokenText(TokenPath(name, 0x2e));
        std::wstring result;
        result.FUN_004C1ED0(s.size());
        result.append(s.Left(pos));
        result.append(value);
        result.append(s.Right(s.size() - after));
        if (outTokenPaths != 0) {
            outTokenPaths->push_back(TokenPath(name, 0x2e));
        }
        s = result;
        searchPos = pos + value.size();
    }
    return s;
}
