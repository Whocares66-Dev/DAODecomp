// The original translation unit of the object 0x00A55C80..0x00A57F70 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Math/Vector3Normalized.h"
#include "FixedArray.h"
#include "GraphicsStructures/CSpeedTreeWind.h"
#include "GraphicsStructures/CSpeedTreeWind/WindInstance.h"
#include "GraphicsStructures/ClothWind.h"
#include "Graphics/IWindInstance.h"
#include "Graphics/IWindInstanceContainer.h"
#include "Gff4/ReadFloatVector4.h"
#include "Gff4/FieldIds.h"
#include "Gff4/ImageView.h"
#include "ECBase/ECDynArray.h"
#include "Core/PointerArray.h"
#include "Math/Matrix4x4fArray.h"
#include "Math/Matrix4x4fUA.h"
#include "Math/Vector3f.h"
#include <dao_x87.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <xmmintrin.h>

// SpeedTree wind constants in .rdata (0x00B59354..0x00B59358; flanked by PI at 0x00B59350 and EPSILON at 0x00B5935C).
extern const float kSpeedTreeRadToDeg = 57.295780181884766f; // 0x00B59354
extern const float kSpeedTreeUnitScale = 1.0f;               // 0x00B59358

namespace Gff4
{
static inline float ReadFloatId(StructReader &reader, unsigned id, float *value)
{
    Field *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadFloat(field, value);
}

static inline float ReadFloatId(StructReader &reader, unsigned id, float *value, TemplateView *view)
{
    Field *field = reader.GetTemplateView(view)->FindFieldById(id);
    return reader.ReadFloat(field, value);
}

static inline float ReadFloatId(StructReader &reader, unsigned id, float value)
{
    Field *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadFloat(field, &value);
}

static inline unsigned char ReadByteId(StructReader &reader, unsigned id, unsigned char *value)
{
    Field *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadByte(field, value);
}
} // namespace Gff4

extern const unsigned int DAT_00AF046C;

// Folded in the exe with 0x005BDE60 (EclipsePrivate::CContent::SetOcclusion / Stub::SetFloatPair_0x10).
void GraphicsStructures::CSpeedTreeWind::SetFloatPair_0x10(float a, float b)
{
    gustStrengthMin = a;
    gustStrengthMax = b;
}

using namespace GraphicsStructures;

// FUNCTION: 0x00A55C80
GraphicsStructures::CSpeedTreeWind::OscillationParameters::OscillationParameters()
{
    lowWindAmplitude = 10.0f;
    highWindAmplitude = 4.0f;
    lowWindFrequency = 0.01f;
    highWindFrequency = 0.3f;
}

// From
// src/Rendering/0x00A55CC0_GraphicsStructures_CSpeedTreeWind_WindInstance_GetSmoothedOscillationValues.cpp
// FUNCTION: 0x00A55CC0
void GraphicsStructures::CSpeedTreeWind::WindInstance::GetSmoothedOscillationValues(float *out3)
{
    out3[0] = directionX.value;
    out3[1] = directionY.value;
    out3[2] = directionZ.value;
}

// From
// src/Rendering/0x00A55CE0_GraphicsStructures_CSpeedTreeWind_WindInstance_GetElapsedTime.cpp
// FUNCTION: 0x00A55CE0
float GraphicsStructures::CSpeedTreeWind::WindInstance::GetElapsedTime()
{
    return phase;
}

// From
// src/Rendering/0x00A55CF0_GraphicsStructures_CSpeedTreeWind_SetResponseAndLimit.cpp
// FUNCTION: 0x00A55CF0
void GraphicsStructures::CSpeedTreeWind::SetResponseAndLimit(float response, float limit)
{
    this->response = response;
    this->limit = limit;
}

// From
// src/Rendering/0x00A55D10_GraphicsStructures_CSpeedTreeWind_SetMaxBendAngle.cpp
// FUNCTION: 0x00A55D10
void GraphicsStructures::CSpeedTreeWind::SetMaxBendAngle(float angle)
{
    maxBendAngle = angle;
}

// FUNCTION: 0x00A55D20
void GraphicsStructures::ClothWind::SetGustDurationRange(float minimum, float maximum)
{
    gustDurationMin = minimum;
    gustDurationMax = maximum;
}

// From
// src/Rendering/0x00A55D40_GraphicsStructures_CSpeedTreeWind_SetGustDurationMinMax.cpp
// FUNCTION: 0x00A55D40
void GraphicsStructures::CSpeedTreeWind::SetGustDurationMinMax(float minDuration, float maxDuration)
{
    gustDurationMin = minDuration;
    gustDurationMax = maxDuration;
}

// FUNCTION: 0x00A55D60
void GraphicsStructures::CSpeedTreeWind::SetFloat_0x20(float f)
{
    gustFrequency = f;
}

static inline void SetOscillationParameters(GraphicsStructures::CSpeedTreeWind::OscillationParameters &params,
                                            float lowWindAmplitude, float highWindAmplitude, float lowWindFrequency,
                                            float highWindFrequency)
{
    params.lowWindAmplitude = lowWindAmplitude;
    params.highWindAmplitude = highWindAmplitude;
    params.lowWindFrequency = lowWindFrequency;
    params.highWindFrequency = highWindFrequency;
}

