#include "Graphics/IRenderableNode.h"

#include "ECBase/ECString.h"
#include "Graphics/Batch.h"
#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Renderer/EclipseUmbraScene.h"

extern const wchar_t DAT_00adef14[];
bool __cdecl MaskedFlagsDiffer(unsigned int mask, unsigned int a, unsigned int b);

namespace Graphics
{

static __forceinline GraphicsStructures::ObjectNode *GetObjectNode(IRenderableNode *node)
{
    // These implementations are shared by ObjectNode subclasses with this
    // interface at +0x180.
    return reinterpret_cast<GraphicsStructures::ObjectNode *>(reinterpret_cast<char *>(node) - 0x180);
}

// ObjectNode::vf40 is still declared void in the shared header. Slot 16 returns
// the room ID.
class RenderableOwner
{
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

// FUNCTION: 0x00533060
void IRenderableNode::GetUserParamName(void *out)
{
    static_cast<ECBase::ECString *>(out)->Assign(DAT_00adef14);
}

// FUNCTION: 0x0053AD40
void IRenderableNode::SyncUmbraProperties(unsigned int oldFlags)
{
    Renderer::UmbraBinding *binding = static_cast<Renderer::UmbraBinding *>(umbraBlock);
    if (binding != 0)
    {
        Umbra::Object *object = binding->object;
        Umbra::Object *secondary = reinterpret_cast<Umbra::Object *>(binding->ref4);
        unsigned int newFlags = flags;
        if (MaskedFlagsDiffer(0x400, oldFlags, newFlags) || MaskedFlagsDiffer(0x100, oldFlags, newFlags) ||
            MaskedFlagsDiffer(0x200, oldFlags, newFlags))
        {
            bool visible = true;
            if (newFlags & 0x700)
            {
                visible = false;
            }
            object->set(0, visible);
            if (secondary != 0)
            {
                secondary->set(0, visible);
            }
        }
        if (binding->enabled)
        {
            newFlags = flags;
            if (MaskedFlagsDiffer(0x10, oldFlags, newFlags))
            {
                object->set(8, (bool)(~(newFlags >> 4) & 1));
            }
        }
    }
    stamp = -1;
}

// FUNCTION: 0x0053D9A0
IRenderable *IRenderableNode::GetOwnerRenderable()
{
    return GetObjectNode(this)->owner;
}

// FUNCTION: 0x00559EF0
unsigned char IRenderableNode::SetVectorParameter(void *name, void *value)
{
    MaterialObjectInstance *instance = GetObjectNode(this)->materialInstance;
    if (instance != 0)
    {
        instance->SetParameter(name, value, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00559F20
bool IRenderableNode::SetVector4ArrayParameter(int name, void *array)
{
    MaterialObjectInstance *instance = GetObjectNode(this)->materialInstance;
    if (instance != 0)
    {
        instance->SetVector4ArrayParameter(reinterpret_cast<void *>(name), array, false);
        return true;
    }
    return false;
}

// FUNCTION: 0x00559F50
unsigned char IRenderableNode::SetFloatParameter(void *name, float value)
{
    MaterialObjectInstance *instance = GetObjectNode(this)->materialInstance;
    if (instance != 0)
    {
        instance->SetFloatParameter(name, &value, false);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00559F80
bool IRenderableNode::SetTextureParameter(const ECBase::ECString &name, const ECBase::ECString &resourceName)
{
    MaterialObjectInstance *instance = GetObjectNode(this)->materialInstance;
    if (instance != 0)
    {
        instance->SetTextureParameter(name, resourceName);
        return true;
    }
    return false;
}

// FUNCTION: 0x00559FA0
int IRenderableNode::GetPrimitiveCount()
{
    Batch *batch = static_cast<Batch *>(GetObjectNode(this)->GetDrawBatch());
    int count = 0;
    if (batch != 0)
    {
        count = batch->vf0C();
    }
    return count;
}

// FUNCTION: 0x0055B430
float *IRenderableNode::GetWorldMatrix()
{
    return reinterpret_cast<float *>(&GetObjectNode(this)->worldMatrix);
}

// FUNCTION: 0x0055B440
void *IRenderableNode::GetMaterialInstance()
{
    return GetObjectNode(this)->materialInstance;
}

// FUNCTION: 0x00563790
int IRenderableNode::GetVertexCount()
{
    Batch *batch = static_cast<Batch *>(GetObjectNode(this)->GetDrawBatch());
    int count = 0;
    if (batch != 0)
    {
        count = batch->GetVertexCount();
    }
    return count;
}

// FUNCTION: 0x00564950
int IRenderableNode::GetRoomId()
{
    return reinterpret_cast<RenderableOwner *>(GetObjectNode(this))->s16();
}

// FUNCTION: 0x005B0CB0
bool IRenderableNode::RemoveTextureParameter(unsigned int name)
{
    MaterialObjectInstance *instance = GetObjectNode(this)->materialInstance;
    if (instance != 0)
    {
        instance->RemoveTextureParameter(reinterpret_cast<void *>(name));
    }
    return true;
}

// FUNCTION: 0x005B0EE0
float *IRenderableNode::GetModelWorldMatrix()
{
    return reinterpret_cast<float *>(&GetObjectNode(this)->unk20);
}

// FUNCTION: 0x005B2260
bool IRenderableNode::SetTextureParameter(void *name, void *texture)
{
    MaterialObjectInstance *instance = GetObjectNode(this)->materialInstance;
    if (instance == 0)
    {
        return false;
    }
    const ECBase::ECString &resourceName = *static_cast<const ECBase::ECString *>(texture);
    if (resourceName.empty())
    {
        instance->RemoveTextureParameter(name);
        return true;
    }
    instance->SetTextureParameter(*static_cast<const ECBase::ECString *>(name), resourceName);
    return true;
}

} // namespace Graphics
