#pragma once

namespace Graphics {
class IAnimatableNode {
public:
    virtual ~IAnimatableNode();
    virtual void GetModelSpaceMatrix() = 0;
    virtual void GetWorldTranslation(float*) = 0;
    virtual void GetWorldRotation(float*) = 0;
    virtual void UpdateAndGetWorldTranslation(float*) = 0;
    virtual void UpdateAndGetWorldRotation(float*) = 0;
    virtual void EnsureTransformsUpdated() = 0;
    virtual void GetVertexStreamMask() = 0;
    virtual void GetLocalTranslation() = 0;
    virtual void GetBindMatrices(float*, float*) = 0;
    virtual void* GetName() = 0;
    virtual void vf2C();
    virtual void vf30();
};
}
