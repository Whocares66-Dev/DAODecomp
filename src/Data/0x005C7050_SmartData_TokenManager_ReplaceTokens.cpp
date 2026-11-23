#include "ECBase/ECString.h"
#include <vector>

// Keep these library operations out of line, as in the engine.
template<> void ECBase::PoolString::reserve(ECBase::PoolString::size_type);
template<> ECBase::PoolString& ECBase::PoolString::append(const ECBase::PoolString&);

// Local declaration keeps the pool string type without changing the shared legacy header.
namespace SmartData {
class TokenPath {
public:
    ECBase::ECString text;
    int unk1C[28];
    TokenPath(const ECBase::ECString& path, int separatorMode);
};
}
template<> void std::vector<SmartData::TokenPath>::push_back(const SmartData::TokenPath&);

namespace SmartData {
class TokenManager {
public:
    char pad0[4];
    static ECBase::ECString s_openBracket;
    static ECBase::ECString s_closeBracket;
    ECBase::ECString GetTokenText(const TokenPath& tokenPath);
    ECBase::ECString ReplaceTokens(const ECBase::ECString& text, std::vector<TokenPath>* outTokenPaths);
};
}

// FUNCTION: 0x005C7050
ECBase::ECString SmartData::TokenManager::ReplaceTokens(const ECBase::ECString& text, std::vector<TokenPath>* outTokenPaths)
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
        ECBase::ECString name = s.CheckedSubstring(start, close - start);
        ECBase::ECString value = GetTokenText(TokenPath(name, 0x2e));
        ECBase::ECString result;
        result.reserve(s.size());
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
