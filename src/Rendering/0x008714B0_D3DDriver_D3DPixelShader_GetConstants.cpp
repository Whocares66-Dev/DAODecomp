namespace D3DDriver {
class D3DPixelShader {
public:
    char pad0[0x94];
    int unk94;
    int* GetConstants();
};
}
// FUNCTION: 0x008714B0
int* D3DDriver::D3DPixelShader::GetConstants()
{
    return &unk94;
}
