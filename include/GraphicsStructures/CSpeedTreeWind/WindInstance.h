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
        float target;           // +0x00
        float value;            // +0x04
        float previousDelta;    // +0x08
        float previousTimeStep; // +0x0C
        Smoother();
        void Advance(float dt, float response, float limit);
    };
    struct Oscillation
    {
        float phase;
        FixedArray<float> angles;
        inline ~Oscillation();
        Oscillation() : phase(0.0f), angles(0)
        {
        }
        void Fill(OscillationParameters *params, float dt, float strength);
    };
    WindInstance(CSpeedTreeWind *owner);
    virtual ~WindInstance();
    virtual float GetStrength();
    virtual void GetSmoothedOscillationValues(float *);
    virtual unsigned int GetWindMatrixCount(); // 0x00866CA0
    virtual Math::Matrix4x4fUA *GetWindMatrix(unsigned);
    virtual unsigned int GetLeafAngleMatrixCount(); // 0x0086E100
    virtual Math::Matrix4x4fUA *GetLeafAngleMatrix(unsigned);
    virtual bool GetRustleAngles(FixedArray<float> *);
    virtual bool GetRockAngles(FixedArray<float> *);
    virtual float GetElapsedTime();
    virtual const GraphicsStructures::CSpeedTreeWind::ClothParameters *GetOwnerParameters();
    void SetMatrixAndLeafAngleCounts(int, int);
    void Advance(float time, float *cameraDirection, bool updateWindMatrices, bool updateLeafMatrices);
    static float s_phaseRate;
    CSpeedTreeWind *owner;
    float lastUpdateTime, gustStrength, gustEndTime;
    Oscillation branchOscillationX, branchOscillationY, leafRock, leafRustle;
    Smoother smoothedStrength; // +0x44
    Smoother directionX;       // +0x54
    Smoother directionY;       // +0x64
    Smoother directionZ;       // +0x74
    float bendAngle;
    Math::Matrix4x4fArray windMatrices, leafAngleMatrices;
    float phase;
};
} // namespace GraphicsStructures
