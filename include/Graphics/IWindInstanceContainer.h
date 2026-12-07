#pragma once

namespace GraphicsStructures
{
class CSpeedTreeWind;
}

namespace Graphics
{
class IWindInstance;
}

namespace Graphics
{
class IWindInstanceContainer
{
  public:
    virtual ~IWindInstanceContainer();
    virtual unsigned GetParam() = 0; // slot 1: the instance count (CSpeedTreeWind: mov
                                     // eax,[ecx+0xD4], 0x0050AC40;
                                     // SpeedTreeWorld::GetWindByFraction 0x0052D060 calls it)
    virtual IWindInstance *GetWindInstance(unsigned int index) = 0;
    virtual void Advance(float time, float *cameraDirection, bool a, bool b) = 0;
};
} // namespace Graphics
