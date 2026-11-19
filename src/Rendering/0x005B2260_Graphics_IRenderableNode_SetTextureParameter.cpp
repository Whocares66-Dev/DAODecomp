namespace Graphics {
struct MaterialObjectInstance {
    void RemoveTextureParameter(void* name);
    void SetTextureParameter(void* name, void* texture);
};

class IRenderableNode {
public:
    virtual int GetPrimitiveCount();
    virtual void GetVertexCount();
    virtual void GetIdentity(int);
    virtual void GetIdentity(int, int);
    virtual void GetName();
    virtual void Render() = 0;
    virtual void * GetMaterialInstance() = 0;
    virtual void GetKind() = 0;
    virtual void vf20();
    virtual void SetTintColor();
    virtual void SetClearColor(float* rgba);
    virtual void vf2C();
    virtual void SetUserParameters();
    virtual void GetUserParamName(void* out);
    virtual void GetOwnerObject();
    virtual void vf3C();
    virtual void UpdateDrawIndexCount();
    virtual void RenderPasses();
    virtual bool SetMatrixParameter(unsigned int name, void* matrix);
    virtual bool SetVector4ArrayParameter(int name, void* array);
    virtual unsigned char SetVectorParameter(void* name, void* value);
    virtual unsigned char SetFloatParameter(void* name, float value);
    virtual bool SetTextureParameter(void* name, void* texture);
    virtual bool RemoveTextureParameter(unsigned int name);
    virtual bool GetTextureDefaultName(void* name, void* out);
    virtual void SetFlagBit4(unsigned char on);
    virtual void * GetLightState();
    virtual void GetRoomId();
    virtual void GetBoundingSphere();
    virtual void GetWorldTranslationXYZ(float* out);
    virtual void vf78();
    virtual unsigned char GetWorldBoundingSphere(void* sphere);
    virtual void vf80();
    virtual void GetOwnerRenderable();
    virtual ~IRenderableNode();
};
}

// FUNCTION: 0x005B2260
bool Graphics::IRenderableNode::SetTextureParameter(void* name, void* texture)
{
    Graphics::MaterialObjectInstance* m = *(Graphics::MaterialObjectInstance**)((char*)this - 0x30);
    if (m == 0) {
        return false;
    }
    if (((int*)texture)[5] == 0) {
        m->RemoveTextureParameter(name);
        return true;
    }
    m->SetTextureParameter(name, texture);
    return true;
}
