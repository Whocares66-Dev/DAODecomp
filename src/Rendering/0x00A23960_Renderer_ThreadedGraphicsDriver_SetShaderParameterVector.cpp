namespace Renderer {
class ThreadedGraphicsDriver {
public:
    void SetShaderParameterData(void* param, int index, void* data, int count);
    void SetShaderParameterVector(void* param, int index, void* data);
};
}

// FUNCTION: 0x00A23960
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterVector(void* param, int index, void* data)
{
    SetShaderParameterData(param, index, data, 0x10);
}
