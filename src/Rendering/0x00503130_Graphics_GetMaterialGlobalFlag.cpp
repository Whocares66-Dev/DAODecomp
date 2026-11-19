class Graphics {
public:
    bool GetMaterialGlobalFlag();
};
extern bool g_materialGlobalFlag;
// FUNCTION: 0x00503130
bool Graphics::GetMaterialGlobalFlag()
{
    return g_materialGlobalFlag;
}
