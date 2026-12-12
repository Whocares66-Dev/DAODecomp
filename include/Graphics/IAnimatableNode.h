#pragma once

class Quaternion;
struct Vector3f;
namespace Math
{
class Matrix4x4f;
}

namespace ECBase
{
class ECString;
}
namespace Graphics
{
class IRenderableNode;
}

namespace Graphics
{
class IAnimatableNode
{
  public:
    virtual ~IAnimatableNode()
    {
    }
    virtual Math::Matrix4x4f *GetModelSpaceMatrix() = 0;
    virtual void GetWorldTranslation(float *) = 0;
    virtual void GetWorldRotation(Quaternion *) = 0;
    virtual void UpdateAndGetWorldTranslation(float *) = 0;
    virtual void UpdateAndGetWorldRotation(Quaternion *) = 0;
    virtual bool EnsureTransformsUpdated() = 0;
    virtual Quaternion *GetLocalRotation() = 0;
    virtual Vector3f *GetLocalTranslation() = 0;
    virtual void GetBindMatrices(Math::Matrix4x4f *, Math::Matrix4x4f *) = 0;
    virtual ECBase::ECString *GetName() = 0;
    virtual Graphics::IRenderableNode *vf2C();
    virtual int vf30();
};
} // namespace Graphics
