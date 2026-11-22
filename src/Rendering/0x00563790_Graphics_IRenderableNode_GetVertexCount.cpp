#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {


// Draw batch: slot 9 (+0x24) is called as the vertex count query.
class DrawBatch {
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
    virtual int vf24();
};
}

namespace Graphics {
class IRenderableNode {
public:
    virtual int GetPrimitiveCount();
    virtual int GetVertexCount();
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
}

static __forceinline int CountOf(GraphicsStructures::DrawBatch* b)
{
    int n = 0;
    if (b) n = b->vf24();
    return n;
}

// FUNCTION: 0x00563790
int Graphics::IRenderableNode::GetVertexCount()
{
    GraphicsStructures::ObjectNode* node = (GraphicsStructures::ObjectNode*)((char*)this - 0x180);
    return CountOf((GraphicsStructures::DrawBatch*)node->GetDrawBatch());
}
