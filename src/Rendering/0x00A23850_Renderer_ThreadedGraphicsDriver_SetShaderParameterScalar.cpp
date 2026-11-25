// Candidate for 0x00A23850 ::Renderer::ThreadedGraphicsDriver::SetShaderParameterScalar.

namespace Renderer {
class ThreadedGraphicsDriver {
public:
    void SetShaderParameterData(void* param, int index, void* data, int count);
    void SetShaderParameterScalar(void* param, int index, void* data);
};
}

// FUNCTION: 0x00A23850
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterScalar(void* param, int index, void* data)
{
    SetShaderParameterData(param, index, data, 4);
}
