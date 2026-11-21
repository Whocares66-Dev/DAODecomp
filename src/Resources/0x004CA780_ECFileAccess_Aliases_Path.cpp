namespace std {
class wstring {
public:
    int pad0[5];
    unsigned int length;
    __forceinline unsigned int size() const { return length; }
    wchar_t pad1[2];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    unsigned find(wchar_t c, unsigned pos) const;
    wstring substr(unsigned pos, unsigned count) const;
    wstring& operator=(const wstring& right);
    wstring& append(const wchar_t* ptr);
    wstring& append(const wstring& right);
};
}

namespace ECBase {
class ECString {
public:
    char pad0[0x1c];
    bool operator==(const ECString& other);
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
