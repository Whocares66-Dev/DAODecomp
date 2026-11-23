#include "Graphics/IAnimatable.h"
#include "Math/Sphere.h"
#define Vector4f BoxVector4f
#include "Math/AABB.h"
#undef Vector4f
#include "Graphics/IRenderable.h"
// ObjectNode carries private declarations for these dependencies.
#define Vector4f NodeVector4f
#define Sphere NodeSphere
#define Object NodeOwner
#include "GraphicsStructures/ObjectNode.h"
#undef Object
#undef Sphere
#undef Vector4f

__forceinline Math::CollisionObject::~CollisionObject() {}
__forceinline Math::AABB::AABB()
    : min(BoxVector4f::ZeroXYZ), max(BoxVector4f::ZeroXYZ), center(BoxVector4f::ZeroXYZ) {}
__forceinline Math::Sphere::~Sphere() {}

namespace Math {
struct __declspec(align(16)) Vector3f {
    float x;
    float y;
    float z;
    Vector3f() {}
    Vector3f(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

}

namespace Graphics {
class IRenderableNode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual const float* vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual int vf1C();
};

}

namespace GraphicsStructures {
class BoundsMeshNode : public ObjectNode {
public:
    Graphics::IRenderableNode renderable;
    virtual bool HasMeshBounds();
    virtual void GetMeshBounds(Math::Sphere*, Math::AABB*);
};

class Object : public Graphics::IAnimatable, public Graphics::IRenderable {
public:
    void ComputeBoundsFromMeshNodes(float* minOut, float* maxOut);
private:
    int pad[(0x100 - 8) / 4];
    Math::Vector4f place;
};
}

template<class T>
__forceinline T* NodeData(const ObjectNodeStorage::Array<T>* nodes)
{
    T* p = nodes->first;
    if (nodes->size() != 0) {
        if (p > nodes->last) _invalid_parameter_noinfo();
        if (p >= nodes->last) _invalid_parameter_noinfo();
        return p;
    }
    return 0;
}

__forceinline void SetVec3(float* out, float x, float y, float z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

// FUNCTION: 0x00549140
void GraphicsStructures::Object::ComputeBoundsFromMeshNodes(float* minOut, float* maxOut)
{
    ECBase::ECDynArray<Graphics::IRenderableNode*>* nodes;
    Graphics::IRenderable* renderable = reinterpret_cast<Graphics::IRenderable*>(reinterpret_cast<char*>(this) + sizeof(Graphics::IAnimatable));
    typedef void (__thiscall *GetNodes)(Graphics::IRenderable*, ECBase::ECDynArray<Graphics::IRenderableNode*>**);
    (*reinterpret_cast<GetNodes**>(renderable))[0](renderable, &nodes);
    unsigned int count = nodes->size();
    Graphics::IRenderableNode* const* data = NodeData(nodes);

    struct BoxStorage {
        int words[sizeof(Math::AABB) / sizeof(int)];
        __forceinline BoxStorage() { ((Math::AABB*)words)->Math::AABB::AABB(); }
        ~BoxStorage() { ((Math::AABB*)words)->Math::AABB::~AABB(); }
    };
    __declspec(align(16)) BoxStorage box;
    Math::AABB& aabb = *reinterpret_cast<Math::AABB*>(box.words);
    struct SphereStorage {
        int words[sizeof(Math::Sphere) / sizeof(int)];
        __forceinline SphereStorage() { ((Math::Sphere*)words)->Math::Sphere::Sphere(); }
        ~SphereStorage() { ((Math::Sphere*)words)->Math::Sphere::~Sphere(); }
    };
    __declspec(align(16)) SphereStorage sphereStorage;
    Math::Sphere& sphere = *reinterpret_cast<Math::Sphere*>(sphereStorage.words);

    minOut[0] = 0.0f;
    minOut[1] = 0.0f;
    minOut[2] = 0.0f;
    bool first = true;
    maxOut[0] = 0.0f;
    maxOut[1] = 0.0f;
    maxOut[2] = 0.0f;

    for (unsigned int i = 0; i < count; ++i) {
        Graphics::IRenderableNode* rnode = data[i];
        if (rnode->vf1C() == 1) {
            BoundsMeshNode* objNode = reinterpret_cast<BoundsMeshNode*>(reinterpret_cast<char*>(rnode) - offsetof(BoundsMeshNode, renderable));
            if (objNode->HasMeshBounds()) {
                objNode->GetMeshBounds(&sphere, &aabb);
                const float* m = objNode->renderable.vf08();
                Math::Vector3f pos(m[3], m[7], m[11]);
                if (first) {
                    first = false;
                    SetVec3(minOut,
                        (pos.x + aabb.min.x) - place.x,
                        (pos.y + aabb.min.y) - place.y,
                        (pos.z + aabb.min.z) - place.z);
                    SetVec3(maxOut,
                        (aabb.max.x + pos.x) - place.x,
                        (aabb.max.y + pos.y) - place.y,
                        (aabb.max.z + pos.z) - place.z);
                }

                __declspec(align(16)) Math::Vector4f nodeMin;
                nodeMin.x = (pos.x + aabb.min.x) - place.x;
                nodeMin.y = (pos.y + aabb.min.y) - place.y;
                nodeMin.z = (pos.z + aabb.min.z) - place.z;
                minOut[0] = (nodeMin.x < minOut[0]) ? nodeMin.x : minOut[0];
                minOut[1] = (nodeMin.y < minOut[1]) ? nodeMin.y : minOut[1];
                minOut[2] = (nodeMin.z < minOut[2]) ? nodeMin.z : minOut[2];



                nodeMin.x = (pos.x + aabb.max.x) - place.x;
                nodeMin.y = (pos.y + aabb.max.y) - place.y;
                nodeMin.z = (pos.z + aabb.max.z) - place.z;
                maxOut[0] = (nodeMin.x > maxOut[0]) ? nodeMin.x : maxOut[0];
                maxOut[1] = (nodeMin.y > maxOut[1]) ? nodeMin.y : maxOut[1];
                maxOut[2] = (nodeMin.z > maxOut[2]) ? nodeMin.z : maxOut[2];
            }
        }
    }
}

