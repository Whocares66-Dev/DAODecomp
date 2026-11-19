// Candidate for 0x00A59490 RIMTree::RIMTree. Check: python tools/daocheck.py <this file>

namespace std {
struct wstring {
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    char pad[0x1C];
};
template<class T> struct vector {
    vector(unsigned int count);
    ~vector();
    int pad[4];
};
}

template<class V> struct WStringMap {
    WStringMap(V defaultValue);
    ~WStringMap();
    int pad[11];
};

class RIMTree {
public:
    RIMTree(void* arg1);
    std::wstring name;                 // +0x00
    WStringMap<void*> children;        // +0x1C
    std::vector<std::wstring> rimNames; // +0x48
    RIMTree* parent;                   // +0x58
    void* manager;                     // +0x5C
    std::wstring addinFolder;          // +0x60
};

// FUNCTION: 0x00A59490
RIMTree::RIMTree(void* arg1)
    : name(L""), children((void*)0), rimNames(0), parent(0), manager(arg1) {
}
