namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};
}

namespace InputModeGroup {
class TextSet {
public:
    void* FUN_0088F280(int* out, std::wstring* key);
    bool Insert(const std::wstring& text, unsigned char* flag);
};
}

struct NodeHead {
    int pad[2];
    bool value;
};

struct KeyFlag {
    std::wstring key;
    unsigned char flag;
    KeyFlag(const std::wstring& k, unsigned char* f) : key(k) { flag = *f; }
};

// FUNCTION: 0x0088F5A0
bool InputModeGroup::TextSet::Insert(const std::wstring& text, unsigned char* flag)
{
    int local38[3];
    KeyFlag kf(text, flag);
    NodeHead* node = (NodeHead*)FUN_0088F280(local38, &kf.key);
    bool r = node->value;
    return r;
}
