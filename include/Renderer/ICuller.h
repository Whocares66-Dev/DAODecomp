#pragma once
#include <new>
namespace Math {
class CollisionObject {
public:
    virtual ~CollisionObject() {}
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C() = 0;
    virtual bool IntersectSegment(void*, void*, void*, void*, void*) = 0;
    virtual void SetMatrixA(void*);
    virtual void SetMatrixB(void*);
};
class AABB : public CollisionObject {
public:
    virtual void vf0C();
    virtual bool IntersectSegment(void*, void*, void*, void*, void*);
};
}
namespace Renderer {
class ICuller {
public:
    virtual void SetCamera() = 0;
    virtual void vf04() = 0;
    virtual ~ICuller();
    virtual void FilterNodes() = 0;
    virtual void FilterObjects() = 0;
    virtual void TestNode() = 0;
    virtual void TestObject() = 0;
    virtual void TestSphere() = 0;
    static void* Create(int kind);
    int pad0[7];
    Math::AABB collision;
};
}



