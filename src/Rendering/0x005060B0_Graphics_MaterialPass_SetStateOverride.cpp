namespace Graphics {
struct ResourceHandle {
    void* operator=(void* h);
};

class MaterialPass {
public:
    char pad0[0x5c];
    ResourceHandle stateOverride;
    void SetStateOverride(void* stateHandle);
};
}

// FUNCTION: 0x005060B0
void Graphics::MaterialPass::SetStateOverride(void* stateHandle)
{
    stateOverride = stateHandle;
}
