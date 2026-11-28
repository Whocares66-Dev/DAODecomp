#include "D3DDriver/D3DPixelShader.h" // verified class header (tools/adopt.py)
namespace D3DDriver
{
class D3DGraphicsDriver
{
  public:
    int pad0[0x100 / 4];
    IDirect3DDevice9 *device; // +0x100
    D3DPixelShader *CreatePixelShaderFromSource(const std::wstring &a, const std::wstring &b, const std::wstring &c);
};
} // namespace D3DDriver

// FUNCTION: 0x00868AB0
D3DDriver::D3DPixelShader *D3DDriver::D3DGraphicsDriver::CreatePixelShaderFromSource(const std::wstring &a,
                                                                                     const std::wstring &b,
                                                                                     const std::wstring &c)
{
    if (device != 0)
    {
        return new D3DPixelShader(a, b, c, device, this);
    }
    return 0;
}
