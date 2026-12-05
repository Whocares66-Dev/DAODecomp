
#include "GraphicsStructures/CSpeedTreeWind.h"
#include "Math/Vector3f.h"
#include "GraphicsStructures/CSpeedTreeWind/WindInstance.h"
#include "Gff4/StructReader.h"
#include "Gff4/ImageView.h"

namespace Gff4
{
static __forceinline float ReadFloatId(StructReader &reader, unsigned id, float *value, void *view)
{
    void *field = reader.GetTemplateView(view)->FindFieldById(id);
    return reader.ReadFloat(field, value);
}
static __forceinline unsigned char ReadByteId(StructReader &reader, unsigned id, unsigned char *value, void *view)
{
    void *field = reader.GetTemplateView(view)->FindFieldById(id);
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

__forceinline Graphics::IWindInstanceContainer::~IWindInstanceContainer()
{
}
typedef ECBase::ECDynArray<GraphicsStructures::CSpeedTreeWind::WindInstance *> WArr;
extern const unsigned int DAT_00AF046C;
void *operator new(unsigned);
void operator delete(void *) throw();
// Folded with EclipsePrivate::CContent::SetOcclusion (0x005BDE60).
void GraphicsStructures::CSpeedTreeWind::SetFloatPair_0x10(float a, float b)
{
    gustStrengthMin = a;
    gustStrengthMax = b;
}
// FUNCTION: 0x00A55D60
void GraphicsStructures::CSpeedTreeWind::SetFloat_0x20(float f)
{
    gustFrequency = f;
}
// FUNCTION: 0x00A55C80
GraphicsStructures::CSpeedTreeWind::OscillationParameters::OscillationParameters()
{
    v[0] = 1e+01f;
    v[1] = 4.0f;
    v[2] = 0.01f;
    v[3] = 0.3f;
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

// From
// src/Rendering/0x00A55D40_GraphicsStructures_CSpeedTreeWind_SetGustDurationMinMax.cpp
// FUNCTION: 0x00A55D40
void GraphicsStructures::CSpeedTreeWind::SetGustDurationMinMax(float minDuration, float maxDuration)
{
    gustDurationMin = minDuration;
    gustDurationMax = maxDuration;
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
        image.data = resource.Data();
        image.size = size;
        if (!image.IsValid())
            return false;
        {
            Gff4::StructReader &reader = input.reader;
            image.GetRootStructReader(&reader);
            struct
            {
                ClothDirection v;
                ClothDirection d;
                int view[4];
            } vectors;
            ClothDirection &v = vectors.v;
            ClothDirection &d = vectors.d;
            ::Vector3 &temp = *(::Vector3 *)vectors.view;
            int *view = vectors.view;

            input.settings.def = 0.0f;
            input.settings.def = Gff4::ReadFloatId(reader, 0x55f3, &input.settings.def, &d);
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
            SetMaxBendAngle((volatile float &)input.settings.c);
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
            clothParameters.values[0] = Gff4::ReadFloatId(reader, 0x560f, &input.settings.d, &d);
            clothParameters.values[1] = input.settings.c;
            input.settings.c = 0.0f;
            (volatile float &)input.settings.c = Gff4::ReadFloatId(reader, 0x5611, &input.settings.c, view);
            clothParameters.values[2] = (volatile float &)input.settings.c;
            input.settings.c = 0.0f;
            input.settings.d = 0.0f;
            input.settings.a = Gff4::ReadFloatId(reader, 0x5613, &input.settings.c, view);
            input.settings.c = Gff4::ReadFloatId(reader, 0x5612, &input.settings.d, &d);
            clothParameters.values[3] = input.settings.c;
            clothParameters.values[4] = input.settings.a;
            input.settings.c = 0.0f;
            input.settings.d = 0.0f;
            input.settings.a = Gff4::ReadFloatId(reader, 0x5615, &input.settings.c, view);
            input.settings.c = Gff4::ReadFloatId(reader, 0x5614, &input.settings.d, &d);
            clothParameters.values[5] = input.settings.c;
            clothParameters.values[6] = input.settings.a;
            input.settings.c = 0.0f;
            input.settings.d = 0.0f;
            input.settings.a = Gff4::ReadFloatId(reader, 0x5617, &input.settings.c, view);
            input.settings.c = Gff4::ReadFloatId(reader, 0x5616, &input.settings.d, &d);
            clothParameters.values[7] = input.settings.c;
            clothParameters.values[8] = input.settings.a;
            input.settings.c = 0.0f;
            d.x = 0.0f;
            d.y = 0.0f;
            d.z = 0.0f;
            reader.ReadFloatVector3(&v, reader.GetTemplateView(view)->FindFieldById(0x5619), &d.x);
            input.settings.c = Gff4::ReadFloatId(reader, 0x5618, &input.settings.c, &d);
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
