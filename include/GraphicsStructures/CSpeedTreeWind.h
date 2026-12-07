#pragma once
namespace ECBase { class ECString; }
#include <xmmintrin.h>
#include <math.h>
#include "Graphics/IWindInstanceContainer.h"
#include "Resources.h"
#include "ECBase/ECDynArray.h"
#include "FixedArray.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"

namespace GraphicsStructures
{
class CSpeedTreeWind : public Graphics::IWindInstanceContainer
{
  public:
    class WindInstance;
    class OscillationParameters
    {
      public:
        float v[4];
        OscillationParameters();
        __forceinline float &operator[](int i)
        {
            return v[i];
        }
    };
    struct __declspec(align(16)) ClothDirection : Math::Vector4f
    {
        __forceinline ClothDirection &operator=(const ClothDirection &src)
        {
            v = src.v;
            return *this;
        }
    };
    struct Vector3;
#define DAO_CSPEEDTREEWIND_CLOTH_PARAMETERS_SCOPE
#include "CSpeedTreeWind/ClothParameters.h"
#undef DAO_CSPEEDTREEWIND_CLOTH_PARAMETERS_SCOPE
    CSpeedTreeWind(int);
    virtual ~CSpeedTreeWind();
    virtual unsigned GetParam();
    virtual Graphics::IWindInstance *GetWindInstance(unsigned);
    virtual void Advance(float, float *, bool, bool);
    void SetResponseAndLimit(float, float);
    void SetMaxBendAngle(float);
    void SetGustDurationMinMax(float, float);
    void SetBranchOscillationX(float, float, float, float);
    void SetBranchOscillationY(float, float, float, float);
    void SetLeafRocking(float, float, float, float);
    void SetLeafRustling(float, float, float, float);
    void GetGustDurationMinMax(float *, float *);
    float GetGustFrequency();
    void SetStrengthAndDirection(float, void *, bool);
    void GetStrengthAndDirection(float *, void *);
    void SetNumWindMatricesAndLeafAngles(int, int);
    static GraphicsStructures::CSpeedTreeWind *Create(void *);
    bool LoadWnd(ECBase::ECString *);
    void SetFloatPair_0x10(float, float);
    void SetFloat_0x20(float);
    void SetFloat2_0x24(float, float);
    float maxBendAngle, response, limit, gustStrengthMin, gustStrengthMax, gustDurationMin, gustDurationMax,
        gustFrequency, bendExponent, leafExponent;
    int windMatrixCount, leafAngleCount;
    float strength;
    char pad38[8];
    struct Direction
    {
        float x, y, z, w;
        Direction() : x(0), y(0), z(0)
        {
        }
    } direction;
    OscillationParameters branchOscillationX, branchOscillationY, leafRocking, leafRustling;
    ClothParameters clothParameters;
    FixedArray<unsigned> windInstances;
    char padD8[8];
};
} // namespace GraphicsStructures
