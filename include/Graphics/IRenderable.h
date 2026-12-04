#pragma once

namespace Math
{
class Vector4f;
}
class Quaternion;
namespace ECBase
{
template <class T> class ECDynArray;
}

namespace Graphics
{
class IAnimatable;
class IRenderableNode;

class IRenderable
{
  public:
    virtual bool UpdateTransforms(
        ECBase::ECDynArray<IRenderableNode *> **renderableNodesOut) = 0;     // slot 0 (Object 0x00548ED0)
    virtual ECBase::ECDynArray<IRenderableNode *> *GetRenderableNodes() = 0; // slot 1 (Object 0x0054F890:
                                                                             // &renderableNodes; name INFERRED, the
                                                                             // code folded as folded get address 0x5C)
    virtual IAnimatable *GetAnimatable() = 0;
    virtual Math::Vector4f GetPlace() = 0;   // slot 3 (Object 0x0054F6F0: by value,
                                             // hidden return pointer, ret 4)
    virtual Quaternion GetOrientation() = 0; // slot 4 (Object 0x0054F720: by value)
    virtual void GetBounds(float *minOut, float *maxOut,
                           bool toWorld) = 0; // slot 5 (GraphicsStructures::Object 0x00549B80)
    // slot 6 (Object 0x00543010: eight corner pointers, ret 0x20)
    virtual void GetWorldBoundingBoxCorners(Math::Vector4f *c0, Math::Vector4f *c1, Math::Vector4f *c2,
                                            Math::Vector4f *c3, Math::Vector4f *c4, Math::Vector4f *c5,
                                            Math::Vector4f *c6, Math::Vector4f *c7) = 0;
    virtual bool GetWorldBoundingSphere(Math::Vector4f *center,
                                        float *radius) = 0; // slot 7 (Object 0x00545540)
    virtual ~IRenderable()
    {
    }
};
} // namespace Graphics
