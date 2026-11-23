#pragma once

namespace Graphics {
class IAnimatable;

class IRenderable {
public:
    virtual void UpdateTransforms() = 0;
    virtual void vf04() = 0;
    virtual IAnimatable* GetAnimatable() = 0;
    virtual void GetPlace() = 0;
    virtual void GetOrientation() = 0;
    virtual void GetBounds() = 0;
    virtual void GetWorldBoundingBoxCorners() = 0;
    virtual void GetWorldBoundingSphere() = 0;
    virtual ~IRenderable();
};
}