// From
// src/Rendering/0x00A55D70_GraphicsStructures_CSpeedTreeWind_SetBranchOscillationX.cpp
// FUNCTION: 0x00A55D70
void GraphicsStructures::CSpeedTreeWind::SetBranchOscillationX(float lowWindAmplitude, float highWindAmplitude,
                                                               float lowWindFrequency, float highWindFrequency)
{
    SetOscillationParameters(branchOscillationX, lowWindAmplitude, highWindAmplitude, lowWindFrequency,
                             highWindFrequency);
}

// From
// src/Rendering/0x00A55D90_GraphicsStructures_CSpeedTreeWind_SetBranchOscillationY.cpp
// FUNCTION: 0x00A55D90
void GraphicsStructures::CSpeedTreeWind::SetBranchOscillationY(float lowWindAmplitude, float highWindAmplitude,
                                                               float lowWindFrequency, float highWindFrequency)
{
    SetOscillationParameters(branchOscillationY, lowWindAmplitude, highWindAmplitude, lowWindFrequency,
                             highWindFrequency);
}

// From
// src/Rendering/0x00A55DB0_GraphicsStructures_CSpeedTreeWind_SetLeafRocking.cpp
// FUNCTION: 0x00A55DB0
void GraphicsStructures::CSpeedTreeWind::SetLeafRocking(float lowWindAmplitude, float highWindAmplitude,
                                                        float lowWindFrequency, float highWindFrequency)
{
    SetOscillationParameters(leafRocking, lowWindAmplitude, highWindAmplitude, lowWindFrequency, highWindFrequency);
}

// From
// src/Rendering/0x00A55DD0_GraphicsStructures_CSpeedTreeWind_SetLeafRustling.cpp
// FUNCTION: 0x00A55DD0
void GraphicsStructures::CSpeedTreeWind::SetLeafRustling(float lowWindAmplitude, float highWindAmplitude,
                                                         float lowWindFrequency, float highWindFrequency)
{
    SetOscillationParameters(leafRustling, lowWindAmplitude, highWindAmplitude, lowWindFrequency, highWindFrequency);
}

// Folded with EclipsePrivate::CContent::GetOcclusion at 0x005BDE40.
void GraphicsStructures::CSpeedTreeWind::GetGustStrengthMinMax(float *minStrength, float *maxStrength)
{
    *minStrength = gustStrengthMin;
    *maxStrength = gustStrengthMax;
}

// From
// src/Rendering/0x00A55E00_GraphicsStructures_CSpeedTreeWind_GetGustDurationMinMax.cpp
// FUNCTION: 0x00A55E00
void GraphicsStructures::CSpeedTreeWind::GetGustDurationMinMax(float *minDuration, float *maxDuration)
{
    *minDuration = gustDurationMin;
    *maxDuration = gustDurationMax;
}

// From
// src/Rendering/0x00A55E20_GraphicsStructures_CSpeedTreeWind_GetGustFrequency.cpp
// FUNCTION: 0x00A55E20
float GraphicsStructures::CSpeedTreeWind::GetGustFrequency()
{
    return gustFrequency;
}

// FUNCTION: 0x00A55E30
GraphicsStructures::CSpeedTreeWind::ClothParameters::ClothParameters()
    : channelResponse(0.0f), channelRateLimit(0.0f), strength(0.0f), gustStrengthMin(0.0f), gustStrengthMax(0.0f),
      gustDurationMin(0.0f), gustDurationMax(0.0f), gustIntervalMin(0.0f), gustIntervalMax(0.0f),
      gustDirectionChange(0.0f)
{
    const Vector3f &z = Vector3f::Zero();
    gustAxisRatio.x = z.x;
    gustAxisRatio.y = z.y;
    gustAxisRatio.z = z.z;
}

// From src/Rendering/0x00A55EA0_Graphics_IWindInstance_IWindInstance.cpp
// FUNCTION: 0x00A55EA0 Graphics::IWindInstance::~IWindInstance

// Emit the inline destructor so this translation unit can check its original
// body.

// From
// src/Rendering/0x00A55ED0_Graphics_IWindInstanceContainer_IWindInstanceContainer.cpp
// FUNCTION: 0x00A55ED0
inline Graphics::IWindInstanceContainer::~IWindInstanceContainer()
{
}

static inline void ResetWindMatrix(Math::Matrix4x4fUA &m)
{
    m.row0.x = 1.0f;
    m.row0.y = 0.0f;
    m.row0.z = 0.0f;
    m.row0.w = 0.0f;
    m.row1.x = 0.0f;
    m.row1.z = 0.0f;
    m.row1.w = 0.0f;
    m.row2.x = 0.0f;
    m.row2.y = 0.0f;
    m.row1.y = 1.0f;
    m.row2.z = 1.1f;
    m.row2.w = 0.0f;
    m.row3.x = 0.0f;
    m.row3.y = 0.0f;
    m.row3.z = 0.0f;
    m.row3.w = 1.0f;
}

