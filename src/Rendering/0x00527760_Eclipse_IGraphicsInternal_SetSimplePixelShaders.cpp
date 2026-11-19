// Candidate for 0x00527760 Eclipse::IGraphicsInternal::SetSimplePixelShaders. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
void SetForceSimplePixelShader(bool value);
}

namespace Eclipse {
class IGraphicsInternal {
public:
    void SetSimplePixelShaders(bool value);
};
}

// FUNCTION: 0x00527760
void Eclipse::IGraphicsInternal::SetSimplePixelShaders(bool value)
{
    Graphics::SetForceSimplePixelShader(value);
}
