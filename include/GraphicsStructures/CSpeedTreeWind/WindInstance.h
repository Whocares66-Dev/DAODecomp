#pragma once
#include <string.h>
#include "dao_vc8_intrin.h"
#include <math.h>
#include <stdlib.h>
#include <dao_x87.h>
#include "Math/Matrix4x4f.h"
#include "Math/Matrix4x4fArray.h"
#include "Math/VectorUA4f.h"
#include "Graphics/IWindInstance.h"
#include "ECBase/ECStaticArray.h"
#include "FixedArray.h"
#include "GraphicsStructures/CSpeedTreeWind.h"
struct S1
{
    float a;
    S1() : a(0.0f)
    {
    }
};
namespace GraphicsStructures
{
class CSpeedTreeWind::WindInstance : public Graphics::IWindInstance
{
  public:
    struct Smoother
    {
        float target, value, previousDelta, previousTimeStep;
        void Advance(float, float, float);
    };
    struct Oscillation
    {
        float phase;
        ECBase::ECStaticArray<float> values;
        void Fill(void *, float, float);
    };
    WindInstance(void *owner);
    virtual ~WindInstance();
    virtual float GetStrength();
    virtual void GetSmoothedOscillationValues(float *);
    virtual unsigned int GetWindMatrixCount(); // 0x00866CA0
    virtual void *GetWindMatrix(unsigned);
    virtual unsigned int GetLeafAngleMatrixCount(); // 0x0086E100
    virtual void *GetLeafAngleMatrix(unsigned);
    virtual bool GetRustleAngles(void *);
    virtual bool GetRockAngles(void *);
    virtual float GetElapsedTime();
    virtual void *GetOwnerParameters();
    void SetMatrixAndLeafAngleCounts(int, int);
    void Advance(float, float *, bool, bool);
    static float s_phaseRate;
    CSpeedTreeWind *owner;
    float lastUpdateTime, gustStrength, gustEndTime;
    S1 s14;
    FixedArray<unsigned> branchOscillationXAngles;
    float branchOscillationYPhase;
    FixedArray<unsigned> branchOscillationYAngles;
    float leafRockPhase;
    FixedArray<unsigned> rockAngles;
    float leafRustlePhase;
    FixedArray<unsigned> rustleAngles;
    Math::VectorUA4f v44, v54, v64, v74;
    float bendAngle;
    Math::Matrix4x4fArray windMatrices, leafAngleMatrices;
    float phase;
};
} // namespace GraphicsStructures
