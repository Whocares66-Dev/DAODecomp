#include <windows.h>

namespace Umbra {
class ReferenceCount {
public:
    void release();
};
}

namespace std {
template <class T>
class vector {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
private:
    int pad[4];
};
}

namespace Math {
class CollisionObject {
public:
    virtual ~CollisionObject() {}
private:
    int pad[0x140 / 4 - 1];
};

class Plane {
public:
    virtual ~Plane() {}
private:
    int pad[0x20 / 4 - 1];
};
}

namespace Renderer {
namespace ShadowMaps {

class Partition {
public:
    ~Partition();
    void Reset();

private:
    int pad0[0x150 / 4];
    Math::Plane endPlane;
    Math::CollisionObject sliceBounds;
    Math::CollisionObject sliceWorldBounds;
    Math::CollisionObject casterBounds;
    Math::CollisionObject previousCasterBounds;
    int pad1[(0x67C - 0x530 - 0x140) / 4];
    unsigned int casterCount;
    void* umbraCamera;
    int pad2[(0x6B4 - 0x680 - 4) / 4];
    std::vector<void*> invisibleCasters;
};

}
}

// FUNCTION: 0x00453870
Renderer::ShadowMaps::Partition::~Partition()
{
    Reset();
    ((Umbra::ReferenceCount*)umbraCamera)->release();
    umbraCamera = 0;
}
