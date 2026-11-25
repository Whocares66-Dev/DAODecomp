namespace Renderer {
class ThreadedGraphicsDriver {
public:
    void SetShaderParameterData(void* param, int index, void* data, int flags);
    void SetShaderParameterMatrix(void* param, int index, void* data);
};
}

// FUNCTION: 0x00A23980
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterMatrix(void* param, int index, void* data)
{
    SetShaderParameterData(param, index, data, 0x40);
}
