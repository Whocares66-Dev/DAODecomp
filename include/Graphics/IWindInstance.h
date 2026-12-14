#pragma once
#include "GraphicsStructures/CSpeedTreeWind.h"
template <class T> class FixedArray;

namespace Math
{
class Matrix4x4fUA;
}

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
    virtual Math::Matrix4x4fUA *GetWindMatrix(unsigned int index) = 0;
    virtual unsigned int GetLeafAngleMatrixCount() = 0;
    virtual Math::Matrix4x4fUA *GetLeafAngleMatrix(unsigned int index) = 0;
    virtual bool GetRustleAngles(FixedArray<float> *out) = 0;
    virtual bool GetRockAngles(FixedArray<float> *out) = 0;
    virtual float GetElapsedTime() = 0;
    virtual const GraphicsStructures::CSpeedTreeWind::ClothParameters *GetOwnerParameters() = 0;
};
} // namespace Graphics
