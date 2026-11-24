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
    virtual void GetBounds(float* minOut, float* maxOut, bool toWorld) = 0;  // slot 5 (GraphicsStructures::Object 0x00549B80)
    virtual void GetWorldBoundingBoxCorners() = 0;
    virtual void GetWorldBoundingSphere() = 0;
    virtual ~IRenderable();
};
}
