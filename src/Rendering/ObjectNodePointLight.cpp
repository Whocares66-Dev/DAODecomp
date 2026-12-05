// The original translation unit of the object 0x0053C850..0x0053C8E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeLight.h"
#include "CRoom.h"

#include "GraphicsStructures/ObjectNodePointLight.h"
#include <string.h>

// ILight's light name: the node's own name (this is the ILight at +0x180).
// FUNCTION: 0x0053C850
void *GraphicsStructures::ObjectNodeLight::GetLightName()
{
    return ObjectNode::GetName();
}

// From
// src/Rendering/0x0053C860_GraphicsStructures_ObjectNodeLight_GetExportValue.cpp
// FUNCTION: 0x0053C860
void *GraphicsStructures::ObjectNodeLight::GetExportValue(int id, unsigned char *type)
{
    return GraphicsStructures::ObjectNode::GetExportValue(id, type);
}

// From
// src/Rendering/0x0053CC50_GraphicsStructures_ObjectNodeLight_ObjectNodeLight.cpp

template <class T> __forceinline T *RangeEnd(ECBase::ECDynArray<T> &v)
{
    return v.size() != 0 ? &*(v.end() - 1) + 1 : 0;
}

// From
// src/Rendering/0x0053C870_GraphicsStructures_ObjectNodePointLight_Reach.cpp
// FUNCTION: 0x0053C870
float GraphicsStructures::ObjectNodePointLight::Reach()
{
    return radius;
}

// From
// src/Rendering/0x0053C880_GraphicsStructures_ObjectNodePointLight_SetIntensity.cpp
// FUNCTION: 0x0053C880
void GraphicsStructures::ObjectNodePointLight::SetIntensity(float intensity)
{
    this->intensity = intensity;
}

// From
// src/Rendering/0x0053C890_GraphicsStructures_ObjectNodePointLight_GetExportValue.cpp
// FUNCTION: 0x0053C890
void *GraphicsStructures::ObjectNodePointLight::GetExportValue(int tag, unsigned char *outOwnerValue)
{
    void *result;
    if (tag == 0x18)
    {
        result = &this->color;
    }
    else if (tag == 0x19)
    {
        result = &this->radius;
    }
    else
    {
        result = ObjectNodeLight::GetExportValue(tag, outOwnerValue);
    }
    if (outOwnerValue != 0)
    {
        *outOwnerValue = 0;
    }
    return result;
}

// From
// src/Rendering/0x0053C8D0_GraphicsStructures_ObjectNodePointLight_IsStatic.cpp
// FUNCTION: 0x0053C8D0
bool GraphicsStructures::ObjectNodePointLight::IsStatic() const
{
    return ((ObjectNodePointLightBlueprint *)blueprint)->isStatic;
}

// This body matches Math_Funcs.cpp. Seeing it in this TU lets VC8 reload center
// after GetPosition while keeping the square root call out of line.
static __forceinline float RsqrtEstimate(float x)
{
    float r;
    _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&x)));
    return r;
}

inline __declspec(noinline) float __cdecl Math::FastSqrtNoRefine(float x)
{
    float zero = 0.0f;
    float result = (x <= zero) ? 0.0f : x * RsqrtEstimate(x);
    return result;
}
