namespace Graphics {

class GraphicsDriver {
public:
    virtual ~GraphicsDriver();
    virtual void SetShaderParameterMatrix(void *param, int index, float *matrix);
};

}

class ShaderParameterStandIn {
public:
    virtual ~ShaderParameterStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int index, float *matrix);
};

// FUNCTION: 0x0053A8F0
void Graphics::GraphicsDriver::SetShaderParameterMatrix(void *param, int index, float *matrix)
{
    ((ShaderParameterStandIn *)param)->slot5(index, matrix);
}
