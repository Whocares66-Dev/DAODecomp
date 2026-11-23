#include <new>
// Candidate for 0x00545830 GraphicsStructures::Object::ShowBoundsBox.

#include "Math/VectorUA4f.h"
// Both headers carry partial declarations for their own dependencies.
#define Object NodeOwner
#include "GraphicsStructures/ObjectNode.h"
#undef Object

#include <new>
namespace GraphicsStructures { class Object; }
typedef GraphicsStructures::Object BoundsBoxOwner;
typedef ECBase::ECString BoundsNodeName;
#define Object SceneObject
// The scene header identifies this virtual slot but omits its parameters.
#define vfF0() vfF0(BoundsBoxOwner*, GraphicsStructures::ObjectNode*, BoundsNodeName*, void*, void*)
#define Vector3 SceneVector3
#define Quaternion SceneQuaternion
#define Vector4f SceneVector4f
#include <utility>
namespace SceneStd { using ::std::pair; }
#define std SceneStd
#define ECBase SceneECBase
#define Core SceneCore
#include "Graphics/ISceneInstance.h"
#undef vfF0
#undef Core
#undef ECBase
#undef std
#undef Vector4f
#undef Quaternion
#undef Vector3
#undef Object
namespace Graphics { class IRenderableNode; }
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

namespace GraphicsStructures {
class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject {
public:
    virtual ~Object();
    void ShowBoundsBox(bool show, Graphics::ISceneInstance* scene);
private:
    int pad0[(0x58-12) / 4];
    GraphicsStructures::ObjectNode* rootNode;
    int pad1[2];
    Graphics::IRenderableNode** renderableFirst;
    Graphics::IRenderableNode** renderableLast;
    int pad2[(0x140 - 0x6c) / 4];
    Math::Vector4f boundsMin;
    Math::Vector4f boundsMax;
    int pad3[(0x250 - 0x160) / 4];
    Object* boundsBox;
    Graphics::ISceneInstance* sceneInstance;
};
}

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
            ((Graphics::IBaseObject*)((char*)boundsBox + 8))->vfF0(this, node, static_cast<BoundsNodeName*>(node->GetName()), 0, 0);
            Graphics::IRenderableNode** first = renderableFirst;
            unsigned count = first == 0 ? 0 : renderableLast - first;
            if (count == 0) {
                ((Graphics::IBaseObject*)((char*)boundsBox + 8))->SetFlagBits(0x1000);
            }
            scene->AddObject(static_cast<Graphics::IBaseObject*>(boundsBox), true);
        }
    } else if (boundsBox != 0) {
        scene->RemoveObject((char*)boundsBox + 8, false);
        Object* box = boundsBox;
        if (box != 0) {
            delete box;
        }
        boundsBox = 0;
    }
}

