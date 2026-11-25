// Candidate for 0x00A23A50 ::Renderer::ThreadedGraphicsDriver::SetVertexShaderConstantsFloat.

namespace Renderer {
class ThreadedGraphicsDriver {
public:
    void SetShaderConstants(int startRegister, void* data, int count, bool a, bool b);
    void SetVertexShaderConstantsFloat(int startRegister, void* data, int count);
};
}

// FUNCTION: 0x00A23A50
void ::Renderer::ThreadedGraphicsDriver::SetVertexShaderConstantsFloat(int startRegister, void* data, int count)
{
    SetShaderConstants(startRegister, data, count, true, true);
}
