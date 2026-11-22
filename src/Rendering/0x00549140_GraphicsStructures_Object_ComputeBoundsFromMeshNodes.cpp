#include "Graphics/IAnimatable.h"
// Candidate for 0x00549140 GraphicsStructures::Object::ComputeBoundsFromMeshNodes. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Math {
struct Vector4f {
 float x,y,z,w;
 Vector4f():x(0.0f),y(0.0f),z(0.0f) {}
};
struct __declspec(align(16)) Vector3f {
    float x;
    float y;
    float z;
    Vector3f() {}
    Vector3f(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

__declspec(align(16)) class AABB {
public:
    virtual ~AABB() {}
    int pad[(0x110 - 4) / 4];
    Vector4f min;
    Vector4f max;
    Vector4f unk130;
};

}

namespace Math {
__declspec(align(16)) class Sphere {
public:
 virtual ~Sphere() {}
 int pad0[3];
 Vector4f center;
 float radius;
 Sphere();
};
}
namespace ECBase {
template<class T>
class ECDynArray {
public:
    void* unk0;
    T* first;
    T* last;
    void* end;

    T* data() const {
        T* p = first;
        if (size() != 0) {
            if (p > last) _invalid_parameter_noinfo();
            if (p >= last) _invalid_parameter_noinfo();
            return p;
        }
        return 0;
    }
    int size() const {
        return first == 0 ? 0 : (int)(last - first);
    }
    bool empty() const {
        return size() == 0;
    }
    T const& operator[](unsigned int i) const {
        T* p = first;
        T* const* finish = &last;
        if (p > *finish) _invalid_parameter_noinfo();
        if (p + i >= *finish) _invalid_parameter_noinfo();
        return p[i];
    }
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

namespace Graphics {

class IRenderable { public: virtual void UpdateTransforms(ECBase::ECDynArray<IRenderableNode*>**) = 0; };
}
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
    virtual bool vf84();
    virtual void vf88(Math::Sphere* sphere, Math::AABB* aabb);
    int pad[(0x180 - 4) / 4];
    Graphics::IRenderableNode renderable;
};

class Object : public Graphics::IAnimatable, public Graphics::IRenderable {
public:
    void ComputeBoundsFromMeshNodes(float* minOut, float* maxOut);
private:
    int pad[(0x100 - 8) / 4];
    Math::Vector4f place;
};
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
    UpdateTransforms(&nodes);
    unsigned int count = nodes->size();
    Graphics::IRenderableNode* const* data = nodes->data();

    Math::AABB aabb;
    Math::Sphere sphere;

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
            GraphicsStructures::ObjectNode* objNode = (GraphicsStructures::ObjectNode*)((char*)rnode - 0x180);
            if (objNode->vf84()) {
                objNode->vf88(&sphere, &aabb);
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

