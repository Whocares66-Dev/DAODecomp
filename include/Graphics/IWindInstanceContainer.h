#pragma once

namespace GraphicsStructures {
class CSpeedTreeWind;
}

namespace Graphics {
class IWindInstanceContainer {
public:
    virtual ~IWindInstanceContainer();
    virtual void GetParam() = 0;
    virtual GraphicsStructures::CSpeedTreeWind* GetWindInstance(unsigned int index) = 0;
    virtual void Advance(float time, void* cameraDirection, bool a, bool b) = 0;
};
}
