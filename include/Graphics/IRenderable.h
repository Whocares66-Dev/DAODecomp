#pragma once

namespace Graphics {
class IRenderable {
public:
    virtual void UpdateTransforms() = 0;
    virtual void vf04() = 0;
    virtual void GetAnimatable() = 0;
    virtual void GetPlace() = 0;
    virtual void GetOrientation() = 0;
    virtual void GetBounds() = 0;
    virtual void GetWorldBoundingBoxCorners() = 0;
    virtual void GetWorldBoundingSphere() = 0;
    virtual ~IRenderable();
};
}
