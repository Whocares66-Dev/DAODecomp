namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& s);
    ~wstring();
};
}

namespace Math {
struct VectorUA4f {
    float v[4];
    VectorUA4f() {}
    VectorUA4f(const VectorUA4f& src);
};
}

class TintBlock {
public:
    std::wstring name;
    Math::VectorUA4f colours[10];
    TintBlock(const TintBlock& src);
};

// FUNCTION: 0x0069EC70
TintBlock::TintBlock(const TintBlock& src) : name(src.name)
{
    colours[0].Math::VectorUA4f::VectorUA4f(src.colours[0]);
    colours[1].Math::VectorUA4f::VectorUA4f(src.colours[1]);
    colours[2].Math::VectorUA4f::VectorUA4f(src.colours[2]);
    colours[3].Math::VectorUA4f::VectorUA4f(src.colours[3]);
    colours[4].Math::VectorUA4f::VectorUA4f(src.colours[4]);
    colours[5].Math::VectorUA4f::VectorUA4f(src.colours[5]);
    colours[6].Math::VectorUA4f::VectorUA4f(src.colours[6]);
    colours[7].Math::VectorUA4f::VectorUA4f(src.colours[7]);
    colours[8].Math::VectorUA4f::VectorUA4f(src.colours[8]);
    colours[9].Math::VectorUA4f::VectorUA4f(src.colours[9]);
}
