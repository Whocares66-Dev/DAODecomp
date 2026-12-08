#pragma once
// Size 0x1E0. The constructor initializes the color at +0x1D0 to white.
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "Math/Vector4f.h"
#include <stddef.h>
namespace GraphicsStructures { class ObjectNodeBlueprint; }

namespace GraphicsStructures
{
class ObjectNodeVFXMesh : public GraphicsStructures::ObjectNodeMesh
{
  public:
    virtual ~ObjectNodeVFXMesh(); // 0x0055B490
    virtual void *GetExportValue(int,
                                 unsigned char *); // override slot 14, 0x00559FC0
    // virtual ~ObjectNodeVFXMesh();  // override slot 0 of the table at +4,
    // 0x0055B4D0 (not declared: secondary table) virtual ~ObjectNodeVFXMesh(); //
    // override slot 0 of the table at +8, 0x0055B4E0 (not declared: secondary
    // table) virtual ~ObjectNodeVFXMesh();  // override slot 0 of the table at
    // +12, 0x0055B500 (not declared: secondary table)
    virtual void SetClearColor(void *color) // 0x004597B0, folded with the renderer setter
    {
        memcpy(&vfxColor, color, sizeof(vfxColor));
    }
    virtual void Render(Renderer::RenderContext *context); // 0x0055AA90
    virtual void RenderPasses(Renderer::RenderContext *context, Graphics::MaterialPass *pass, unsigned int index); // 0x0055AAD0
    // virtual ~ObjectNodeVFXMesh();  // override slot 34 of the table at +384,
    // 0x0055B4F0 (not declared: secondary table) virtual ~ObjectNodeVFXMesh(); //
    // override slot 0 of the table at +428, 0x0055B510 (not declared: secondary
    // table)
    static void *Construct(void *where, Object *owner,
                           GraphicsStructures::ObjectNodeBlueprint *blueprint);         // 0x0057CB80
    ObjectNodeVFXMesh(Object *owner, GraphicsStructures::ObjectNodeBlueprint *blueprint); // 0x0055B9E0

    Math::Vector4f vfxColor; // +0x1D0, copied to RenderContext::externalColor
};
} // namespace GraphicsStructures
typedef char GraphicsStructures__ObjectNodeVFXMesh_off_vfxColor
    [offsetof(GraphicsStructures::ObjectNodeVFXMesh, vfxColor) == 0x1D0 ? 1 : -1];
typedef char
    GraphicsStructures__ObjectNodeVFXMesh_size[sizeof(GraphicsStructures::ObjectNodeVFXMesh) == 0x1E0 ? 1 : -1];
