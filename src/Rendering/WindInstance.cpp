#include "GraphicsStructures/CSpeedTreeWind/WindInstance.h"

using namespace GraphicsStructures;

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
    unsigned n = values.count;
    float fn = (float)n;
    float freq = (float)(6.283180236816406 / fn);
    for (unsigned i = 0; i < n; ++i)
    {
        float arg = (float)i * freq + phase;
        float s = sin(arg);
        float *out = (i >= values.count) ? &ECBase::ECStaticArray<float>::s_default : values.data + i;
        *out = s * amp;
    }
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
    ECBase::ECStaticArray<float> *o = (ECBase::ECStaticArray<float> *)out;
    unsigned int count = o->count;
    bool result = false;
    if (count == rustleAngles.count)
    {
        float *src = &((ECBase::ECStaticArray<float> *)&rustleAngles)->At(0);
        float *dst = &ECBase::ECStaticArray<float>::s_default;
        if (count > 0)
        {
            dst = o->data;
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
    if (n == rockAngles.count)
    {
        _ReadWriteBarrier();
        float *src = (rockAngles.count <= 0) ? &ECBase::ECStaticArray<float>::s_default : (float *)rockAngles.data;
        float *dst = &ECBase::ECStaticArray<float>::s_default;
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
    ((Core::PointerArray *)&branchOscillationXAngles)->Free();
    ((Core::PointerArray *)&branchOscillationYAngles)->Free();
    ((ECBase::ECDynArray<int> *)&branchOscillationXAngles)->Resize(numWindMatrices);
    ((ECBase::ECDynArray<int> *)&branchOscillationYAngles)->Resize(numWindMatrices);
    ((Core::PointerArray *)&rockAngles)->Free();
    ((Core::PointerArray *)&rustleAngles)->Free();
    leafAngleMatrices.Clear();
    ((ECBase::ECDynArray<int> *)&rockAngles)->Resize(numLeafAngles);
    ((ECBase::ECDynArray<int> *)&rustleAngles)->Resize(numLeafAngles);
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
            gustStrength = ((owner->unk14 - owner->unk10) * r + owner->unk10) * owner->strength;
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
    float p1 = (float)pow(((Smoother *)&v44)->value, owner->unk24);
    float p2 = (float)pow(((Smoother *)&v44)->value, owner->unk28);
    float len = ((Smoother *)&v64)->value * ((Smoother *)&v64)->value +
                ((Smoother *)&v54)->value * ((Smoother *)&v54)->value +
                ((Smoother *)&v74)->value * ((Smoother *)&v74)->value;
    if (len != 0.0f)
        len = (float)sqrt(len);
    bendAngle = p1 * owner->maxBendAngle * len;
    ((Oscillation *)&s14)->Fill(&owner->branchOscillationX, dt, p1);
    ((Oscillation *)&branchOscillationYPhase)->Fill(&owner->branchOscillationY, dt, p1);
    ((Oscillation *)&leafRockPhase)->Fill(&owner->leafRocking, dt, p2);
    ((Oscillation *)&leafRustlePhase)->Fill(&owner->leafRustling, dt, p2);
    if (a)
    {
        float angle = -(float)atan2(((Smoother *)&v54)->value, ((Smoother *)&v64)->value), s, c;
        DAO_SinCos(angle, &s, &c);
        float x = -c, y = -s;
        Math::Matrix4x4fUA temp;
        unsigned count = windMatrices.count;
        for (unsigned i = 0; i < count; ++i)
        {
            float &bend = ((Oscillation *)&branchOscillationYPhase)->values.At(i);
            windMatrices.At(i).RotateAxis(bend + bendAngle, x, y, 0.0f);
            temp.RotateAxis(((Oscillation *)&s14)->values.At(i), -y, x, 0.0f);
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
            m.RotateZ(((Oscillation *)&leafRustlePhase)->values.At(i));
            m.RotateX(((Oscillation *)&leafRockPhase)->values.At(i));
        }
    }
    phase += (float)pow(((Smoother *)&v44)->value, 1.0f) * s_phaseRate * dt;
}

// From
// src/Rendering/0x00A572E0_GraphicsStructures_CSpeedTreeWind_WindInstance_WindInstance.cpp
// FUNCTION: 0x00A572E0
GraphicsStructures::CSpeedTreeWind::WindInstance::WindInstance(void *owner)
    : owner((CSpeedTreeWind *)owner), lastUpdateTime(0.0f), gustStrength(0.0f), gustEndTime(0.0f),
      branchOscillationXAngles(0), branchOscillationYPhase(0.0f), branchOscillationYAngles(0), leafRockPhase(0.0f),
      rockAngles(0), leafRustlePhase(0.0f), rustleAngles(0), bendAngle(0.0f), windMatrices(0), leafAngleMatrices(0),
      phase(0.0f)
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
