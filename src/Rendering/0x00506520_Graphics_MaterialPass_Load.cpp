namespace Graphics
{
class MaterialPass
{
  public:
    char pad0[0x3c];
    int unk3C;
    bool LoadVertexShader();
    bool LoadPixelShader();
    void ResolveParameters();
    int Load();
};
} // namespace Graphics

// FUNCTION: 0x00506520
int Graphics::MaterialPass::Load()
{
    bool v = LoadVertexShader();
    bool p = LoadPixelShader();
    if (v && p)
    {
        ResolveParameters();
        return 1;
    }
    return 0;
}
