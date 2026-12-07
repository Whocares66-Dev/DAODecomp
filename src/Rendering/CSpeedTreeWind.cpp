// The original translation unit of the object 0x00A55C80..0x00A57F70 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "FixedArray.h"
template <> FixedArray<unsigned>::~FixedArray() throw();

#include "GraphicsStructures/CSpeedTreeWind.h"
#include "GraphicsStructures/CSpeedTreeWind/WindInstance.h"
#include "GraphicsStructures/CSpeedTreeWind/ClothParameters.h"
#include "GraphicsStructures/ClothWind.h"
#include "Graphics/IWindInstance.h"
#include "Graphics/IWindInstanceContainer.h"
#include "Gff4/StructReader.h"
#include "Gff4/ImageView.h"
#include "ECBase/ECDynArrayOps.h"
#include "Core/PointerArray.h"
#include "Math/Matrix4x4fArray.h"
#include "Math/Matrix4x4fUA.h"
#include "Math/Vector3f.h"
#include <dao_x87.h>
#include <math.h>
#include <xmmintrin.h>

// SpeedTree wind constants in .rdata (0x00B59354..0x00B59358; flanked by PI at 0x00B59350 and EPSILON at 0x00B5935C).
extern const float kSpeedTreeRadToDeg = 57.295780181884766f; // 0x00B59354
extern const float kSpeedTreeUnitScale = 1.0f;               // 0x00B59358

namespace Gff4
{
static __forceinline float ReadFloatId(StructReader &reader, unsigned id, float *value, TemplateView *view)
{
    Field *field = reader.GetTemplateView(view)->FindFieldById(id);
    return reader.ReadFloat(field, value);
}

static __forceinline unsigned char ReadByteId(StructReader &reader, unsigned id, unsigned char *value, TemplateView *view)
{
    Field *field = reader.GetTemplateView(view)->FindFieldById(id);
    return reader.ReadByte(field, value);
}
} // namespace Gff4

inline Vector3 *Vector3::Normalized(Vector3 *__restrict out, const Vector3 *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (lenSq <= 0.000001f)
    {
        Vector3 *u = ((Vector3 *)&Vector3f::UnitX());
        out->x = u->x;
        out->y = u->y;
        out->z = u->z;
        return out;
    }
    float len = (float)sqrt((double)lenSq);
    float r = 1.0f / len;
    out->x = v->x * r;
    out->y = v->y * r;
    out->z = v->z * r;
    return out;
}

static __forceinline float *AtFloat(FixedArray<float> &a, unsigned int index)
{
    if (index >= a.count)
        return &FixedArray<float>::s_default;
    return reinterpret_cast<float *>(a.data) + index;
}

typedef ECBase::ECDynArray<GraphicsStructures::CSpeedTreeWind::WindInstance *> WArr;

extern const unsigned int DAT_00AF046C;

void *operator new(unsigned);
void operator delete(void *) throw();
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
    v[0] = 1e+01f;
    v[1] = 4.0f;
    v[2] = 0.01f;
    v[3] = 0.3f;
}

