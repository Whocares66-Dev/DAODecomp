class ShaderParamStandIn {
public:
    virtual ~ShaderParamStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3(int index, void *data, int size);
};

namespace Graphics {

class GraphicsDriver {
public:
    virtual ~GraphicsDriver();
    void SetShaderParameterData(void *param, int index, void *data, int size);
};

}

// FUNCTION: 0x0053A930
void Graphics::GraphicsDriver::SetShaderParameterData(void *param, int index, void *data, int size)
{
    ((ShaderParamStandIn *)param)->slot3(index, data, size);
}