// From src/Core/0x00A55F00_Math_Matrix4x4f_Matrix4x4f.cpp
// FUNCTION: 0x00A55F00
Math::Matrix4x4fUA::Matrix4x4fUA()
{
    ResetWindMatrix(*this);
}

// From src/Core/0x00A55F40_Math_Matrix4x4f_RotateAxis.cpp
// FUNCTION: 0x00A55F40
void Math::Matrix4x4fUA::RotateAxis(float angleDegrees, float x, float y, float z)
{
    float c;
    DAO_SinCos(angleDegrees / kSpeedTreeRadToDeg, &angleDegrees, &c);
    float s = angleDegrees;
    float t = 1.0f - c;
    row0.x = t * x * x + c;
    row0.y = t * x * y + s * z;
    row0.z = t * x * z - s * y;
    row0.w = 0.0f;
    row1.x = t * x * y - s * z;
    row1.y = t * y * y + c;
    row1.z = t * y * z + s * x;
    row1.w = 0.0f;
    row2.x = t * x * z + s * y;
    row2.y = t * y * z - s * x;
    row2.z = t * z * z + c;
    row2.w = 0.0f;
    row3.x = 0.0f;
    row3.y = 0.0f;
    row3.z = 0.0f;
    row3.w = 1.0f;
}

// From src/Core/0x00A56050_Math_Matrix4x4f_Multiply3x3.cpp
// FUNCTION: 0x00A56050
Math::Matrix4x4fUA Math::Matrix4x4fUA::Multiply3x3(const Matrix4x4fUA &right) const
{
    Matrix4x4fUA r;
    r.row0.x = right.row0.x * row0.x + right.row1.x * row0.y + right.row2.x * row0.z;
    r.row0.y = right.row0.y * row0.x + right.row1.y * row0.y + row0.z * right.row2.y;
    r.row0.z = right.row0.z * row0.x + right.row1.z * row0.y + row0.z * right.row2.z;
    r.row1.x = row1.y * right.row1.x + row1.x * right.row0.x + right.row2.x * row1.z;
    r.row1.y = right.row1.y * row1.y + right.row0.y * row1.x + right.row2.y * row1.z;
    r.row1.z = right.row1.z * row1.y + right.row0.z * row1.x + right.row2.z * row1.z;
    r.row2.x = row2.y * right.row1.x + row2.x * right.row0.x + right.row2.x * row2.z;
    r.row2.y = row2.y * right.row1.y + row2.x * right.row0.y + right.row2.y * row2.z;
    r.row2.z = right.row1.z * row2.y + row2.x * right.row0.z + right.row2.z * row2.z;
    return r;
}

// FUNCTION: 0x00A56140
void GraphicsStructures::CSpeedTreeWind::WindInstance::Smoother::Advance(float dt, float response, float limit)
{
    if (dt > 1.0)
        dt = 1.0;
    float delta = dt * response * (target - value);
    if (limit != 0.0f)
    {
        if (fabsf(delta) > fabsf(previousDelta) && dt > 0.0f && previousTimeStep > 0.0f)
        {
            float rateChange = delta / dt - previousDelta / previousTimeStep;
            if (rateChange < -limit)
                rateChange = -limit;
            if (rateChange > limit)
                rateChange = limit;
            delta = rateChange * dt + previousDelta;
        }
        previousDelta = delta;
        previousTimeStep = dt;
    }
    value = delta + value;
}

// FUNCTION: 0x00A562B0
void GraphicsStructures::CSpeedTreeWind::WindInstance::Oscillation::Fill(OscillationParameters *params, float dt,
                                                                         float strength)
{
    float amplitude = params->lowWindAmplitude + strength * (params->highWindAmplitude - params->lowWindAmplitude);
    float frequency = params->lowWindFrequency + strength * (params->highWindFrequency - params->lowWindFrequency);
    phase = frequency * dt + phase;
    const unsigned angleCount = angles.Size();
    float spacing = 6.28318f / angleCount;
    for (unsigned i = 0; i < angleCount; ++i)
    {
        float angle = i * spacing + phase;
        float sine = sin(angle);
        angles[i] = sine * amplitude;
    }
}

// FUNCTION: 0x00A56370
inline GraphicsStructures::CSpeedTreeWind::WindInstance::Oscillation::~Oscillation()
{
}

// From
// src/Rendering/0x00A56380_GraphicsStructures_CSpeedTreeWind_WindInstance_GetWindMatrix.cpp
// FUNCTION: 0x00A56380
Math::Matrix4x4fUA *GraphicsStructures::CSpeedTreeWind::WindInstance::GetWindMatrix(unsigned int index)
{
    Math::Matrix4x4fUA *result = 0;
    if (index < windMatrices.count)
    {
        result = windMatrices.data + index;
    }
    return result;
}

// From
// src/Rendering/0x00A563A0_GraphicsStructures_CSpeedTreeWind_WindInstance_GetLeafAngleMatrix.cpp
// FUNCTION: 0x00A563A0
Math::Matrix4x4fUA *GraphicsStructures::CSpeedTreeWind::WindInstance::GetLeafAngleMatrix(unsigned int index)
{
    Math::Matrix4x4fUA *result = 0;
    if (index < windMatrices.count)
    {
        result = &leafAngleMatrices.At(index);
    }
    return result;
}

