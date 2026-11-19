namespace Graphics {
class MaterialSemantic {
public:
    void SetTechniqueTree(void* tree);
    int pad0[8];
    void* techniqueTree;
};
}

// FUNCTION: 0x004F6AA0
void Graphics::MaterialSemantic::SetTechniqueTree(void* tree)
{
    if (!techniqueTree)
        techniqueTree = tree;
}
