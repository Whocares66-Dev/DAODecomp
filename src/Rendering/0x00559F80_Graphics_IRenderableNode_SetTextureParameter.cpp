namespace Graphics {
class MaterialObjectInstance {
public:
    void SetTextureParameter(void* name, void* texture);
};

class IRenderableNode {
public:
    bool SetTextureParameter(int name, void* texture);
};
}

// FUNCTION: 0x00559F80
bool Graphics::IRenderableNode::SetTextureParameter(int name, void* texture)
{
    Graphics::MaterialObjectInstance* m = *(Graphics::MaterialObjectInstance**)((char*)this - 0x30);
    if (m != 0) {
        m->SetTextureParameter((void*)name, texture);
        return true;
    }
    return false;
}
