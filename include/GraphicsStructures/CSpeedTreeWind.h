#pragma once
#include <xmmintrin.h>
#include <math.h>
#include "Graphics/IWindInstanceContainer.h"
#include "Resources.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "FixedArray.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "Pathfinding/Vector4f.h"

namespace GraphicsStructures
{
class CSpeedTreeWind : public Graphics::IWindInstanceContainer
{
  public:
    class WindInstance;
    class OscillationParameters
    {
      public:
        float lowWindAmplitude;  // +0x00
        float highWindAmplitude; // +0x04
        float lowWindFrequency;  // +0x08
        float highWindFrequency; // +0x0C
        OscillationParameters();
    };

    // The constructor 0x00A55E30 (plain ret, eax = this) zeroes ten floats at
    // +0..+0x27 and copies the shared zero vector (a function-local static with its
    // init guard at 0x00C1EF50) into +0x30..+0x38 (three floats; the
    // 16-byte-aligned vector's fourth word is never written). +0x28..+0x2F are not
    // touched by it. The nested class's own size is not proven: it lies inside
    // CSpeedTreeWind (224 bytes, allocated at 0x00A57490's callers), between
    // OscillationParameters and the instance array.
    class ClothParameters
    {
      public:
        float channelResponse;               // +0x00
        float channelRateLimit;              // +0x04
        float strength;                      // +0x08
        float gustStrengthMin;               // +0x0C
        float gustStrengthMax;               // +0x10
        float gustDurationMin;               // +0x14
        float gustDurationMax;               // +0x18
        float gustIntervalMin;               // +0x1C
        float gustIntervalMax;               // +0x20
        float gustDirectionChange;           // +0x24
        Pathfinding::Vector4f gustAxisRatio; // +0x30
        ClothParameters();                   // 0x00A55E30
    };

    CSpeedTreeWind(int);
    virtual ~CSpeedTreeWind();
    virtual unsigned GetParam();
    virtual Graphics::IWindInstance *GetWindInstance(unsigned);
    virtual void Advance(float time, float *cameraDirection, bool updateWindMatrices, bool updateLeafMatrices);
    void SetResponseAndLimit(float, float);
    void SetMaxBendAngle(float);
    void SetGustDurationMinMax(float, float);
    void SetBranchOscillationX(float, float, float, float);
    void SetBranchOscillationY(float, float, float, float);
    void SetLeafRocking(float, float, float, float);
    void SetLeafRustling(float, float, float, float);
    void GetGustStrengthMinMax(float *, float *);
    void GetGustDurationMinMax(float *, float *);
    float GetGustFrequency();
    void SetStrengthAndDirection(float strength, const Math::Vector4f *direction, bool immediate);
    void GetStrengthAndDirection(float *, Math::Vector4f *);
    void SetNumWindMatricesAndLeafAngles(int, int);
    static GraphicsStructures::CSpeedTreeWind *Create(int);
    bool LoadWnd(ECBase::ECString *);
    void SetFloatPair_0x10(float, float);
    void SetGustFrequency(float);
    void SetFloat2_0x24(float, float);
    float maxBendAngle, response, limit, gustStrengthMin, gustStrengthMax, gustDurationMin, gustDurationMax,
        gustFrequency, bendExponent, leafExponent;
    int windMatrixCount, leafAngleCount;
    float strength;
    Pathfinding::Vector4f direction; // +0x40
    OscillationParameters branchOscillationX, branchOscillationY, leafRocking, leafRustling;
    ClothParameters clothParameters;          // +0x90
    FixedArray<WindInstance *> windInstances; // +0xD0 data, +0xD4 count
};
} // namespace GraphicsStructures
