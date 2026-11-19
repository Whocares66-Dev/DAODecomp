// Candidate for 0x005095F0 Graphics::MaterialBuilderTemp::MaterialBuilderTemp. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp() {}
    virtual void Build() = 0;
    virtual void ReadAttributes() = 0;
    virtual void vf0C();
    int unk4;
};
}

// FUNCTION: 0x005095F0
Graphics::MaterialBuilderTemp::MaterialBuilderTemp(unsigned int kind)
{
    unk4 = kind;
}
