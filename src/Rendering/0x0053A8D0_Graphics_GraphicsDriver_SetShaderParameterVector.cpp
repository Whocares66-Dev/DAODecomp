class ShaderParameterStandIn {
public:
    virtual ~ShaderParameterStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6(int index, float *vector);
};

namespace Graphics {

class GraphicsDriver {
public:
    void SetShaderParameterVector(void *param, int index, float *vector);
};

}

// FUNCTION: 0x0053A8D0
void Graphics::GraphicsDriver::SetShaderParameterVector(void *param, int index, float *vector)
{
    ((ShaderParameterStandIn *)param)->slot6(index, vector);
}
