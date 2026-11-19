// Candidate for 0x00564950 Graphics::IRenderableNode::GetRoomId.

namespace Graphics {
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
    virtual int GetRoomId();
    virtual void GetBoundingSphere();
    virtual void GetWorldTranslationXYZ(float* out);
    virtual void vf78();
    virtual unsigned char GetWorldBoundingSphere(void* sphere);
    virtual void vf80();
    virtual void GetOwnerRenderable();
    virtual ~IRenderableNode();
};

// Primary-base view used for the thunk: slot 16 is at +0x40.
class RenderableOwner {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual int s16();
};
}

// FUNCTION: 0x00564950
int Graphics::IRenderableNode::GetRoomId()
{
    return ((RenderableOwner*)((char*)this - 0x180))->s16();
}
