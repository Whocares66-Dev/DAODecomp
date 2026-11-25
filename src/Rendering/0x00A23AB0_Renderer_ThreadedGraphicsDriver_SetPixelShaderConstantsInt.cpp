// Candidate for 0x00A23AB0 ::Renderer::ThreadedGraphicsDriver::SetPixelShaderConstantsInt.

namespace Renderer {
class ThreadedGraphicsDriver {
public:
    void SetShaderConstants(int startRegister, void* data, int count, bool a, bool b);
    void SetPixelShaderConstantsInt(int startRegister, void* data, int count);
};
}

// FUNCTION: 0x00A23AB0
void ::Renderer::ThreadedGraphicsDriver::SetPixelShaderConstantsInt(int startRegister, void* data, int count)
{
    SetShaderConstants(startRegister, data, count, false, false);
}
