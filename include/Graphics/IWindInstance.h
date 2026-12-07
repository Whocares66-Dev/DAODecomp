#pragma once
template <class T> class FixedArray;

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
    virtual unsigned int GetWindMatrixCount() = 0;
    virtual void *GetWindMatrix(unsigned int index) = 0;
    virtual unsigned int GetLeafAngleMatrixCount() = 0;
    virtual void *GetLeafAngleMatrix(unsigned int index) = 0;
    virtual bool GetRustleAngles(FixedArray<float> *out) = 0;
    virtual bool GetRockAngles(void *out) = 0;
    virtual float GetElapsedTime() = 0;
    virtual void *GetOwnerParameters() = 0;
};
} // namespace Graphics