// From
// src/Rendering/0x00A563D0_GraphicsStructures_CSpeedTreeWind_WindInstance_GetRustleAngles.cpp
// FUNCTION: 0x00A563D0
bool GraphicsStructures::CSpeedTreeWind::WindInstance::GetRustleAngles(FixedArray<float> *out)
{
    const unsigned int count = out->Size();
    bool result = false;
    if (count == leafRustle.angles.Size())
    {
        memcpy(out->At(0), leafRustle.angles.At(0), count * sizeof(float));
        result = true;
    }
    return result;
}

// From
// src/Rendering/0x00A56410_GraphicsStructures_CSpeedTreeWind_WindInstance_GetRockAngles.cpp
// FUNCTION: 0x00A56410
bool GraphicsStructures::CSpeedTreeWind::WindInstance::GetRockAngles(FixedArray<float> *out)
{
    const unsigned int count = out->Size();
    bool result = false;
    if (count == leafRock.angles.Size())
    {
        memcpy(out->At(0), leafRock.angles.At(0), count * sizeof(float));
        result = true;
    }
    return result;
}

// From
// src/Rendering/0x00A56450_GraphicsStructures_CSpeedTreeWind_SetStrengthAndDirection.cpp
// FUNCTION: 0x00A56450
void GraphicsStructures::CSpeedTreeWind::SetStrengthAndDirection(float strength, const Math::Vector4f *direction,
                                                                 bool immediate)
{
    if (strength > 1.0f)
    {
        strength = 1.0f;
    }
    else if (strength < 0.0f)
    {
        strength = 0.0f;
    }
    this->strength = strength;
    Math::Vector4f normalized;
    ::Vector3::Normalized(&normalized, direction);
    _mm_store_ps(&this->direction.x, normalized.v);
    const unsigned int count = windInstances.Size();
    for (unsigned int i = 0; i < count; ++i)
    {
        WindInstance *instance = windInstances[i];
        if (instance)
        {
            instance->smoothedStrength.target = strength;
            instance->directionX.target = normalized.x;
            instance->directionY.target = normalized.y;
            instance->directionZ.target = normalized.z;
            if (immediate)
            {
                instance->smoothedStrength.value = strength;
                instance->directionX.value = normalized.x;
                instance->directionY.value = normalized.y;
                instance->directionZ.value = normalized.z;
            }
        }
    }
}

// From
// src/Rendering/0x00A566C0_GraphicsStructures_CSpeedTreeWind_GetWindInstance.cpp
// FUNCTION: 0x00A566C0
Graphics::IWindInstance *GraphicsStructures::CSpeedTreeWind::GetWindInstance(unsigned int index)
{
    return windInstances[index];
}

// From
// src/Rendering/0x00A566F0_GraphicsStructures_CSpeedTreeWind_GetStrengthAndDirection.cpp
// FUNCTION: 0x00A566F0
void GraphicsStructures::CSpeedTreeWind::GetStrengthAndDirection(float *outStrength, Math::Vector4f *outDirection)
{
    *outStrength = strength;
    outDirection->v = direction.v;
}

// From src/Core/0x00A56710_Math_Matrix4x4fArray_Matrix4x4fArray.cpp
// FUNCTION: 0x00A56710
Math::Matrix4x4fArray::Matrix4x4fArray(unsigned int n)
{
    this->data = 0;
    this->count = n;
    if (n > 0)
    {
        this->data = new Math::Matrix4x4fUA[n];
    }
}

// From src/Core/0x00A567B0_Math_Matrix4x4fArray_Clear.cpp
// FUNCTION: 0x00A567B0
void Math::Matrix4x4fArray::Clear()
{
    delete[] this->data;
    this->data = 0;
    this->count = 0;
}

// From src/Core/0x00A567F0_Math_Matrix4x4fArray_Resize.cpp
// FUNCTION: 0x00A567F0
void Math::Matrix4x4fArray::Resize(unsigned int count)
{
    if (count > 0)
    {
        Math::Matrix4x4fUA *newData = new Math::Matrix4x4fUA[count];
        unsigned int n = this->count;
        if (count < n)
        {
            n = count;
        }
        for (unsigned int i = 0; i < n; ++i)
        {
            newData[i] = this->data[i];
        }
        delete[] this->data;
        this->count = count;
        this->data = newData;
    }
    else
    {
        Clear();
    }
}

// From src/Core/0x00A56900_Math_Matrix4x4f_RotateX.cpp
// FUNCTION: 0x00A56900
void Math::Matrix4x4fUA::RotateX(float degrees)
{
    Matrix4x4fUA m;
    float s, c;
    DAO_SinCos(degrees / kSpeedTreeRadToDeg, &s, &c);
    m.row0.x = 1.0f;
    m.row0.y = 0.0f;
    m.row0.z = 0.0f;
    m.row1.x = 0.0f;
    m.row1.y = c;
    m.row1.z = s;
    m.row2.x = 0.0f;
    m.row2.y = -s;
    m.row2.z = c;
    *this = m.Multiply3x3(*this);
}

