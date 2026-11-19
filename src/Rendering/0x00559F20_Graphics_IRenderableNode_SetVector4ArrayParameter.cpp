namespace Graphics {
class MaterialObjectInstance {
public:
    void SetVector4ArrayParameter(void* name, void* value, bool byReference);
};

class IRenderableNode {
public:
    bool SetVector4ArrayParameter(int name, void* array);
};
}

// FUNCTION: 0x00559F20
bool Graphics::IRenderableNode::SetVector4ArrayParameter(int name, void* array)
{
    Graphics::MaterialObjectInstance* inst =
        *(Graphics::MaterialObjectInstance**)((char*)this - 0x30);
    if (inst != 0) {
        inst->SetVector4ArrayParameter((void*)name, array, false);
        return true;
    }
    return false;
}
