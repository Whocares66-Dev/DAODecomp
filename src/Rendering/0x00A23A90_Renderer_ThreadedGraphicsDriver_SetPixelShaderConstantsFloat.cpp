namespace Renderer {
class ThreadedGraphicsDriver {
public:
    void SetShaderConstants(int startRegister, void* data, int count, bool a, bool b);
    void SetPixelShaderConstantsFloat(int startRegister, void* data, int count);
};
}

// FUNCTION: 0x00A23A90
void ::Renderer::ThreadedGraphicsDriver::SetPixelShaderConstantsFloat(int startRegister, void* data, int count)
{
    SetShaderConstants(startRegister, data, count, false, true);
}
