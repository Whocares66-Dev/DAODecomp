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
        float target, value, unk8, unkc;
        void Advance(float, float, float);
    };
    struct Oscillation
    {
        float unk0;
        ECBase::ECStaticArray<float> values;
        void Fill(void *, float, float);
    };
    WindInstance(void *owner);
    virtual ~WindInstance();
    virtual float GetStrength();
    virtual void GetSmoothedOscillationValues(float *);
    virtual void vf0C();
    virtual void *GetWindMatrix(unsigned);
    virtual void vf14();
    virtual void *GetLeafAngleMatrix(unsigned);
    virtual bool GetRustleAngles(void *);
    virtual bool GetRockAngles(void *);
    virtual float GetElapsedTime();
    virtual void *GetOwnerParameters();
    void SetMatrixAndLeafAngleCounts(int, int);
    void Advance(float, float *, bool, bool);
    static float s_phaseRate;
    CSpeedTreeWind *owner;
    float unk8, unkC, unk10;
    S1 s14;
    FixedArray<unsigned> field_0x18;
    float unk20;
    FixedArray<unsigned> field_0x24;
    float unk2C;
    FixedArray<unsigned> rockAngles;
    float unk38;
    FixedArray<unsigned> rustleAngles;
    Math::VectorUA4f v44, v54, v64, v74;
    float unk84;
    Math::Matrix4x4fArray windMatrices, leafAngleMatrices;
    float phase;
};
} // namespace GraphicsStructures
