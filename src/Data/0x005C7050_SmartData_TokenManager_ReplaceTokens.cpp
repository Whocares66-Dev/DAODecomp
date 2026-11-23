#define DAO_TOKEN_WSTRING_OPERATIONS
#include "ECBase/ECString.h"
#include <vector>
#include "SmartData/TokenPath.h"

namespace std {
template<> class vector<SmartData::TokenPath, allocator<SmartData::TokenPath> > {
public:
    int pad[4];
    void push_back(const SmartData::TokenPath&);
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
        s.textref() = result;
        searchPos = pos + value.size();
    }
    return s;
}
