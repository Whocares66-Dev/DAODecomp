#define wstring HeaderWideString
#include "ECBase/ECString.h"
#undef wstring

// Retain the out-of-line string operations on the verified standard layout.
namespace std {
class wstring : public basic_string<wchar_t> {
public:
    wstring();
    wstring(const wchar_t*);
    ~wstring();
    unsigned find(wchar_t, unsigned) const;
    wstring substr(unsigned, unsigned) const;
    wstring& operator=(const wstring&);
    wstring& append(const wchar_t*);
    wstring& append(const wstring&);
};
}

class String {
public:
    std::wstring* ToLowerAscii(std::wstring* out);
};

namespace ECFileAccess {
struct AliasNode {
    ECBase::ECString key;
    std::wstring value;
    AliasNode* next;

    __forceinline bool resolve(const ECBase::ECString& prefix, std::wstring& result) {
        for (AliasNode* node = this; node; node = node->next) {
            if (node->key == prefix) {
                result = node->value;
                return true;
            }
        }
        return false;
    }
};

class Aliases {
public:
    AliasNode* head;
    unsigned char pad0[4];
    std::wstring Path(const std::wstring& name);
};
}

#pragma strict_gs_check(on)
// FUNCTION: 0x004CA780
std::wstring ECFileAccess::Aliases::Path(const std::wstring& name)
{
    std::wstring result;
    if (name.size() > 0) {
        int colon = name.find(0x3a, 0);
        if (colon >= 0) {
            AliasNode* node = head;
            std::wstring prefix = name.substr(0, colon);
            if (!node || !node->resolve((const ECBase::ECString&)prefix, result)) {
                result = prefix;
                result.append(L":");
            }
            ((String*)&name.substr(colon + 1, name.size()))->ToLowerAscii(&prefix);
            result.append(prefix);
        } else {
            result = name;
        }
    }
    return result;
}



