// Candidate for 0x00504E10 Graphics::MaterialParameterBlock::Reset. Check: python tools/daocheck.py <this file>

namespace std {
template <class T>
class vector {
public:
    void _Tidy(bool built);
private:
    int pad[4];
};
}

struct D3DDISPLAYMODE;

namespace Graphics {
class MaterialParameterBlock {
public:
    void Reset();
private:
    std::vector<D3DDISPLAYMODE> modes;
    int unk10;
    int unk14;
};
}

// FUNCTION: 0x00504E10
void Graphics::MaterialParameterBlock::Reset()
{
    unk10 = -1;
    modes._Tidy(false);
    unk14 = 0;
}