// From src/Core/0x00A569B0_Math_Matrix4x4f_RotateY.cpp
// FUNCTION: 0x00A569B0
void Math::Matrix4x4fUA::RotateY(float degrees)
{
    Matrix4x4fUA m;
    float s, c;
    DAO_SinCos(degrees / kSpeedTreeRadToDeg, &s, &c);
    m.row0.x = c;
    m.row0.y = 0.0f;
    m.row0.z = -s;
    m.row1.x = 0.0f;
    m.row1.y = 1.0f;
    m.row1.z = 0.0f;
    m.row2.x = s;
    m.row2.y = 0.0f;
    m.row2.z = c;
    *this = m.Multiply3x3(*this);
}

// From src/Core/0x00A56A60_Math_Matrix4x4f_RotateZ.cpp
// FUNCTION: 0x00A56A60
void Math::Matrix4x4fUA::RotateZ(float degrees)
{
    Matrix4x4fUA m;
    float rad = degrees / kSpeedTreeRadToDeg;
    float s, c;
    DAO_SinCos(rad, &s, &c);
    m.row0.x = c;
    m.row0.y = s;
    m.row0.z = 0.0f;
    m.row1.x = -s;
    m.row1.y = c;
    m.row1.z = 0.0f;
    m.row2.x = 0.0f;
    m.row2.y = 0.0f;
    m.row2.z = 1.0f;
    *this = m.Multiply3x3(*this);
}

static inline void ClampWindCounts(int &numWindMatrices, int &numLeafAngles)
{
    if (numWindMatrices < 1)
        numWindMatrices = 1;
    else if (numWindMatrices > 7)
        numWindMatrices = 7;
    if (numLeafAngles < 1)
        numLeafAngles = 1;
}

// From
// src/Rendering/0x00A56B10_GraphicsStructures_CSpeedTreeWind_WindInstance_SetMatrixAndLeafAngleCounts.cpp
// FUNCTION: 0x00A56B10
void GraphicsStructures::CSpeedTreeWind::WindInstance::SetMatrixAndLeafAngleCounts(int numWindMatrices,
                                                                                   int numLeafAngles)
{
    ClampWindCounts(numWindMatrices, numLeafAngles);
    windMatrices.Clear();
    windMatrices.Resize(numWindMatrices);
    branchOscillationX.angles.Free();
    branchOscillationY.angles.Free();
    branchOscillationX.angles.Resize(numWindMatrices);
    branchOscillationY.angles.Resize(numWindMatrices);
    leafRock.angles.Free();
    leafRustle.angles.Free();
    leafAngleMatrices.Clear();
    leafRock.angles.Resize(numLeafAngles);
    leafRustle.angles.Resize(numLeafAngles);
    leafAngleMatrices.Resize(numLeafAngles);
}

// From
// src/Rendering/0x00A56BC0_GraphicsStructures_CSpeedTreeWind_WindInstance_Advance.cpp
// FUNCTION: 0x00A56BC0
void CSpeedTreeWind::WindInstance::Advance(float time, float *cameraDirection, bool updateWindMatrices,
                                           bool updateLeafMatrices)
{
    float dt = time - lastUpdateTime;
    lastUpdateTime = time;
    if (gustEndTime < time)
    {
        gustStrength = 0.0f;
        double chance = owner->gustFrequency * dt;
        const double randomMax = RAND_MAX;
        if (rand() / randomMax < chance)
        {
            float sample = rand() / randomMax;
            gustStrength =
                ((owner->gustStrengthMax - owner->gustStrengthMin) * sample + owner->gustStrengthMin) * owner->strength;
            sample = rand() / randomMax;
            float duration = (owner->gustDurationMax - owner->gustDurationMin) * sample + owner->gustDurationMin;
            gustEndTime = duration + time;
        }
    }
    smoothedStrength.target = owner->strength + gustStrength;
    if (smoothedStrength.target > 1.0f)
        smoothedStrength.target = 1.0f;
    if (smoothedStrength.target < 0.0f)
        smoothedStrength.target = 0.0f;
    smoothedStrength.Advance(dt, owner->response, owner->limit);
    if (smoothedStrength.value > 1.0f)
        smoothedStrength.value = 1.0f;
    if (smoothedStrength.value < 0.0f)
        smoothedStrength.value = 0.0f;
    directionX.Advance(dt, owner->response, owner->limit);
    directionY.Advance(dt, owner->response, owner->limit);
    directionZ.Advance(dt, owner->response, owner->limit);
    float bendStrength = pow(smoothedStrength.value, owner->bendExponent);
    float leafStrength = pow(smoothedStrength.value, owner->leafExponent);
    float directionLength =
        directionY.value * directionY.value + directionX.value * directionX.value + directionZ.value * directionZ.value;
    if (directionLength != 0.0f)
        directionLength = sqrt(directionLength);
    bendAngle = bendStrength * owner->maxBendAngle * directionLength;
    branchOscillationX.Fill(&owner->branchOscillationX, dt, bendStrength);
    branchOscillationY.Fill(&owner->branchOscillationY, dt, bendStrength);
    leafRock.Fill(&owner->leafRocking, dt, leafStrength);
    leafRustle.Fill(&owner->leafRustling, dt, leafStrength);
    if (updateWindMatrices)
    {
        float angle = -atan2(directionX.value, directionY.value), s, c;
        DAO_SinCos(angle, &s, &c);
        float x = -c, y = -s;
        Math::Matrix4x4fUA temp;
        unsigned count = windMatrices.count;
        for (unsigned i = 0; i < count; ++i)
        {
            windMatrices.At(i).RotateAxis(branchOscillationY.angles[i] + bendAngle, x, y, 0.0f);
            temp.RotateAxis(branchOscillationX.angles[i], -y, x, 0.0f);
            windMatrices.At(i) = windMatrices.At(i).Multiply3x3(temp);
        }
    }
    if (updateLeafMatrices)
    {
        float z = atan2(cameraDirection[1], cameraDirection[0]) * kSpeedTreeRadToDeg;
        float y = -asin(cameraDirection[2]) * kSpeedTreeRadToDeg;
        unsigned count = leafAngleMatrices.count;
        for (unsigned i = 0; i < count; ++i)
        {
            Math::Matrix4x4fUA &m = leafAngleMatrices.At(i);
            ResetWindMatrix(m);
            m.RotateZ(z);
            m.RotateY(y);
            m.RotateZ(leafRustle.angles[i]);
            m.RotateX(leafRock.angles[i]);
        }
    }
    phase += pow(smoothedStrength.value, 1.0f) * s_phaseRate * dt;
}

