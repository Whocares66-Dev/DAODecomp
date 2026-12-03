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

} // namespace Graphics

namespace GraphicsStructures
{
using namespace Graphics;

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

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
void *Graphics::IRenderableNode::GetBoundingSphere()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
Renderer::LightState *Graphics::IRenderableNode::GetLightState()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
Graphics::IBaseObject *Graphics::IRenderableNode::GetOwnerObject()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
Graphics::IRenderable *Graphics::IRenderableNode::GetOwnerRenderable()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
int Graphics::IRenderableNode::GetPrimitiveCount()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
int Graphics::IRenderableNode::GetVertexCount()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
void *Graphics::IRenderableNode::slot20()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Graphics::IRenderableNode::GetWorldPosition(float *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Graphics::IRenderableNode::SetFlagBit4(unsigned char)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Graphics::IRenderableNode::SetUserParameters(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_12 (0x0048D0A0)
void Graphics::IRenderableNode::RenderPasses(void *, void *, void *)
{
}

// the exe folds this trivial body with Stub::ReturnMinusOne (0x004E13D0)
int Graphics::IRenderableNode::GetRoomId()
{
    return -1;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Graphics::IRenderableNode::UpdateBonePalette()
{
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
unsigned char Graphics::IRenderableNode::slot08()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool Graphics::IRenderableNode::slot0F()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool Graphics::IRenderableNode::slot1E()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
unsigned char Graphics::IRenderableNode::GetWorldBoundingSphere(Math::Sphere *)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool Graphics::IRenderableNode::RemoveTextureParameter(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool Graphics::IRenderableNode::SetTintColor(void *)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool Graphics::IRenderableNode::slot0B(void *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool Graphics::IRenderableNode::GetTextureDefaultName(void *, void *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
unsigned char Graphics::IRenderableNode::SetFloatParameter(void *, float)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool Graphics::IRenderableNode::SetMatrixParameter(void *, void *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool Graphics::IRenderableNode::SetTextureParameter(void *, void *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool Graphics::IRenderableNode::SetVector4ArrayParameter(int, void *)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
unsigned char Graphics::IRenderableNode::SetVectorParameter(void *, void *)
{
    return 0;
}

// folded in the exe with Stub::ClearDword_0x0 (0x00451780)
__declspec(noinline) Graphics::IRenderableNode::Head::Head() throw() : unk4(0)
{
}
