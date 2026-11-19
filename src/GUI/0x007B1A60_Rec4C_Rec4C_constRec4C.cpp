// Candidate for 0x007B1A60 Rec4C::Rec4C(const Rec4C&).

namespace std {
struct wstring {
    wstring(const wstring& other);
    ~wstring();
    char pad[0x1c];
};
}

namespace Math {
struct VectorUA4f {
    VectorUA4f(const VectorUA4f& src);
    float v[4];
};
}

class Rec4C {
public:
    Rec4C(const Rec4C& src);
    std::wstring name;      // +0x00
    std::wstring other;     // +0x1c
    int unk38;              // +0x38
    Math::VectorUA4f vec;   // +0x3c
};

// FUNCTION: 0x007B1A60
Rec4C::Rec4C(const Rec4C& src)
    : name(src.name), other(src.other), unk38(src.unk38), vec(src.vec)
{
}
