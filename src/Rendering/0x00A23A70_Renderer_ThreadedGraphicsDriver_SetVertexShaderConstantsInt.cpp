// Candidate for 0x00A23A70 ::Renderer::ThreadedGraphicsDriver::SetVertexShaderConstantsInt.

namespace Renderer {
class ThreadedGraphicsDriver {
public:
    void SetShaderConstants(int startRegister, void* data, int count, bool a, bool b);
    void SetVertexShaderConstantsInt(int startRegister, void* data, int count);
};
}

// FUNCTION: 0x00A23A70
void ::Renderer::ThreadedGraphicsDriver::SetVertexShaderConstantsInt(int startRegister, void* data, int count)
{
    SetShaderConstants(startRegister, data, count, true, false);
}
