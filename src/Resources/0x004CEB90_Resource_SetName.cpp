namespace std {
class wstring {
public:
    ~wstring();
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

class String {
public:
    std::wstring ToLowerAscii();
};

class Resource {
public:
    std::wstring name;  // +0x0
    char pad0[0x34 - 0x1C];
    int state;          // +0x34
    void SetName(String* n);
};

// FUNCTION: 0x004CEB90
void Resource::SetName(String* n) {
    name = n->ToLowerAscii();
}
