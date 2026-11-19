// Candidate for 0x0053A890 Graphics::GraphicsDriver::SetShaderParameterScalar.

class ShaderParamStandIn {
public:
    virtual ~ShaderParamStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void SetScalar(int index, unsigned int value);
};

namespace Graphics {

class GraphicsDriver {
public:
    void SetShaderParameterScalar(void *param, int index, unsigned int value);
};

}

// FUNCTION: 0x0053A890
void Graphics::GraphicsDriver::SetShaderParameterScalar(void *param, int index, unsigned int value)
{
    ((ShaderParamStandIn *)param)->SetScalar(index, value);
}