// From
// src/Rendering/0x00A57150_GraphicsStructures_CSpeedTreeWind_CSpeedTreeWind.cpp
// FUNCTION: 0x00A57150
GraphicsStructures::CSpeedTreeWind::~CSpeedTreeWind()
{
    const unsigned int count = windInstances.Size();
    for (unsigned int i = 0; i < count; ++i)
    {
        delete windInstances[i];
    }
}

// From
// src/Rendering/0x00A571F0_GraphicsStructures_CSpeedTreeWind_SetNumWindMatricesAndLeafAngles.cpp
// FUNCTION: 0x00A571F0
void GraphicsStructures::CSpeedTreeWind::SetNumWindMatricesAndLeafAngles(int matrices, int leafAngles)
{
    ClampWindCounts(matrices, leafAngles);
    const unsigned int count = windInstances.Size();
    windMatrixCount = matrices;
    leafAngleCount = leafAngles;
    for (unsigned int i = 0; i < count; ++i)
    {
        WindInstance *instance = windInstances[i];
        if (instance)
        {
            instance->SetMatrixAndLeafAngleCounts(windMatrixCount, leafAngleCount);
        }
    }
}

// From src/Rendering/0x00A57270_GraphicsStructures_CSpeedTreeWind_Advance.cpp
// FUNCTION: 0x00A57270
void GraphicsStructures::CSpeedTreeWind::Advance(float time, float *cameraDirection, bool updateWindMatrices,
                                                 bool updateLeafMatrices)
{
    const unsigned int count = windInstances.Size();
    for (unsigned int i = 0; i < count; ++i)
    {
        WindInstance *instance = windInstances[i];
        if (instance)
        {
            instance->Advance(time, cameraDirection, updateWindMatrices, updateLeafMatrices);
        }
    }
}

// FUNCTION: 0x00A572D0
Math::Matrix4x4fArray::~Matrix4x4fArray()
{
    Clear();
}

// From
// src/Rendering/0x00A572E0_GraphicsStructures_CSpeedTreeWind_WindInstance_WindInstance.cpp
// FUNCTION: 0x00A572E0
GraphicsStructures::CSpeedTreeWind::WindInstance::WindInstance(CSpeedTreeWind *owner)
    : owner(owner), lastUpdateTime(0.0f), gustStrength(0.0f), gustEndTime(0.0f), bendAngle(0.0f), windMatrices(0),
      leafAngleMatrices(0), phase(0.0f)
{
    SetMatrixAndLeafAngleCounts(1, 1);
}

// From
// src/Rendering/0x00A573F0_GraphicsStructures_CSpeedTreeWind_WindInstance_GetOwnerParameters.cpp
// FUNCTION: 0x00A573F0
const GraphicsStructures::CSpeedTreeWind::ClothParameters *GraphicsStructures::CSpeedTreeWind::WindInstance::
    GetOwnerParameters()
{
    return &owner->clothParameters;
}

// From
// src/Rendering/0x00A57400_GraphicsStructures_CSpeedTreeWind_WindInstance_WindInstance.cpp
// FUNCTION: 0x00A57400
GraphicsStructures::CSpeedTreeWind::WindInstance::~WindInstance()
{
}

