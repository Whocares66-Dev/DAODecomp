#pragma once

namespace Math { class Vector4f; }
namespace ECBase { template<class T> class ECDynArray; }

namespace Graphics {
class IAnimatable;
class IRenderableNode;

class IRenderable {
public:
    virtual bool UpdateTransforms(ECBase::ECDynArray<IRenderableNode*>** renderableNodesOut) = 0;  // slot 0 (Object 0x00548ED0)
    virtual void vf04() = 0;
    virtual IAnimatable* GetAnimatable() = 0;
    virtual void GetPlace() = 0;
    virtual void GetOrientation() = 0;
    virtual void GetBounds(float* minOut, float* maxOut, bool toWorld) = 0;  // slot 5 (GraphicsStructures::Object 0x00549B80)
    virtual void GetWorldBoundingBoxCorners() = 0;
    virtual bool GetWorldBoundingSphere(Math::Vector4f* center, float* radius) = 0;  // slot 7 (Object 0x00545540)
    virtual ~IRenderable();
};
}
