#pragma once

namespace FacialAnimation {
class IFaceAnimatableNode {
public:
    virtual ~IFaceAnimatableNode();
    virtual void SetFaceFXTransform(const float*, const float*, int) = 0;
    virtual void GetOrCreateVector4ArrayParameter() = 0;
    virtual int SetVector4ArrayParameter(void*, const wchar_t*, void*) = 0;
};
}