// From
// src/Rendering/0x00A55CC0_GraphicsStructures_CSpeedTreeWind_WindInstance_GetSmoothedOscillationValues.cpp
// FUNCTION: 0x00A55CC0
void GraphicsStructures::CSpeedTreeWind::WindInstance::GetSmoothedOscillationValues(float *out3)
{
    out3[0] = ((Smoother *)&v54)->value;
    out3[1] = ((Smoother *)&v64)->value;
    out3[2] = ((Smoother *)&v74)->value;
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

// From
// src/Rendering/0x00A55D70_GraphicsStructures_CSpeedTreeWind_SetBranchOscillationX.cpp
// FUNCTION: 0x00A55D70
void GraphicsStructures::CSpeedTreeWind::SetBranchOscillationX(float a, float b, float c, float d)
{
    branchOscillationX[0] = a;
    branchOscillationX[1] = b;
    branchOscillationX[2] = c;
    branchOscillationX[3] = d;
}

// From
// src/Rendering/0x00A55D90_GraphicsStructures_CSpeedTreeWind_SetBranchOscillationY.cpp
// FUNCTION: 0x00A55D90
void GraphicsStructures::CSpeedTreeWind::SetBranchOscillationY(float a, float b, float c, float d)
{
    branchOscillationY[0] = a;
    branchOscillationY[1] = b;
    branchOscillationY[2] = c;
    branchOscillationY[3] = d;
}

// From
// src/Rendering/0x00A55DB0_GraphicsStructures_CSpeedTreeWind_SetLeafRocking.cpp
// FUNCTION: 0x00A55DB0
void GraphicsStructures::CSpeedTreeWind::SetLeafRocking(float a, float b, float c, float d)
{
    leafRocking[0] = a;
    leafRocking[1] = b;
    leafRocking[2] = c;
    leafRocking[3] = d;
}

// From
// src/Rendering/0x00A55DD0_GraphicsStructures_CSpeedTreeWind_SetLeafRustling.cpp
// FUNCTION: 0x00A55DD0
void GraphicsStructures::CSpeedTreeWind::SetLeafRustling(float a, float b, float c, float d)
{
    leafRustling[0] = a;
    leafRustling[1] = b;
    leafRustling[2] = c;
    leafRustling[3] = d;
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
{
    values[0] = 0.0f;
    values[1] = 0.0f;
    values[2] = 0.0f;
    values[3] = 0.0f;
    values[4] = 0.0f;
    values[5] = 0.0f;
    values[6] = 0.0f;
    values[7] = 0.0f;
    values[8] = 0.0f;
    values[9] = 0.0f;
    const Vector3f &z = Vector3f::Zero();
    direction.x = z.x;
    direction.y = z.y;
    direction.z = z.z;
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

// From src/Core/0x00A55F00_Math_Matrix4x4f_Matrix4x4f.cpp
// FUNCTION: 0x00A55F00
Math::Matrix4x4fUA::Matrix4x4fUA()
{
    row0.x = 1.0f;
    row0.y = 0.0f;
    row0.z = 0.0f;
    row0.w = 0.0f;
    row1.x = 0.0f;
    row1.z = 0.0f;
    row1.w = 0.0f;
    row2.x = 0.0f;
    row2.y = 0.0f;
    row1.y = 1.0f;
    row2.z = 1.1f;
    row2.w = 0.0f;
    row3.x = 0.0f;
    row3.y = 0.0f;
    row3.z = 0.0f;
    row3.w = 1.0f;
}

// From src/Core/0x00A55F40_Math_Matrix4x4f_RotateAxis.cpp
// FUNCTION: 0x00A55F40
void Math::Matrix4x4fUA::RotateAxis(float angleDegrees, float x, float y, float z)
{
    float c;
    DAO_SinCos((float)(angleDegrees / (double)kSpeedTreeRadToDeg), &angleDegrees, &c);
    float s = angleDegrees;
    float t = (float)(1.0 - c);
    Floats()[0] = t * x * x + c;
    Floats()[1] = t * x * y + s * z;
    Floats()[2] = t * x * z - s * y;
    Floats()[3] = 0.0f;
    Floats()[4] = t * x * y - s * z;
    Floats()[5] = t * y * y + c;
    Floats()[6] = t * y * z + s * x;
    Floats()[7] = 0.0f;
    Floats()[8] = t * x * z + s * y;
    Floats()[9] = t * y * z - s * x;
    Floats()[10] = t * z * z + c;
    Floats()[11] = 0.0f;
    Floats()[12] = 0.0f;
    Floats()[13] = 0.0f;
    Floats()[14] = 0.0f;
    Floats()[15] = 1.0f;
}

// From src/Core/0x00A56050_Math_Matrix4x4f_Multiply3x3.cpp
// FUNCTION: 0x00A56050
Math::Matrix4x4fUA Math::Matrix4x4fUA::Multiply3x3(const Matrix4x4fUA &right) const
{
    Matrix4x4fUA r;
    r.Floats()[0] = right.Floats()[0] * Floats()[0] + right.Floats()[4] * Floats()[1] + right.Floats()[8] * Floats()[2];
    r.Floats()[1] = right.Floats()[1] * Floats()[0] + right.Floats()[5] * Floats()[1] + Floats()[2] * right.Floats()[9];
    r.Floats()[2] =
        right.Floats()[2] * Floats()[0] + right.Floats()[6] * Floats()[1] + Floats()[2] * right.Floats()[10];
    r.Floats()[4] = Floats()[5] * right.Floats()[4] + Floats()[4] * right.Floats()[0] + right.Floats()[8] * Floats()[6];
    r.Floats()[5] = right.Floats()[5] * Floats()[5] + right.Floats()[1] * Floats()[4] + right.Floats()[9] * Floats()[6];
    r.Floats()[6] =
        right.Floats()[6] * Floats()[5] + right.Floats()[2] * Floats()[4] + right.Floats()[10] * Floats()[6];
    r.Floats()[8] =
        Floats()[9] * right.Floats()[4] + Floats()[8] * right.Floats()[0] + right.Floats()[8] * Floats()[10];
    r.Floats()[9] =
        Floats()[9] * right.Floats()[5] + Floats()[8] * right.Floats()[1] + right.Floats()[9] * Floats()[10];
    r.Floats()[10] =
        right.Floats()[6] * Floats()[9] + Floats()[8] * right.Floats()[2] + right.Floats()[10] * Floats()[10];
    return r;
}

// FUNCTION: 0x00A56140
void GraphicsStructures::CSpeedTreeWind::WindInstance::Smoother::Advance(float a, float b, float c)
{
    if (a > 1.0)
        a = 1.0;
    float fVar2 = a * b * (target - value);
    if (c != 0.0f)
    {
        if (fabsf(fVar2) > fabsf(previousDelta))
        {
            if (a > 0.0f)
            {
                if (previousTimeStep > 0.0f)
                {
                    float d = fVar2 / a - previousDelta / previousTimeStep;
                    if (d < -c)
                        d = -c;
                    if (d > c)
                        d = c;
                    fVar2 = d * a + previousDelta;
                }
            }
        }
        previousDelta = fVar2;
        previousTimeStep = a;
    }
    value = fVar2 + value;
}

// FUNCTION: 0x00A562B0
void GraphicsStructures::CSpeedTreeWind::WindInstance::Oscillation::Fill(void *params, float dt, float t)
{
    float *p = (float *)params;
    float amp = p[0] + t * (p[1] - p[0]);
    float x = p[2] + t * (p[3] - p[2]);
    phase = x * dt + phase;
    unsigned n = Values().count;
    float fn = (float)n;
    float freq = (float)(6.283180236816406 / fn);
    for (unsigned i = 0; i < n; ++i)
    {
        float arg = (float)i * freq + phase;
        float s = sin(arg);
        float *out = (i >= Values().count) ? &FixedArray<float>::s_default : (float *)Values().data + i;
        *out = s * amp;
    }
}

// FUNCTION: 0x00A56370
inline GraphicsStructures::CSpeedTreeWind::WindInstance::Oscillation::~Oscillation()
{
}

// From
// src/Rendering/0x00A56380_GraphicsStructures_CSpeedTreeWind_WindInstance_GetWindMatrix.cpp
// FUNCTION: 0x00A56380
void *GraphicsStructures::CSpeedTreeWind::WindInstance::GetWindMatrix(unsigned int index)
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
void *GraphicsStructures::CSpeedTreeWind::WindInstance::GetLeafAngleMatrix(unsigned int index)
{
    Math::Matrix4x4fUA *result = 0;
    if (index < windMatrices.count)
    {
        if (index >= leafAngleMatrices.count)
        {
            return &ECBase::ECDynArray<Math::Matrix4x4fUA>::s_default;
        }
        result = leafAngleMatrices.data + index;
    }
    return result;
}

// From
// src/Rendering/0x00A563D0_GraphicsStructures_CSpeedTreeWind_WindInstance_GetRustleAngles.cpp
// FUNCTION: 0x00A563D0
bool GraphicsStructures::CSpeedTreeWind::WindInstance::GetRustleAngles(void *out)
{
    FixedArray<float> *o = (FixedArray<float> *)out;
    unsigned int count = o->count;
    bool result = false;
    if (count == leafRustle.angles.count)
    {
        float *src = AtFloat(*((FixedArray<float> *)&leafRustle.angles), 0);
        float *dst = &FixedArray<float>::s_default;
        if (count > 0)
        {
            dst = (float *)o->data;
        }
        memcpy(dst, src, count * 4);
        result = true;
    }
    return result;
}

// From
// src/Rendering/0x00A56410_GraphicsStructures_CSpeedTreeWind_WindInstance_GetRockAngles.cpp
// FUNCTION: 0x00A56410
bool GraphicsStructures::CSpeedTreeWind::WindInstance::GetRockAngles(void *out)
{
    struct OutArray
    {
        float *data;
        unsigned int count;
    };
    OutArray *o = (OutArray *)out;
    unsigned int n = o->count;
    bool result = false;
    if (n == leafRock.angles.count)
    {
        _ReadWriteBarrier();
        float *src = (leafRock.angles.count <= 0) ? &FixedArray<float>::s_default : (float *)leafRock.angles.data;
        float *dst = &FixedArray<float>::s_default;
        if (n > 0)
        {
            dst = o->data;
        }
        memcpy(dst, src, n * 4);
        result = true;
    }
    return result;
}

// From
// src/Rendering/0x00A56450_GraphicsStructures_CSpeedTreeWind_SetStrengthAndDirection.cpp
// FUNCTION: 0x00A56450
void GraphicsStructures::CSpeedTreeWind::SetStrengthAndDirection(float strength, void *direction, bool all)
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
    __declspec(align(16)) struct
    {
        float x, y, z, w;
    } n;
    ::Vector3::Normalized((::Vector3 *)&n, (const ::Vector3 *)direction);
    _mm_store_ps(&this->direction.x, *(__m128 *)&n);
    unsigned int count = windInstances.count;
    for (unsigned int i = 0; i < count; ++i)
    {
        WindInstance **pp = i >= windInstances.count ? &ECBase::ECDynArray<WindInstance *>::s_default
                                                     : &((WindInstance **)windInstances.data)[i];
        WindInstance *w = *pp;
        if (w)
        {
            w->v44.x = strength;
            w->v54.x = n.x;
            w->v64.x = n.y;
            w->v74.x = n.z;
            if (all)
            {
                w->v44.y = strength;
                w->v54.y = n.x;
                w->v64.y = n.y;
                w->v74.y = n.z;
            }
        }
    }
}

// From
// src/Rendering/0x00A566C0_GraphicsStructures_CSpeedTreeWind_GetWindInstance.cpp
// FUNCTION: 0x00A566C0
GraphicsStructures::CSpeedTreeWind *GraphicsStructures::CSpeedTreeWind::GetWindInstance(unsigned int index)
{
    WindInstance **slot = (index >= windInstances.count) ? &ECBase::ECDynArray<WindInstance *>::s_default
                                                         : &((WindInstance **)windInstances.data)[index];
    return (CSpeedTreeWind *)*slot;
}

// From
// src/Rendering/0x00A566F0_GraphicsStructures_CSpeedTreeWind_GetStrengthAndDirection.cpp
// FUNCTION: 0x00A566F0
void GraphicsStructures::CSpeedTreeWind::GetStrengthAndDirection(float *outStrength, void *outDirection)
{
    *outStrength = strength;
    *(__m128 *)outDirection = *(__m128 *)&direction;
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
    DAO_SinCos(degrees / 57.295780181884766, &s, &c);
    m.Floats()[0] = 1.0f;
    m.Floats()[1] = 0.0f;
    m.Floats()[2] = 0.0f;
    m.Floats()[4] = 0.0f;
    m.Floats()[5] = c;
    m.Floats()[6] = s;
    m.Floats()[8] = 0.0f;
    m.Floats()[9] = -s;
    m.Floats()[10] = c;
    struct Mat4
    {
        float v[16];
    };
    *(Mat4 *)this = *(Mat4 *)&m.Multiply3x3(*this);
}

// From src/Core/0x00A569B0_Math_Matrix4x4f_RotateY.cpp
// FUNCTION: 0x00A569B0
void Math::Matrix4x4fUA::RotateY(float degrees)
{
    Matrix4x4fUA m;
    float s, c;
    DAO_SinCos(degrees / 57.295780181884766, &s, &c);
    m.Floats()[0] = c;
    m.Floats()[1] = 0.0f;
    m.Floats()[2] = -s;
    m.Floats()[4] = 0.0f;
    m.Floats()[5] = 1.0f;
    m.Floats()[6] = 0.0f;
    m.Floats()[8] = s;
    m.Floats()[9] = 0.0f;
    m.Floats()[10] = c;
    struct Mat4
    {
        float v[16];
    };
    *(Mat4 *)this = *(Mat4 *)&m.Multiply3x3(*this);
}

// From src/Core/0x00A56A60_Math_Matrix4x4f_RotateZ.cpp
// FUNCTION: 0x00A56A60
void Math::Matrix4x4fUA::RotateZ(float degrees)
{
    Matrix4x4fUA m;
    float rad = degrees / 57.295780181884766;
    float s, c;
    DAO_SinCos(rad, &s, &c);
    m.Floats()[0] = c;
    m.Floats()[1] = s;
    m.Floats()[2] = 0.0f;
    m.Floats()[4] = -s;
    m.Floats()[5] = c;
    m.Floats()[6] = 0.0f;
    m.Floats()[8] = 0.0f;
    m.Floats()[9] = 0.0f;
    m.Floats()[10] = 1.0f;
    struct Mat4
    {
        float v[16];
    };
    *(Mat4 *)this = *(Mat4 *)&m.Multiply3x3(*this);
}

// From
// src/Rendering/0x00A56B10_GraphicsStructures_CSpeedTreeWind_WindInstance_SetMatrixAndLeafAngleCounts.cpp
// FUNCTION: 0x00A56B10
void GraphicsStructures::CSpeedTreeWind::WindInstance::SetMatrixAndLeafAngleCounts(int numWindMatrices,
                                                                                   int numLeafAngles)
{
    if (numWindMatrices < 1)
    {
        numWindMatrices = 1;
    }
    else if (numWindMatrices > 7)
    {
        numWindMatrices = 7;
    }
    if (numLeafAngles < 1)
    {
        numLeafAngles = 1;
    }
    windMatrices.Clear();
    windMatrices.Resize(numWindMatrices);
    branchOscillationX.angles.Free();
    branchOscillationY.angles.Free();
    branchOscillationX.Values().Resize(numWindMatrices);
    branchOscillationY.Values().Resize(numWindMatrices);
    leafRock.angles.Free();
    leafRustle.angles.Free();
    leafAngleMatrices.Clear();
    leafRock.Values().Resize(numLeafAngles);
    leafRustle.Values().Resize(numLeafAngles);
    leafAngleMatrices.Resize(numLeafAngles);
}

// From
// src/Rendering/0x00A56BC0_GraphicsStructures_CSpeedTreeWind_WindInstance_Advance.cpp
// FUNCTION: 0x00A56BC0
void CSpeedTreeWind::WindInstance::Advance(float time, float *cameraDirection, bool a, bool b)
{
    float dt = time - lastUpdateTime;
    lastUpdateTime = time;
    if (gustEndTime < time)
    {
        gustStrength = 0.0f;
        double chance = owner->gustFrequency * dt;
        if ((double)rand() / 32767.0 < chance)
        {
            float r = (float)((double)rand() / 32767.0);
            gustStrength =
                ((owner->gustStrengthMax - owner->gustStrengthMin) * r + owner->gustStrengthMin) * owner->strength;
            r = (float)((double)rand() / 32767.0);
            float duration = (owner->gustDurationMax - owner->gustDurationMin) * r + owner->gustDurationMin;
            gustEndTime = duration + time;
        }
    }
    ((Smoother *)&v44)->target = owner->strength + gustStrength;
    if (((Smoother *)&v44)->target > 1.0f)
        ((Smoother *)&v44)->target = 1.0f;
    if (((Smoother *)&v44)->target < 0.0f)
        ((Smoother *)&v44)->target = 0.0f;
    ((Smoother *)&v44)->Advance(dt, owner->response, owner->limit);
    if (((Smoother *)&v44)->value > 1.0f)
        ((Smoother *)&v44)->value = 1.0f;
    if (((Smoother *)&v44)->value < 0.0f)
        ((Smoother *)&v44)->value = 0.0f;
    ((Smoother *)&v54)->Advance(dt, owner->response, owner->limit);
    ((Smoother *)&v64)->Advance(dt, owner->response, owner->limit);
    ((Smoother *)&v74)->Advance(dt, owner->response, owner->limit);
    float p1 = (float)pow(((Smoother *)&v44)->value, owner->bendExponent);
    float p2 = (float)pow(((Smoother *)&v44)->value, owner->leafExponent);
    float len = ((Smoother *)&v64)->value * ((Smoother *)&v64)->value +
                ((Smoother *)&v54)->value * ((Smoother *)&v54)->value +
                ((Smoother *)&v74)->value * ((Smoother *)&v74)->value;
    if (len != 0.0f)
        len = (float)sqrt(len);
    bendAngle = p1 * owner->maxBendAngle * len;
    branchOscillationX.Fill(&owner->branchOscillationX, dt, p1);
    branchOscillationY.Fill(&owner->branchOscillationY, dt, p1);
    leafRock.Fill(&owner->leafRocking, dt, p2);
    leafRustle.Fill(&owner->leafRustling, dt, p2);
    if (a)
    {
        float angle = -(float)atan2(((Smoother *)&v54)->value, ((Smoother *)&v64)->value), s, c;
        DAO_SinCos(angle, &s, &c);
        float x = -c, y = -s;
        Math::Matrix4x4fUA temp;
        unsigned count = windMatrices.count;
        for (unsigned i = 0; i < count; ++i)
        {
            float &bend = *AtFloat(branchOscillationY.Values(), i);
            windMatrices.At(i).RotateAxis(bend + bendAngle, x, y, 0.0f);
            temp.RotateAxis(*AtFloat(branchOscillationX.Values(), i), -y, x, 0.0f);
            windMatrices.At(i) = windMatrices.At(i).Multiply3x3(temp);
        }
    }
    if (b)
    {
        float z = (float)atan2(cameraDirection[1], cameraDirection[0]) * 57.295780181884766;
        float y = -(float)asin(cameraDirection[2]) * 57.295780181884766;
        unsigned count = leafAngleMatrices.count;
        for (unsigned i = 0; i < count; ++i)
        {
            Math::Matrix4x4fUA &m = leafAngleMatrices.At(i);
            m.Floats()[0] = 1;
            m.Floats()[1] = 0;
            m.Floats()[2] = 0;
            m.Floats()[3] = 0;
            m.Floats()[4] = 0;
            m.Floats()[6] = 0;
            m.Floats()[7] = 0;
            m.Floats()[8] = 0;
            m.Floats()[9] = 0;
            m.Floats()[5] = 1;
            m.Floats()[10] = 1.1f;
            m.Floats()[11] = 0;
            m.Floats()[12] = 0;
            m.Floats()[13] = 0;
            m.Floats()[14] = 0;
            m.Floats()[15] = 1;
            m.RotateZ(z);
            m.RotateY(y);
            m.RotateZ(*AtFloat(leafRustle.Values(), i));
            m.RotateX(*AtFloat(leafRock.Values(), i));
        }
    }
    phase += (float)pow(((Smoother *)&v44)->value, 1.0f) * s_phaseRate * dt;
}

// From
// src/Rendering/0x00A57150_GraphicsStructures_CSpeedTreeWind_CSpeedTreeWind.cpp
// FUNCTION: 0x00A57150
GraphicsStructures::CSpeedTreeWind::~CSpeedTreeWind()
{
    unsigned int count = windInstances.count;
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            WindInstance **pp;
            if (i >= (unsigned int)windInstances.count)
            {
                pp = &ECBase::ECDynArray<WindInstance *>::s_default;
            }
            else
            {
                pp = ((WindInstance **)windInstances.data) + i;
            }
            WindInstance *inst = *pp;
            if (inst != 0)
            {
                delete inst;
            }
            i = i + 1;
        } while (i < count);
    }
}

