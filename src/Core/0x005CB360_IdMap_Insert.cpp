namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};
}

struct Tmp16 {
    int a;
    int b;
    int c;
    unsigned int key;
};

struct Node {
    int pad[2];
    unsigned char found;
};

template<class T> struct IdMap {
    int pad[4];
    Node* FUN_005CAE50(Tmp16* out, unsigned int* key);
    unsigned char Insert(unsigned int* key, const std::wstring& name);
};

// FUNCTION: 0x005CB360
unsigned char IdMap<std::wstring>::Insert(unsigned int* key, const std::wstring& name)
{
    Tmp16 out;
    out.key = *key;
    std::wstring copy(name);
    Node* n = FUN_005CAE50(&out, &out.key);
    return n->found;
}
