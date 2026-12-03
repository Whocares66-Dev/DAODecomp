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
bool __cdecl MaskedFlagsDiffer(unsigned int mask, unsigned int a, unsigned int b);

namespace Graphics
{

// FUNCTION: 0x00533060
void IRenderableNode::GetUserParamName(void *out)
{
    static_cast<ECBase::ECString *>(out)->Assign(L"");
}

} // namespace Graphics

namespace GraphicsStructures
{
using namespace Graphics;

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
