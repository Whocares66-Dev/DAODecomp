#include "Graphics/IRenderableNode.h"

#include "ECBase/ECString.h"
#include "Graphics/Batch.h"
#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Renderer/EclipseUmbraScene.h"

#include "GraphicsStructures/ObjectNodeMesh.h"
#include "GraphicsStructures/ObjectNodeCloth.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialPass.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"
#include "ECBase/ECDynArray.h"
extern const wchar_t DAT_00adef14[];
bool __cdecl MaskedFlagsDiffer(unsigned int mask, unsigned int a, unsigned int b);

namespace Graphics
{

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

} // namespace Graphics

namespace GraphicsStructures
{
using namespace Graphics;

// FUNCTION: 0x0053D9A0
IRenderable *ObjectNodeMesh::GetOwnerRenderable()
{
    return owner;
}

// FUNCTION: 0x00559EF0
unsigned char ObjectNodeMesh::SetVectorParameter(void *name, void *value)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->SetParameter(name, value, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00559F20
bool ObjectNodeMesh::SetVector4ArrayParameter(int name, void *array)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->SetVector4ArrayParameter(reinterpret_cast<void *>(name), array, false);
        return true;
    }
    return false;
}

// FUNCTION: 0x00559F50
unsigned char ObjectNodeMesh::SetFloatParameter(void *name, float value)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->SetFloatParameter(name, &value, false);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00559F80
bool ObjectNodeMesh::SetTextureParameter(void *name, void *value)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->SetTextureParameter(*static_cast<ECBase::ECString *>(name), *static_cast<ECBase::ECString *>(value));
        return true;
    }
    return false;
}

// FUNCTION: 0x00559FA0
int ObjectNodeMesh::GetPrimitiveCount()
{
    Batch *batch = static_cast<Batch *>(GetDrawBatch());
    int count = 0;
    if (batch != 0)
    {
        count = batch->GetPrimitiveCount();
    }
    return count;
}

// FUNCTION: 0x0055AFA0
bool ObjectNodeMesh::GetTextureDefaultName(void *name, void *out)
{
    MaterialObjectInstance *inst = materialInstance;
    if (inst != 0)
    {
        Multithreading::SynchSafePointer<MaterialObject> *objectHandle = inst->GetMaterialObjectHandle();
        MaterialObject *object = objectHandle->Get();
        Multithreading::SynchSafePointer<Material> *handle = object->GetMaterialHandle();
        Material *mat = handle->Get();

        ECBase::ECDynArray<MaterialSemantic *> *semantics = mat->GetSemantics();
        int semCount = static_cast<int>(semantics->size());
        for (int i = 0; i < semCount; ++i)
        {
            MaterialSemantic *semantic = (*semantics)[i];
            MaterialTechnique *tech = reinterpret_cast<MaterialTechnique *>(semantic->GetTechnique());
            ECBase::ECDynArray<MaterialPass *> *passes = tech->GetPasses();
            int passCount = static_cast<int>(passes->size());
            for (int j = 0; j < passCount; ++j)
            {
                MaterialPass *pass = (*passes)[j];
                ECBase::ECDynArray<MaterialArtParameter *> *artParams = pass->GetArtParameters();
                int paramCount = static_cast<int>(artParams->size());
                for (int k = 0; k < paramCount; ++k)
                {
                    ECBase::ECString *paramName = static_cast<ECBase::ECString *>((*artParams)[k]->GetName());
                    if (static_cast<ECBase::ECString *>(name)->EqualsNoCase(paramName) == true)
                    {
                        if ((*artParams)[k]->GetType() != 0)
                        {
                            return false;
                        }
                        ECBase::ECString *defName = static_cast<ECBase::ECString *>(
                            static_cast<MaterialArtTexture *>((*artParams)[k])->GetDefaultName());
                        *static_cast<ECBase::ECString *>(out) = *defName;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// FUNCTION: 0x0055B430
float *ObjectNodeMesh::GetWorldMatrix()
{
    return reinterpret_cast<float *>(&worldMatrix);
}

// FUNCTION: 0x0055B440
void *ObjectNodeMesh::GetMaterialInstance()
{
    return materialInstance;
}

// FUNCTION: 0x00563790
int ObjectNodeMesh::GetVertexCount()
{
    Batch *batch = static_cast<Batch *>(GetDrawBatch());
    int count = 0;
    if (batch != 0)
    {
        count = batch->GetVertexCount();
    }
    return count;
}

// FUNCTION: 0x00564950
int ObjectNodeMesh::GetRoomId()
{
    return GetAssignedRoomId();
}

// FUNCTION: 0x005B0CB0
bool ObjectNodeMesh::RemoveTextureParameter(unsigned int name)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->RemoveTextureParameter(reinterpret_cast<void *>(name));
    }
    return true;
}

// FUNCTION: 0x005B0EE0
float *ObjectNodeMesh::GetModelWorldMatrix()
{
    return reinterpret_cast<float *>(&objectWorldMatrix);
}

// FUNCTION: 0x005B2260
bool ObjectNodeCloth::SetTextureParameter(void *name, void *texture)
{
    MaterialObjectInstance *instance = materialInstance;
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

} // namespace GraphicsStructures
