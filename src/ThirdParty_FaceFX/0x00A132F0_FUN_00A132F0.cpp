namespace Graphics {
class MaterialLogicTemp {
public:
    int pad0[2];
    int unk8;
    void* technique;
    void SetTechnique(void* child);
};
}

// FUNCTION: 0x00A132F0
void Graphics::MaterialLogicTemp::SetTechnique(void* child)
{
    if (unk8 == 0) {
        technique = child;
    }
}
