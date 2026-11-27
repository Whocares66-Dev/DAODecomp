#include "Graphics/GraphicsDriver.h"

class ShaderParamStandIn {
public:
    virtual ~ShaderParamStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3(int index, void *data, int size);
};

// FUNCTION: 0x0041D430
void Graphics::GraphicsDriver::GetClearColor(float* r, float* g, float* b, float* a)
{
}

// FUNCTION: 0x0053A930
void Graphics::GraphicsDriver::SetShaderParameterData(void *param, int index, void *data, int size)
{
    ((ShaderParamStandIn *)param)->slot3(index, data, size);
}
