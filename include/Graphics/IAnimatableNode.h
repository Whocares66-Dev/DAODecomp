#pragma once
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
    virtual int *GetModelSpaceMatrix() = 0;
    virtual void GetWorldTranslation(float *) = 0;
    virtual void GetWorldRotation(float *) = 0;
    virtual void UpdateAndGetWorldTranslation(float *) = 0;
    virtual void UpdateAndGetWorldRotation(float *) = 0;
    virtual bool EnsureTransformsUpdated() = 0;
    virtual int *GetVertexStreamMask() = 0;
    virtual int *GetLocalTranslation() = 0;
    virtual void GetBindMatrices(float *, float *) = 0;
    virtual ECBase::ECString *GetName() = 0;
    virtual Graphics::IRenderableNode *vf2C();
    virtual int vf30();
};
} // namespace Graphics
