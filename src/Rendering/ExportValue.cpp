// The original translation unit of the object 0x005657D0..0x00565F10 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/ObjectNodeUsePointBlueprint.h"
#include "GraphicsStructures/ObjectNodeSnaptoPointBlueprint.h"
#include "GraphicsStructures/ObjectNodeUsePoint.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "GraphicsStructures/Object.h"
#include "Math/VectorUA4f.h"
#include <new>
#include "GUI/HeadPreset.h"
#include "Graphics/Batch.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeEmitterTargetBlueprint.h"
#include "Math/Matrix4x4f.h"
#include "Physics/RigidBodyPrototype.h"
#include "Quaternion.h"
#include "GraphicsStructures/ModelExport.h"
#include "GraphicsStructures/ExportValue.h"

template <> __forceinline ECBase::ECDynArray<GraphicsStructures::ObjectNodeBlueprint *>::~ECDynArray()
{
}

// From src/Rendering/0x00565A00_GraphicsStructures_ExportValue_ExportValue.cpp
// NONMATCHING: 32 bytes differ; VC8 sees ExportValue::Set preserves ecx/edx in the same TU and omits push esi/edi (33 vs 39 bytes)
// FUNCTION: 0x00565A00
void GraphicsStructures::ExportValue::InitScalar2(float *source, wchar_t *name)
{
    Set(source);
    unk18 = -1;
    unk1C = -1;
    this->name = name;
    value = *source;
}

// From src/Rendering/0x00565E90_GraphicsStructures_ExportValue_Init.cpp
// NONMATCHING: 49 bytes differ; VC8 sees ExportValue::Init preserves ecx/edx in the same TU and omits push esi/edi (51 vs 57 bytes)
// FUNCTION: 0x00565E90
void GraphicsStructures::ExportValue::Init2(float *source, wchar_t *name)
{
    Init(const_cast<const float *>(source));
    unk18 = -1;
    unk1C = -1;
    this->name = name;
    x = source[0];
    y = source[1];
    z = source[2];
    w = source[3];
}

// From src/Rendering/0x005657D0_GraphicsStructures_ExportValue_ExportValue.cpp
// FUNCTION: 0x005657D0
void GraphicsStructures::ExportValue::Set(float *source)
{
    target = source;
    value = *source;
}

// From src/Rendering/0x00565A30_GraphicsStructures_ExportValue_ExportValue.cpp
// FUNCTION: 0x00565A30
void GraphicsStructures::ExportValue::Init(void *source)
{
    target = (float *)source;
    row = *(const __m128 *)source;
}

// From src/Rendering/0x00565A50_GraphicsStructures_ExportValue_ExportValue.cpp
// FUNCTION: 0x00565A50
void GraphicsStructures::ExportValue::Init(const float *source)
{
    target = (float *)source;
    x = source[0];
    y = source[1];
    z = source[2];
    w = source[3];
}

// From src/Rendering/0x00565A70_GraphicsStructures_ExportValue_ExportValue.cpp
// FUNCTION: 0x00565A70
void GraphicsStructures::ExportValue::Init(int *source)
{
    intTarget = source;
    irow[0] = source[0];
    irow[1] = source[1];
    irow[2] = source[2];
    irow[3] = source[3];
}

// From src/Rendering/0x00565D60_GraphicsStructures_ExportValue_operator.cpp
// FUNCTION: 0x00565D60
bool GraphicsStructures::ExportValue::operator<(const ExportValue &other) const
{
    const wchar_t *pwVar2;
    const wchar_t *pwVar3;
    switch (other.valueType)
    {
    case 0:
        pwVar3 = other.GetName<0>();
        break;
    case 1:
        pwVar3 = other.GetName<1>();
        break;
    case 2:
        pwVar3 = other.GetName<2>();
        break;
    case 3:
        pwVar3 = other.GetName<3>();
        break;
    default:
        pwVar3 = L"";
    }
    switch (valueType)
    {
    case 0:
        pwVar2 = GetName<0>();
        break;
    case 1:
        pwVar2 = GetName<1>();
        break;
    case 2:
        pwVar2 = GetName<2>();
        break;
    case 3:
        pwVar2 = GetName<3>();
        break;
    default:
        pwVar2 = L"";
    }
    return wcscmp(pwVar2, pwVar3) < 0;
}

// From src/Rendering/0x00565E50_GraphicsStructures_ExportValue_ExportValue.cpp
// FUNCTION: 0x00565E50
void GraphicsStructures::ExportValue::Init2(void *source, wchar_t *name)
{
    this->ExportValue::ExportValue(source);
    unk18 = -1;
    unk1C = -1;
    this->name = name;
    row = *(const __m128 *)source;
}

// From src/Rendering/0x00565ED0_GraphicsStructures_ExportValue_ExportValue.cpp
// FUNCTION: 0x00565ED0
void GraphicsStructures::ExportValue::Init(int *source, wchar_t *name)
{
    this->ExportValue::ExportValue(source);
    unk18 = -1;
    unk1C = -1;
    this->name = name;
    irow[0] = source[0];
    irow[1] = source[1];
    irow[2] = source[2];
    irow[3] = source[3];
}

// folded in the exe with Stub::GetDword_0x20 (0x009601A0)
template <unsigned int Type> const wchar_t *GraphicsStructures::ExportValue::GetName() const
{
    return name;
}

template __declspec(noinline) const wchar_t *GraphicsStructures::ExportValue::GetName<0>() const;

template __declspec(noinline) const wchar_t *GraphicsStructures::ExportValue::GetName<1>() const;

template __declspec(noinline) const wchar_t *GraphicsStructures::ExportValue::GetName<2>() const;

template __declspec(noinline) const wchar_t *GraphicsStructures::ExportValue::GetName<3>() const;
