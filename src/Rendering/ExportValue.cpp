// The original translation unit of the object 0x005657D0..0x00565F10 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ExportValue.h"
#include "Math/PointUA4f.h"
#include "Math/Vector3f.h"
#include "Quaternion.h"

// FUNCTION: 0x005657D0
inline __declspec(noinline) void GraphicsStructures::ExportValue::Init(float *source)
{
    target = source;
    value = *source;
}

// FUNCTION: 0x00565A00
void GraphicsStructures::ExportValue::Init(float *source, const wchar_t *name)
{
    Init(source);
    unk18 = -1;
    unk1C = -1;
    this->name = name;
    value = *source;
}

// FUNCTION: 0x00565A30
inline __declspec(noinline) void GraphicsStructures::ExportValue::Init(Vector3f *source)
{
    vectorTarget = source;
    _mm_store_ps(&x, source->simd);
}

// FUNCTION: 0x00565A50
inline __declspec(noinline) void GraphicsStructures::ExportValue::Init(Quaternion *source)
{
    rotationTarget = source;
    x = source->x;
    y = source->y;
    z = source->z;
    w = source->w;
}

// FUNCTION: 0x00565A70
inline __declspec(noinline) void GraphicsStructures::ExportValue::Init(Math::PointUA4f *source)
{
    pointTarget = source;
    memcpy(&x, source, sizeof(*source));
}

// FUNCTION: 0x00565D60
bool GraphicsStructures::ExportValue::operator<(const ExportValue &other) const
{
    const wchar_t *leftName;
    const wchar_t *rightName;
    switch (other.valueType)
    {
    case 0:
        rightName = other.GetName<0>();
        break;
    case 1:
        rightName = other.GetName<1>();
        break;
    case 2:
        rightName = other.GetName<2>();
        break;
    case 3:
        rightName = other.GetName<3>();
        break;
    default:
        rightName = L"";
    }
    switch (valueType)
    {
    case 0:
        leftName = GetName<0>();
        break;
    case 1:
        leftName = GetName<1>();
        break;
    case 2:
        leftName = GetName<2>();
        break;
    case 3:
        leftName = GetName<3>();
        break;
    default:
        leftName = L"";
    }
    return wcscmp(leftName, rightName) < 0;
}

// FUNCTION: 0x00565E50
void GraphicsStructures::ExportValue::Init(Vector3f *source, const wchar_t *name)
{
    Init(source);
    unk18 = -1;
    unk1C = -1;
    this->name = name;
    _mm_store_ps(&x, source->simd);
}

// FUNCTION: 0x00565E90
void GraphicsStructures::ExportValue::Init(Quaternion *source, const wchar_t *name)
{
    Init(source);
    unk18 = -1;
    unk1C = -1;
    this->name = name;
    x = source->x;
    y = source->y;
    z = source->z;
    w = source->w;
}

// FUNCTION: 0x00565ED0
void GraphicsStructures::ExportValue::Init(Math::PointUA4f *source, const wchar_t *name)
{
    Init(source);
    unk18 = -1;
    unk1C = -1;
    this->name = name;
    memcpy(&x, source, sizeof(*source));
}