// From
// src/Rendering/0x00A571F0_GraphicsStructures_CSpeedTreeWind_SetNumWindMatricesAndLeafAngles.cpp
// FUNCTION: 0x00A571F0
void GraphicsStructures::CSpeedTreeWind::SetNumWindMatricesAndLeafAngles(int matrices, int leafAngles)
{
    if (matrices < 1)
    {
        matrices = 1;
    }
    else if (matrices > 7)
    {
        matrices = 7;
    }
    if (leafAngles < 1)
    {
        leafAngles = 1;
    }
    unsigned int count = windInstances.count;
    unsigned int i = 0;
    windMatrixCount = matrices;
    leafAngleCount = leafAngles;
    if (count > 0)
    {
        do
        {
            WindInstance **p;
            if (i >= windInstances.count)
            {
                p = (WindInstance **)&ECBase::ECDynArray<WindInstance *>::s_default;
            }
            else
            {
                p = (WindInstance **)windInstances.data + i;
            }
            if (*p != 0)
            {
                (*p)->SetMatrixAndLeafAngleCounts(windMatrixCount, leafAngleCount);
            }
            ++i;
        } while (i < count);
    }
}

// From src/Rendering/0x00A57270_GraphicsStructures_CSpeedTreeWind_Advance.cpp
// FUNCTION: 0x00A57270
void GraphicsStructures::CSpeedTreeWind::Advance(float time, void *cameraDirection, bool a, bool b)
{
    unsigned int count = windInstances.count;
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            WindInstance **slot = (i >= windInstances.count) ? &ECBase::ECDynArray<WindInstance *>::s_default
                                                             : (WindInstance **)windInstances.data + i;
            WindInstance *w = *slot;
            if (w != 0)
            {
                w->Advance(time, (float *)cameraDirection, a, b);
            }
            ++i;
        } while (i < count);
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
GraphicsStructures::CSpeedTreeWind::WindInstance::WindInstance(void *owner)
    : owner((CSpeedTreeWind *)owner), lastUpdateTime(0.0f), gustStrength(0.0f), gustEndTime(0.0f), bendAngle(0.0f),
      windMatrices(0), leafAngleMatrices(0), phase(0.0f)
{
    SetMatrixAndLeafAngleCounts(1, 1);
}

