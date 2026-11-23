#pragma once
#include <new>
#include "Math/AABB.h"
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
    int pad0[4];
    Math::AABB collision;
};
}



