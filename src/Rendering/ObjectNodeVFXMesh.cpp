#include "GraphicsStructures/ObjectNodeVFXMesh.h"
#include "Renderer/RenderContext.h"
#include <new>

namespace GraphicsStructures
{

// FUNCTION: 0x00559FC0
void *ObjectNodeVFXMesh::GetExportValue(int type, unsigned char *found)
{
    if (found != 0)
    {
        *found = 0;
    }
    if (type == 0x24)
    {
        return &field1D0;
    }
    return ObjectNode::GetExportValue(type, found);
}

// FUNCTION: 0x0055AA90
void ObjectNodeVFXMesh::Render(void *context)
{
    Math::Vector4f &color = static_cast<Renderer::RenderContext *>(context)->externalColor;
    color.x = field1D0.x;
    color.y = field1D0.y;
    color.z = field1D0.z;
    color.w = field1D0.w;
    ObjectNodeMesh::Render(context);
}

// FUNCTION: 0x0055AAD0
void ObjectNodeVFXMesh::RenderPasses(void *context, void *pass, void *index)
{
    Math::Vector4f &color = static_cast<Renderer::RenderContext *>(context)->externalColor;
    color.x = field1D0.x;
    color.y = field1D0.y;
    color.z = field1D0.z;
    color.w = field1D0.w;
    ObjectNodeMesh::RenderPasses(context, pass, index);
}

// FUNCTION: 0x0057CB80
void *ObjectNodeVFXMesh::Construct(void *where, void *owner, void *blueprint)
{
    return new (where) ObjectNodeVFXMesh(owner, blueprint);
}

} // namespace GraphicsStructures

// FUNCTION: 0x0055B490
GraphicsStructures::ObjectNodeVFXMesh::~ObjectNodeVFXMesh()
{
}

// FUNCTION: 0x0055B9E0
GraphicsStructures::ObjectNodeVFXMesh::ObjectNodeVFXMesh(void *owner, void *blueprint)
    : ObjectNodeMesh(owner, blueprint), field1D0(1.0f, 1.0f, 1.0f, 1.0f)
{
}
