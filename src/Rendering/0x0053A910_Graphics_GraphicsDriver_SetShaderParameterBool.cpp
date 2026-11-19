// Candidate for 0x0053A910 Graphics::GraphicsDriver::SetShaderParameterBool.

class ShaderParamStandIn {
public:
    virtual ~ShaderParamStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4(int index, int value);
};

namespace Graphics {

class GraphicsDriver {
public:
    void SetShaderParameterBool(void *param, int index, int value);
};

}

// FUNCTION: 0x0053A910
void Graphics::GraphicsDriver::SetShaderParameterBool(void *param, int index, int value)
{
    ((ShaderParamStandIn *)param)->slot4(index, value);
}
