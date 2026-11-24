// Candidate for 0x00545830 GraphicsStructures::Object::ShowBoundsBox.
#include <new>
#include "Math/VectorUA4f.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Graphics/ISceneInstance.h"

namespace GraphicsStructures {
Graphics::IBaseObject* CreateBoxPrimitive(const Math::Vector4f* corner, const Math::Vector4f* size, int physics, int ownerId, int flagA, int flagB, float lifetime);
void SetPrimitiveColor(const void* colour);
void SetPrimitiveMaterialFlags(int wireframe, int flagB);
}

namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual Graphics::ISceneInstance* GetCurrentScene();
};
}

extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00545830
void GraphicsStructures::Object::ShowBoundsBox(bool show, Graphics::ISceneInstance* scene)
{
    if (scene == 0) {
        scene = g_graphics->GetCurrentScene();
    }
    if (show) {
        if (boundsBox == 0) {
            struct { Math::Vector4f size, corner; } bounds;
            SetPrimitiveColor(&((Math::VectorUA4f*)&bounds.corner)->Math::VectorUA4f::VectorUA4f(1.0f, 1.0f, 0.0f, 1.0f));
            SetPrimitiveMaterialFlags(1, 1);
            bounds.size.x = boundsMax.x;
            bounds.size.y = boundsMax.y;
            bounds.size.z = boundsMax.z;
            
            bounds.corner.x = boundsMin.x;
            bounds.corner.y = boundsMin.y;
            bounds.corner.z = boundsMin.z;
            Object* box = static_cast<Object*>(CreateBoxPrimitive(&bounds.corner, &bounds.size, 0, -1, 0, 0, 10.0f));
            GraphicsStructures::ObjectNode* node = rootNode;
            boundsBox = box;
            boundsBox->AttachToObjectNode(this, node, static_cast<const ECBase::ECString*>(node->GetName()), 0, 0);
            if (renderableNodes.size() == 0) {
                boundsBox->SetFlagBits(0x1000);
            }
            scene->AddObject(static_cast<Graphics::IBaseObject*>(boundsBox), true);
        }
    } else if (boundsBox != 0) {
        scene->RemoveObject(static_cast<Graphics::IBaseObject*>(boundsBox), false);
        Object* box = boundsBox;
        if (box != 0) {
            delete box;
        }
        boundsBox = 0;
    }
}

