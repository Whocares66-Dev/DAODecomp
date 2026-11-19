namespace Graphics {
class MaterialObjectInstance {
public:
    void RemoveTextureParameter(unsigned int name);
};

class IRenderableNode {
public:
    bool RemoveTextureParameter(unsigned int name);
};
}

// FUNCTION: 0x005B0CB0
bool Graphics::IRenderableNode::RemoveTextureParameter(unsigned int name)
{
    Graphics::MaterialObjectInstance* m = *(Graphics::MaterialObjectInstance**)((char*)this - 0x30);
    if (m != 0) {
        m->RemoveTextureParameter(name);
    }
    return true;
}
