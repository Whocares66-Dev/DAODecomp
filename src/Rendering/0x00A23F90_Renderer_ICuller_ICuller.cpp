// Candidate for 0x00A23F90 Renderer::ICuller::~ICuller. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Math {
class CollisionObject {
public:
    virtual ~CollisionObject() {}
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
    int pad0[7];
    Math::CollisionObject collision;
};
}

// FUNCTION: 0x00A23F90
Renderer::ICuller::~ICuller() {}
