#pragma once
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <dao_x87.h>
#include "Math/Matrix4x4f.h"
#include "Math/Matrix4x4fArray.h"
#include "Math/VectorUA4f.h"
#include "Graphics/IWindInstance.h"
#include "FixedArray.h"
#include "GraphicsStructures/CSpeedTreeWind.h"
namespace GraphicsStructures
{
class CSpeedTreeWind::WindInstance : public Graphics::IWindInstance
{
  public:
    struct Smoother
    {
        union {
            float target;
            float x;
        };
        union {
            float value;
            float y;
        };
        union {
            float previousDelta;
            float z;
        };
        union {
            float previousTimeStep;
            float w;
        };
        Smoother();
        void Advance(float, float, float);
    };
    struct Oscillation
    {
        float phase;
        FixedArray<unsigned> angles;
        inline ~Oscillation();
        Oscillation() : phase(0.0f), angles(0)
        {
        }
        FixedArray<float> &Values()
        {
            return *(FixedArray<float> *)&angles;
        }
        void Fill(OscillationParameters *, float, float);
    };
    WindInstance(CSpeedTreeWind *owner);
    virtual ~WindInstance();
    virtual float GetStrength();
    virtual void GetSmoothedOscillationValues(float *);
    virtual unsigned int GetWindMatrixCount(); // 0x00866CA0
    virtual void *GetWindMatrix(unsigned);
    virtual unsigned int GetLeafAngleMatrixCount(); // 0x0086E100
    virtual void *GetLeafAngleMatrix(unsigned);
    virtual bool GetRustleAngles(FixedArray<float> *);
    virtual bool GetRockAngles(void *);
    virtual float GetElapsedTime();
    virtual void *GetOwnerParameters();
    void SetMatrixAndLeafAngleCounts(int, int);
    void Advance(float, float *, bool, bool);
    static float s_phaseRate;
    CSpeedTreeWind *owner;
    float lastUpdateTime, gustStrength, gustEndTime;
    Oscillation branchOscillationX, branchOscillationY, leafRock, leafRustle;
    Smoother v44, v54, v64, v74;
    float bendAngle;
    Math::Matrix4x4fArray windMatrices, leafAngleMatrices;
    float phase;
};
} // namespace GraphicsStructures
