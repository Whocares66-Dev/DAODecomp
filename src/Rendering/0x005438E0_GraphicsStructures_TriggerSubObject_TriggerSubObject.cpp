namespace Math {
class Vector4f {
public:
    float x, y, z, w;
};
class CollisionObject {
public:
    virtual ~CollisionObject() {}
};
class CollisionBox : public CollisionObject {
public:
    virtual ~CollisionBox() {}
    int pad4[4];
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace GraphicsStructures {
template <class T>
class Array {
public:
    ~Array();
    int pad[3];
};

class TriggerSubObject : public Graphics::IMemoryFootprint {
public:
    virtual ~TriggerSubObject() throw();
    virtual void GetMemoryFootprint(int* a, int* b);
    Array<Math::Vector4f> triangleCorners;   // +0x4
    Array<Math::Vector4f> points;            // +0x10
    int pad1C;
    Math::CollisionBox collision;         // +0x20
};
}

// FUNCTION: 0x005438E0
GraphicsStructures::TriggerSubObject::~TriggerSubObject() throw()
{
}
