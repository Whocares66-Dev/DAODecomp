// Candidate for 0x00545830 GraphicsStructures::Object::ShowBoundsBox.

#include "Math/VectorUA4f.h"
#include "Graphics/IAnimatable.h"
#include "Graphics/IRenderable.h"
namespace Math {
struct __declspec(align(16)) Vector4f {
    float x;
    float y;
    float z;
    float w;
};

}

namespace Graphics { class IBaseObject; class ISceneInstance; class IRenderableNode; }
namespace GraphicsStructures { class Object; }
namespace GraphicsStructures {
class ObjectNode {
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
    virtual void vf24();
    virtual void* GetName();
};

Graphics::IBaseObject* CreateBoxPrimitive(const Math::Vector4f* corner, const Math::Vector4f* size, int physics, int ownerId, int flagA, int flagB, float lifetime);
void SetPrimitiveColor(const void* colour);
void SetPrimitiveMaterialFlags(int wireframe, int flagB);
}

namespace Graphics {
class ISceneInstance {
public:
    void AddObject(IBaseObject* obj, bool flag);
    void RemoveObject(void* obj, bool flag);
};

class IBaseObject {
public:
    virtual ~IBaseObject();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void SetFlagBits(unsigned int bits);
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void AttachToObjectNode(GraphicsStructures::Object* owner, GraphicsStructures::ObjectNode* node, void* name, void* position, void* rotation);
};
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
            ((Graphics::IBaseObject*)((char*)boundsBox + 8))->AttachToObjectNode(this, node, node->GetName(), 0, 0);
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

