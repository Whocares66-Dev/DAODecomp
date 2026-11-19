namespace Graphics {
struct MaterialObject {
    char pad0[0x74];
    void* semantic;
    void SetSemantic(void* semantic);
};
}

// FUNCTION: 0x004FE940
void Graphics::MaterialObject::SetSemantic(void* semantic)
{
    if (semantic != 0) {
        this->semantic = semantic;
    }
}