// From
// src/Rendering/0x00A57490_GraphicsStructures_CSpeedTreeWind_CSpeedTreeWind.cpp
// FUNCTION: 0x00A57490
GraphicsStructures::CSpeedTreeWind::CSpeedTreeWind(int count)
    : maxBendAngle(35.0f), response(0.4f), limit(0.01f), gustStrengthMin(0.0f), gustStrengthMax(1.0f),
      gustDurationMin(0.0f), gustDurationMax(1.0f), gustFrequency(10.0f), bendExponent(1.0f), leafExponent(1.0f),
      strength(1.0f), direction(0.0f, 0.0f, 0.0f), windInstances(0)
{
    SetNumWindMatricesAndLeafAngles(1, 1);
    const unsigned int instanceCount = count;
    windInstances.Resize(instanceCount);
    for (unsigned int i = 0; i < instanceCount; ++i)
        windInstances[i] = new WindInstance(this);
}

// From src/Rendering/0x00A57610_GraphicsStructures_CSpeedTreeWind_Create.cpp
// FUNCTION: 0x00A57610
GraphicsStructures::CSpeedTreeWind *GraphicsStructures::CSpeedTreeWind::Create(int arg)
{
    return new CSpeedTreeWind(arg);
}

static inline Math::Vector4f ReadOscillation(Gff4::StructReader &reader, Gff4::FieldId::Enum id)
{
    Math::Vector4f fallback;
    SetXYZ(fallback, 0.0f, 0.0f, 0.0f);
    fallback.w = 1.0f;
    return reader.ReadFloatVector4(reader.GetTemplateView().FindFieldById(id), fallback);
}

// From src/Rendering/0x00A57680_GraphicsStructures_CSpeedTreeWind_LoadWnd.cpp
// FUNCTION: 0x00A57680
bool GraphicsStructures::CSpeedTreeWind::LoadWnd(ECBase::ECString *name)
{
    static const float s_defaultGustFrequency = 9.96f;
    Resources resource = Resources::Find(*name, DAT_00AF046C);
    if (!resource.resource)
        return false;
    unsigned size = resource.Size();
    Gff4::ImageView image(resource.Data(), size);
    if (!image.IsValid())
        return false;
    Gff4::StructReader reader;
    image.GetRootStructReader(&reader);

    struct GustDuration
    {
        float maximum;
        float minimum;
    } duration;
    float &value = duration.minimum;
    float &pairedValue = duration.maximum;
    {
        Math::Vector4f sample;
        float initialStrength;

        {
            Gff4::TemplateView strengthView;
            float defaultStrength = 0.0f;
            initialStrength = Gff4::ReadFloatId(reader, Gff4::FieldId::WndStrength, &defaultStrength, &strengthView);
        }

        {
            Math::Vector4f defaultDirection(0.0f, 0.0f, 0.0f);
            reader.ReadFloatVector3(&sample, reader.GetTemplateView().FindFieldById(Gff4::FieldId::WndDirection),
                                    &defaultDirection.x);
            {
                Math::Vector4f normalized;
                sample.v = ::Vector3::Normalized(&normalized, &sample)->v;
            }
            SetStrengthAndDirection(initialStrength, &sample, true);
        }
        float minStrength = Gff4::ReadFloatId(reader, Gff4::FieldId::WndGustMinStrength, 0.0f);
        float maxStrength = Gff4::ReadFloatId(reader, Gff4::FieldId::WndGustMaxStrength, 0.0f);
        duration.minimum = Gff4::ReadFloatId(reader, Gff4::FieldId::WndGustMinDuration, 0.0f);
        duration.maximum = Gff4::ReadFloatId(reader, Gff4::FieldId::WndGustMaxDuration, 0.0f);
        float frequency =
            Gff4::ReadFloatId(reader, Gff4::FieldId::LvlWindSptGustFrequency, s_defaultGustFrequency) / 60.0;
        SetFloatPair_0x10(minStrength, maxStrength);
        SetGustDurationMinMax(duration.minimum, duration.maximum);
        SetFloat_0x20(frequency);
        unsigned char defaultCount = 0;
        char windMatrices = Gff4::ReadByteId(reader, Gff4::FieldId::WndTreeNumWindMatrices, &defaultCount);
        defaultCount = 0;
        char leafAngles = Gff4::ReadByteId(reader, Gff4::FieldId::WndTreeNumLeafAngles, &defaultCount);
        SetNumWindMatricesAndLeafAngles(windMatrices, leafAngles);

        value = 0.0f;
        pairedValue = Gff4::ReadFloatId(reader, Gff4::FieldId::WndTreeResponse, &value);
        value = 0.0f;
        value = Gff4::ReadFloatId(reader, Gff4::FieldId::WndTreeResponseLimit, &value);
        SetResponseAndLimit(pairedValue, value);
        value = 0.0f;
        value = Gff4::ReadFloatId(reader, Gff4::FieldId::WndTreeMaxBendAngle, &value);
        SetMaxBendAngle(value);
        value = 0.0f;
        pairedValue = Gff4::ReadFloatId(reader, Gff4::FieldId::WndTreeBranchExponent, &value);
        value = 0.0f;
        value = Gff4::ReadFloatId(reader, Gff4::FieldId::WndTreeLeafExponent, &value);
        SetFloat2_0x24(pairedValue, value);
    }
    {
        Math::Vector4f oscillation = ReadOscillation(reader, Gff4::FieldId::WndTreeBranchOscillationX);
        SetBranchOscillationX(oscillation.x, oscillation.z, oscillation.y, oscillation.w);
    }

    {
        Math::Vector4f oscillation = ReadOscillation(reader, Gff4::FieldId::WndTreeBranchOscillationY);
        SetBranchOscillationY(oscillation.x, oscillation.z, oscillation.y, oscillation.w);
    }
    {
        Math::Vector4f oscillation = ReadOscillation(reader, Gff4::FieldId::WndTreeLeafRocking);
        SetLeafRocking(oscillation.x, oscillation.z, oscillation.y, oscillation.w);
    }
    {
        Math::Vector4f oscillation = ReadOscillation(reader, Gff4::FieldId::WndTreeLeafRustling);
        SetLeafRustling(oscillation.x, oscillation.z, oscillation.y, oscillation.w);
    }

    {
        Math::Vector4f clothAxis;
        {
            Gff4::TemplateView clothView;
            value = 0.0f;
            pairedValue = 0.0f;
            value = Gff4::ReadFloatId(reader, Gff4::FieldId::WndClothResponseLmt, &value);
            clothParameters.channelResponse =
                Gff4::ReadFloatId(reader, Gff4::FieldId::WndClothResponse, &pairedValue, &clothView);
            clothParameters.channelRateLimit = value;
            value = 0.0f;
            value = Gff4::ReadFloatId(reader, Gff4::FieldId::WndClothStrength, &value);
            clothParameters.strength = value;
            {
                value = 0.0f;
                pairedValue = 0.0f;
                float maximum = Gff4::ReadFloatId(reader, Gff4::FieldId::WndClothGustStrengthMax, &value);
                value = Gff4::ReadFloatId(reader, Gff4::FieldId::WndClothGustStrengthMin, &pairedValue, &clothView);
                clothParameters.gustStrengthMin = value;
                clothParameters.gustStrengthMax = maximum;
            }
            {
                value = 0.0f;
                pairedValue = 0.0f;
                float maximum = Gff4::ReadFloatId(reader, Gff4::FieldId::WndClothGustDurationMax, &value);
                value = Gff4::ReadFloatId(reader, Gff4::FieldId::WndClothGustDurationMin, &pairedValue, &clothView);
                clothParameters.gustDurationMin = value;
                clothParameters.gustDurationMax = maximum;
            }
            {
                value = 0.0f;
                pairedValue = 0.0f;
                float maximum = Gff4::ReadFloatId(reader, Gff4::FieldId::WndClothGustIntervalMax, &value);
                value = Gff4::ReadFloatId(reader, Gff4::FieldId::WndClothGustIntervalMin, &pairedValue, &clothView);
                clothParameters.gustIntervalMin = value;
                clothParameters.gustIntervalMax = maximum;
            }
        }

        {
            Gff4::TemplateView axisView;
            {
                value = 0.0f;
                Math::Vector4f defaultAxis(0.0f, 0.0f, 0.0f);
                reader.ReadFloatVector3(
                    &clothAxis, reader.GetTemplateView(&axisView)->FindFieldById(Gff4::FieldId::WndClothGustAxisRatio),
                    &defaultAxis.x);
            }
            {
                Gff4::TemplateView changeView;
                value = Gff4::ReadFloatId(reader, Gff4::FieldId::WndClothGustDirChange, &value, &changeView);
            }
            clothParameters.gustDirectionChange = value;
        }
        _mm_store_ps(&clothParameters.gustAxisRatio.x, clothAxis.v);
    }
    return true;
}

