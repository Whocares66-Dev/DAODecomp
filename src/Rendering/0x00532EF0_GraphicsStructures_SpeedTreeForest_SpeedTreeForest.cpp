// AABB carries its own, smaller CollisionObject base declaration.
#define CollisionObject CollisionObjectWithBounds
#include "Math/CollisionObject.h"
#undef CollisionObject
#include "Math/AABB.h"
// Sphere's vector has the same components but different alignment.
#define Vector4f SphereVector4f
#include "Math/Sphere.h"
#undef Vector4f

inline Math::CollisionObject::~CollisionObject() {}
inline Math::Sphere::~Sphere() {}
namespace std {
template<class T> class vector {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

namespace Renderer {
class LightState {
public:
    ~LightState();
    int pad[0x220 / 4];
};
}

class Culler {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void Release(int flags);
};

class Obj5F0 {
public:
    virtual ~Obj5F0();
};

class SubmitDriver {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void Render(void*); virtual void* GetMaterialInstance(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void GetUserParamName(void*); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58();
    virtual void vf5C(void* p);
    virtual void vf60(); virtual void vf64(); virtual void vf68();
    virtual void vf6C(void* p);
};

namespace Graphics {
void* GetSubmitDriver();
class IRenderableNode {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void Render(void*); virtual void* GetMaterialInstance(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void GetUserParamName(void*); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual bool GetWorldBoundingSphere(void*);
    virtual void vf80(); virtual void vf84();
    virtual ~IRenderableNode();
    int pad[0x34 / 4];
};
}

namespace GraphicsStructures {
class SpeedTreeForest : public Graphics::IRenderableNode {
public:
    virtual ~SpeedTreeForest();
    virtual void Render(void*); virtual void* GetMaterialInstance(); virtual bool GetWorldBoundingSphere(void*);
    std::vector<void*> modelGroups;
    unsigned int drawFlags;
    std::wstring name;
    int pad0[(0x100 - 0x68) / 4];
    Culler* culler;
    int pad1[(0x110 - 0x104) / 4];
    Math::Sphere bounds;
    Renderer::LightState lightState;
    Math::AABB cameraBounds1;
    struct CameraBounds : Math::AABB { ~CameraBounds() {} } cameraBounds;
    void* unk5E0;
    void* unk5E4;
    void* unk5E8;
    int pad2[(0x5F0 - 0x5EC) / 4];
    Obj5F0* unk5F0;
    void* unk5F4;
    int pad3[(0x600 - 0x5F8) / 4];
};
}

// FUNCTION: 0x00532EF0
GraphicsStructures::SpeedTreeForest::~SpeedTreeForest()
{
    if (culler != 0) {
        culler->Release(1);
    }
    culler = 0;
    if (unk5F0 != 0) {
        delete unk5F0;
    }
    void* p = unk5F4;
    unk5F0 = 0;
    if (p != 0) {
        delete p;
        unk5F4 = 0;
    }
    SubmitDriver* d = (SubmitDriver*)Graphics::GetSubmitDriver();
    if (unk5E0 != 0) {
        d->vf5C(unk5E0);
        unk5E0 = 0;
    }
    if (unk5E4 != 0) {
        d->vf5C(unk5E4);
        unk5E4 = 0;
    }
    if (unk5E8 != 0) {
        d->vf6C(unk5E8);
        unk5E8 = 0;
    }
}

