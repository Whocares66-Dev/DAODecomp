// Candidate for 0x00509580 Graphics::MaterialParamTemp::Build. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class MaterialParamTemp {
public:
    int pad0[0x35];              // 0x00..0xD3
    void* unkD4;                 // 0xD4
    void* CreateArt();
    void* Build();
};
}

// FUNCTION: 0x00509580
void* Graphics::MaterialParamTemp::Build()
{
    void* art = CreateArt();
    unkD4 = art;
    return art;
}
