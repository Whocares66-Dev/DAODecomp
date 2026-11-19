// Candidate for 0x005B1FD0 GraphicsStructures::IObjectNodeTerrain::~IObjectNodeTerrain. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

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

namespace GraphicsStructures {
class IObjectNodeTerrain : public Graphics::IRenderableNode {
public:
    virtual bool CreateMesh(void* vertices, unsigned int vertexCount, void* indices, unsigned int indexCount, void* vertexDeclaration, int indexSize, int unread) = 0;
    virtual void * LockVertexBuffer(unsigned int flags) = 0;
    virtual void * LockIndexBuffer(unsigned int flags) = 0;
    virtual void UnlockVertexBuffer() = 0;
    virtual void UnlockIndexBuffer() = 0;
    virtual bool CreateMaskTextures(int width, int height, void* nameV, void* nameA, void* nameA2) = 0;
    virtual void SetMaskTexture(void* name, void* texturePointer, int pointerSecondWord) = 0;
    virtual bool LockMaskTextures(int* width, int* height, int* pitch, void** bitsV, void** bitsA, void** bitsA2) = 0;
    virtual bool UnlockMaskTextures() = 0;
    virtual void SetTransform(void* transform) = 0;
    virtual void GetOwnerObject() = 0;
    virtual bool SetMatrixParameter(unsigned int name, void* matrix) = 0;
    virtual unsigned char SetVectorParameter(void* name, void* value) = 0;
    virtual unsigned char SetFloatParameter(void* name, float value) = 0;
    virtual bool SetTextureParameter(void* name, void* texture) = 0;
    virtual ~IObjectNodeTerrain();
};
}

// FUNCTION: 0x005B1FD0
GraphicsStructures::IObjectNodeTerrain::~IObjectNodeTerrain() {}
