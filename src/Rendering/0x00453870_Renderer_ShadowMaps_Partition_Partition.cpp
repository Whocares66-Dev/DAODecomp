#include "Math/CollisionObject.h"  // verified class header (tools/adopt.py)
#include "Math/Plane.h"  // verified class header (tools/adopt.py)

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

// These empty base destructors are inlined at the original call site.
inline Math::CollisionObject::~CollisionObject() {}
inline Math::Plane::~Plane() {}

// The bounds occupy 0x140 bytes in Partition. The shared CollisionObject
// declaration also carries fields beyond the base storage used here.
struct PartitionBoundsStorage {
    unsigned char data[0x140];
    ~PartitionBoundsStorage() {
        ((Math::CollisionObject*)data)->Math::CollisionObject::~CollisionObject();
    }
};

namespace Renderer {
namespace ShadowMaps {

class Partition {
public:
    ~Partition();
    void Reset();

private:
    int pad0[0x150 / 4];
    Math::Plane endPlane;
    PartitionBoundsStorage sliceBounds;
    PartitionBoundsStorage sliceWorldBounds;
    PartitionBoundsStorage casterBounds;
    PartitionBoundsStorage previousCasterBounds;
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
