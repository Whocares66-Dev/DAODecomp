#pragma once

namespace FacialAnimation {
class IFaceAnimatable {
public:
    virtual ~IFaceAnimatable();
    virtual void vfunction1() = 0;
    virtual void vfunction2() = 0;
    virtual void vfunction3() = 0;
    virtual void vfunction4() = 0;
};
}
