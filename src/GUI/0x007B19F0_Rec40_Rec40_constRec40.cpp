// Candidate for 0x007B19F0 Rec40::Rec40(const Rec40&).

namespace std {
struct wstring {
    wstring();
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class Rec40 {
public:
    Rec40(const Rec40& src);
    std::wstring name;
    char pad0[0x1c - sizeof(std::wstring)];
    std::wstring text;
    char pad1[0x38 - 0x1c - sizeof(std::wstring)];
    int unk38;
    float unk3C;
};

// FUNCTION: 0x007B19F0
Rec40::Rec40(const Rec40& src) : name(src.name), text(src.text) {
    unk38 = src.unk38;
    unk3C = src.unk3C;
}