// folded in the exe with ClothWind::SetGustDurationRange (0x00A55D20)
void GraphicsStructures::CSpeedTreeWind::SetFloat2_0x24(float a, float b)
{
    bendExponent = a;
    leafExponent = b;
}

// folded in the exe with Graphics::MaterialParamTemp::GetParam (0x0050AC40)
unsigned GraphicsStructures::CSpeedTreeWind::GetParam()
{
    return windInstances.count;
}

// Slots 1, 3 and 5: the exe shares these bodies with identical getters (0x00A55CB0 the float at +0x48, 0x00866CA0 the
// dword at +0x8C, 0x0086E100 the dword at +0x94).
float GraphicsStructures::CSpeedTreeWind::WindInstance::GetStrength()
{
    return smoothedStrength.value;
}

// FUNCTION: 0x0095BA40
GraphicsStructures::CSpeedTreeWind::WindInstance::Smoother::Smoother()
{
    target = 0.0f;
    value = 0.0f;
    previousDelta = 0.0f;
    previousTimeStep = 0.0f;
}

unsigned int GraphicsStructures::CSpeedTreeWind::WindInstance::GetWindMatrixCount()
{
    return windMatrices.count;
}

unsigned int GraphicsStructures::CSpeedTreeWind::WindInstance::GetLeafAngleMatrixCount()
{
    return leafAngleMatrices.count;
}

float GraphicsStructures::CSpeedTreeWind::WindInstance::s_phaseRate = 40.0f;
