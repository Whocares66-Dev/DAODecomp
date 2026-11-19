class ShaderParamStandIn {
public:
    virtual ~ShaderParamStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7(int index, float *values);
};

namespace Graphics {

class GraphicsDriver {
public:
    void SetShaderParameterFloat4(void *param, int index, float *values);
};

}

// FUNCTION: 0x0053A8B0
void Graphics::GraphicsDriver::SetShaderParameterFloat4(void *param, int index, float *values)
{
    ((ShaderParamStandIn *)param)->slot7(index, values);
}
