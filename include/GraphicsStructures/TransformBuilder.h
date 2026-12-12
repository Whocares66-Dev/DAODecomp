#pragma once
#include "dao_vc8_intrin.h"
#include "Math/Matrix4x4f.h"
#include "Math/VectorUA4f.h"
#include "XMLParser3000/XMLNodeBuilder.h"
#include <wchar.h>
#include <xutility>
#include "ECBase/ECDynArray.h"
namespace GraphicsStructures
{
struct Vec4f
{
    float x, y, z, w;
    Vec4f() : x(0.0f), y(0.0f), z(0.0f), w(1.0f)
    {
    }
};
struct Vec3f
{
    float x, y, z;
    Vec3f() : x(0.0f), y(0.0f), z(0.0f)
    {
    }
};
class TransformBuilder : public XMLParser3000::XMLNodeBuilder
{
  public:
    TransformBuilder(bool a, bool b);
    virtual ~TransformBuilder();
    virtual void EndElement(const wchar_t *name);
    void ApplyToMatrix(Math::Matrix4x4f &matrix, Math::Vector4f &rotation, Math::Vector4f &translation,
                       Math::Vector4f &scale);
    __forceinline unsigned size()
    {
        return TransformBuilder_data.size();
    }
    void ParseFloatList();
    ECBase::ECDynArray<float> TransformBuilder_data;
    bool flagA, flagB;
    char pad_0022[0x4e];
    Vec4f rot;
    Vec3f vec;
    char pad_008c[0x14];
};
} // namespace GraphicsStructures
