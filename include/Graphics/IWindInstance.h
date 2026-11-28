#pragma once

namespace Graphics
{
class IWindInstance
{
  public:
    virtual ~IWindInstance()
    {
    }
    virtual float GetStrength() = 0;
    virtual void GetSmoothedOscillationValues(float *out3) = 0;
    virtual void vf0C() = 0;
    virtual void *GetWindMatrix(unsigned int index) = 0;
    virtual void vf14() = 0;
    virtual void *GetLeafAngleMatrix(unsigned int index) = 0;
    virtual bool GetRustleAngles(void *out) = 0;
    virtual bool GetRockAngles(void *out) = 0;
    virtual float GetElapsedTime() = 0;
    virtual void *GetOwnerParameters() = 0;
};
} // namespace Graphics