// From
// src/Rendering/0x00A573F0_GraphicsStructures_CSpeedTreeWind_WindInstance_GetOwnerParameters.cpp
// FUNCTION: 0x00A573F0
void *GraphicsStructures::CSpeedTreeWind::WindInstance::GetOwnerParameters()
{
    return &owner->clothParameters;
}

// From
// src/Rendering/0x00A57400_GraphicsStructures_CSpeedTreeWind_WindInstance_WindInstance.cpp
// FUNCTION: 0x00A57400
GraphicsStructures::CSpeedTreeWind::WindInstance::~WindInstance()
{
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// From
// src/Rendering/0x00A57490_GraphicsStructures_CSpeedTreeWind_CSpeedTreeWind.cpp
// FUNCTION: 0x00A57490
GraphicsStructures::CSpeedTreeWind::CSpeedTreeWind(int count)
    : maxBendAngle(35.0f), response(0.4f), limit(0.01f), gustStrengthMin(0.0f), gustStrengthMax(1.0f),
      gustDurationMin(0.0f), gustDurationMax(1.0f), gustFrequency(10.0f), bendExponent(1.0f), leafExponent(1.0f),
      strength(1.0f), windInstances(0)
{
    unsigned int i = 0;
    SetNumWindMatricesAndLeafAngles(1, 1);
    windInstances.Resize(count);
    FixedArray<unsigned int> *arr = &windInstances;
    if ((unsigned int)count > 0)
    {
        do
        {
            WindInstance *p = new WindInstance(this);
            WindInstance **slot;
            if (i >= arr->count)
                slot = &ECBase::ECDynArray<WindInstance *>::s_default;
            else
                slot = (WindInstance **)arr->data + i;
            i = i + 1;
            *slot = p;
        } while (i < (unsigned int)count);
    }
}

// From src/Rendering/0x00A57610_GraphicsStructures_CSpeedTreeWind_Create.cpp
// FUNCTION: 0x00A57610
void *GraphicsStructures::CSpeedTreeWind::Create(void *arg)
{
    return new CSpeedTreeWind((int)arg);
}

// From src/Rendering/0x00A57680_GraphicsStructures_CSpeedTreeWind_LoadWnd.cpp
// FUNCTION: 0x00A57680
bool GraphicsStructures::CSpeedTreeWind::LoadWnd(void *name)
{
    static const float s_defaultGustFrequency = 9.96f;
    Resources resource = Resources::Find(*(ECBase::ECString *)name, DAT_00AF046C);
    if (!resource.resource)
        return false;
    {
        struct __declspec(align(16)) Dir4
        {
            float x, y, z, w;
        };
        struct
        {
            struct
            {
                float def, b, a, d, c;
            } settings;
            Gff4::ImageView image;
            Gff4::StructReader reader;
        } input;
        Gff4::ImageView &image = input.image;
        unsigned size = resource.Size();
        image = Gff4::ImageView(resource.Data(), size);
        if (!image.IsValid())
            return false;
        {
            Gff4::StructReader &reader = input.reader;
            image.GetRootStructReader(&reader);
            struct
            {
                ClothDirection v;
                union
                {
                    Dir4 d;
                    Gff4::TemplateView dview;
                };
                Gff4::TemplateView view;
            } vectors;
            ClothDirection &v = vectors.v;
            Dir4 &d = vectors.d;
            ::Vector3 &temp = *(::Vector3 *)&vectors.view;
            Gff4::TemplateView *view = &vectors.view;

            input.settings.def = 0.0f;
            input.settings.def = Gff4::ReadFloatId(reader, 0x55f3, &input.settings.def, &vectors.dview);
            d.x = 0.0f;
            d.y = 0.0f;
            d.z = 0.0f;
            reader.ReadFloatVector3(&v, reader.GetTemplateView(view)->FindFieldById(0x55f4), &d.x);
            *(__m128 *)&v = *(__m128 *)::Vector3::Normalized(&temp, (const ::Vector3 *)&v);
            SetStrengthAndDirection(input.settings.def, &v, true);
            input.settings.def = 0.0f;
            input.settings.a = Gff4::ReadFloatId(reader, 0x55fa, &input.settings.def, view);
            input.settings.def = 0.0f;
            input.settings.b = Gff4::ReadFloatId(reader, 0x55fb, &input.settings.def, view);
            input.settings.def = 0.0f;
            input.settings.c = Gff4::ReadFloatId(reader, 0x55fc, &input.settings.def, view);
            input.settings.def = 0.0f;
            input.settings.d = Gff4::ReadFloatId(reader, 0x55fd, &input.settings.def, view);
            input.settings.def = s_defaultGustFrequency;
            input.settings.def = Gff4::ReadFloatId(reader, 0xe92, &input.settings.def, view) / 60.0;
            SetFloatPair_0x10(input.settings.a, input.settings.b);
            SetGustDurationMinMax(input.settings.c, input.settings.d);
            SetFloat_0x20(input.settings.def);
            unsigned char byte = 0;
            char m = Gff4::ReadByteId(reader, 0x5604, &byte, view);
            byte = 0;
            char n = Gff4::ReadByteId(reader, 0x5605, &byte, view);
            SetNumWindMatricesAndLeafAngles(m, n);
            input.settings.c = 0.0f;
            input.settings.d = Gff4::ReadFloatId(reader, 0x5606, &input.settings.c, view);
            input.settings.c = 0.0f;
            input.settings.c = Gff4::ReadFloatId(reader, 0x5607, &input.settings.c, view);
            SetResponseAndLimit(input.settings.d, input.settings.c);
            input.settings.c = 0.0f;
            (volatile float &)input.settings.c = Gff4::ReadFloatId(reader, 0x5608, &input.settings.c, view);
            SetMaxBendAngle((float &)input.settings.c);
            input.settings.c = 0.0f;
            input.settings.d = Gff4::ReadFloatId(reader, 0x5609, &input.settings.c, view);
            input.settings.c = 0.0f;
            input.settings.c = Gff4::ReadFloatId(reader, 0x560a, &input.settings.c, view);
            SetFloat2_0x24(input.settings.d, input.settings.c);
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            v.w = 1.0f;
            reader.ReadFloatVector4(&d, reader.GetTemplateView(view)->FindFieldById(0x560b), &v.x);
            SetBranchOscillationX(d.x, d.z, d.y, d.w);
            d.x = 0.0f;
            d.y = 0.0f;
            d.z = 0.0f;
            d.w = 1.0f;
            reader.ReadFloatVector4(&v, reader.GetTemplateView(view)->FindFieldById(0x560c), &d.x);
            SetBranchOscillationY(v.x, v.z, v.y, v.w);
            d.x = 0.0f;
            d.y = 0.0f;
            d.z = 0.0f;
            d.w = 1.0f;
            reader.ReadFloatVector4(&v, reader.GetTemplateView(view)->FindFieldById(0x560d), &d.x);
            SetLeafRocking(v.x, v.z, v.y, v.w);
            d.x = 0.0f;
            d.y = 0.0f;
            d.z = 0.0f;
            d.w = 1.0f;
            reader.ReadFloatVector4(&v, reader.GetTemplateView(view)->FindFieldById(0x560e), &d.x);
            SetLeafRustling(v.x, v.z, v.y, v.w);
            input.settings.c = 0.0f;
            input.settings.d = 0.0f;
            input.settings.c = Gff4::ReadFloatId(reader, 0x5610, &input.settings.c, view);
            clothParameters.values[0] = Gff4::ReadFloatId(reader, 0x560f, &input.settings.d, &vectors.dview);
            clothParameters.values[1] = input.settings.c;
            input.settings.c = 0.0f;
            (volatile float &)input.settings.c = Gff4::ReadFloatId(reader, 0x5611, &input.settings.c, view);
            clothParameters.values[2] = (float &)input.settings.c;
            input.settings.c = 0.0f;
            input.settings.d = 0.0f;
            input.settings.a = Gff4::ReadFloatId(reader, 0x5613, &input.settings.c, view);
            input.settings.c = Gff4::ReadFloatId(reader, 0x5612, &input.settings.d, &vectors.dview);
            clothParameters.values[3] = input.settings.c;
            clothParameters.values[4] = input.settings.a;
            input.settings.c = 0.0f;
            input.settings.d = 0.0f;
            input.settings.a = Gff4::ReadFloatId(reader, 0x5615, &input.settings.c, view);
            input.settings.c = Gff4::ReadFloatId(reader, 0x5614, &input.settings.d, &vectors.dview);
            clothParameters.values[5] = input.settings.c;
            clothParameters.values[6] = input.settings.a;
            input.settings.c = 0.0f;
            input.settings.d = 0.0f;
            input.settings.a = Gff4::ReadFloatId(reader, 0x5617, &input.settings.c, view);
            input.settings.c = Gff4::ReadFloatId(reader, 0x5616, &input.settings.d, &vectors.dview);
            clothParameters.values[7] = input.settings.c;
            clothParameters.values[8] = input.settings.a;
            input.settings.c = 0.0f;
            d.x = 0.0f;
            d.y = 0.0f;
            d.z = 0.0f;
            reader.ReadFloatVector3(&v, reader.GetTemplateView(view)->FindFieldById(0x5619), &d.x);
            input.settings.c = Gff4::ReadFloatId(reader, 0x5618, &input.settings.c, &vectors.dview);
            clothParameters.values[9] = input.settings.c;
            clothParameters.direction = v;
            return true;
        }
    }
    return false;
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
    return v44.value;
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
