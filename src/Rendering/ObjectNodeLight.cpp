// The original translation unit of the object 0x0053CC50..0x0053D4E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeLight.h"
#include "CRoom.h"
#include "GraphicsStructures/ObjectNodePointLight.h"
#include <string.h>
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include "GraphicsStructures/ObjectNodeAmbientLight.h"

namespace Math
{
float __cdecl FastSqrt(float x);

}

static __forceinline double AbsSum2(float a, float b)
{
    return (float)fabs(a) + (float)fabs(b);
}

// From
// src/Rendering/0x0053CC50_GraphicsStructures_ObjectNodeLight_ObjectNodeLight.cpp

namespace GraphicsStructures
{
// FUNCTION: 0x0053CC50
ObjectNodeLight::~ObjectNodeLight()
{
}

// ILight's GetPosition: this is the ILight at +0x180, so the world matrix (+0x60)
// is 0x120 back from it.
// FUNCTION: 0x0053CC90
void ObjectNodeLight::GetPosition(float *out)
{
    worldMatrix.GetTranslationDivW(out);
}

} // namespace GraphicsStructures

// From
// src/Rendering/0x0053CCA0_GraphicsStructures_ObjectNodePointLight_ObjectNodePointLight.cpp
// FUNCTION: 0x0053CCA0
GraphicsStructures::ObjectNodePointLight::ObjectNodePointLight(Object *a, ObjectNodeBlueprint *b)
    : ObjectNodeLight(a, b), radius(0.0f), intensity(1.0f), flickerMultiplier(1.0f), brightness(0.0f)
{
}

// From
// src/Rendering/0x0053CD60_GraphicsStructures_ObjectNodePointLight_ObjectNodePointLight.cpp
// FUNCTION: 0x0053CD60
GraphicsStructures::ObjectNodePointLight::~ObjectNodePointLight()
{
}

// From src/Rendering/0x0053CD90_GraphicsStructures_ObjectNodeLight_Color.cpp
// FUNCTION: 0x0053CD90
void GraphicsStructures::ObjectNodePointLight::Color(float *out)
{
    if (useVariationTint == 0)
    {
        *(int *)&out[0] = *(const int *)&color.v[0];
        *(int *)&out[1] = *(const int *)&color.v[1];
        *(int *)&out[2] = *(const int *)&color.v[2];
        *(int *)&out[3] = *(const int *)&color.v[3];
        return;
    }
    float *t = &owner->variationTint.x;
    out[0] = color.v[0] * t[0];
    out[1] = color.v[1] * t[1];
    out[2] = color.v[2] * t[2];
    out[3] = color.v[3] * t[3];
}

// From
// src/Rendering/0x0053CE10_GraphicsStructures_ObjectNodePointLight_SetColor.cpp
// FUNCTION: 0x0053CE10
void GraphicsStructures::ObjectNodePointLight::SetColor(const float *colour)
{
    if (owner->FindExportValueByTarget(color.v) == 0)
    {
        memcpy(color.v, colour, sizeof(color.v));
    }
    RefreshBrightness();
}

// From
// src/Rendering/0x0053CE60_GraphicsStructures_ObjectNodePointLight_RefreshBrightness.cpp
// FUNCTION: 0x0053CE60
void GraphicsStructures::ObjectNodePointLight::RefreshBrightness()
{
    float c[4];
    c[0] = 0.0f;
    c[1] = 0.0f;
    c[2] = 0.0f;
    Color(c);
    brightness = (float)((fabs(c[2]) + (fabs(c[0]) + fabs(c[1]))) / 3.0);
}

// From
// src/Rendering/0x0053CEC0_GraphicsStructures_ObjectNodeLightProbe_ObjectNodeLightProbe.cpp
// FUNCTION: 0x0053CEC0
GraphicsStructures::ObjectNodeLightProbe::ObjectNodeLightProbe(Object *owner, ObjectNodeBlueprint *blueprint)
    : GraphicsStructures::ObjectNodeLight(owner, blueprint)
{
}

// From
// src/Rendering/0x0053CF40_GraphicsStructures_ObjectNodeLightProbe_ObjectNodeLightProbe.cpp
// FUNCTION: 0x0053CF40
GraphicsStructures::ObjectNodeLightProbe::~ObjectNodeLightProbe()
{
}

// From
// src/Rendering/0x0053CF70_GraphicsStructures_ObjectNodeAmbientLight_ObjectNodeAmbientLight.cpp
// FUNCTION: 0x0053CF70
GraphicsStructures::ObjectNodeAmbientLight::ObjectNodeAmbientLight(Object *owner, ObjectNodeBlueprint *blueprint)
    : GraphicsStructures::ObjectNodeLight(owner, blueprint)
{
}

// From
// src/Rendering/0x0053D010_GraphicsStructures_ObjectNodeAmbientLight_ObjectNodeAmbientLight.cpp
// FUNCTION: 0x0053D010
GraphicsStructures::ObjectNodeAmbientLight::~ObjectNodeAmbientLight()
{
}

// From
// src/Rendering/0x0053D040_GraphicsStructures_ObjectNodeAmbientLight_Score.cpp
// FUNCTION: 0x0053D040
void GraphicsStructures::ObjectNodeAmbientLight::Score(const Math::Vector4f *position, float size, int room,
                                                       int otherRoom)
{
    struct
    {
        float x, y, z, w;
    } c;
    c.x = 0.0f;
    c.y = 0.0f;
    c.z = 0.0f;
    // ObjectNodeAmbientLight::Color is ICF-folded with ObjectNodePointLight::Color (0x0053CD90).
    reinterpret_cast<GraphicsStructures::ObjectNodePointLight *>(this)->Color(&c.x);
    this->score = (AbsSum2(c.x, c.y) + (float)fabs(c.z)) / 3.0;
}

// From
// src/Rendering/0x0053D0E0_GraphicsStructures_ObjectNodePointLight_SetRadius.cpp
// FUNCTION: 0x0053D0E0
void GraphicsStructures::ObjectNodePointLight::SetRadius(float radius)
{
    GraphicsStructures::ExportValue *ev = this->owner->FindExportValueByTarget(&this->radius);
    if (ev != 0)
    {
        *ev->target = radius;
        return;
    }
    this->radius = radius;
}

template <class T> __forceinline T *RangeEnd(ECBase::ECDynArray<T> &v)
{
    return v.size() != 0 ? &*(v.end() - 1) + 1 : 0;
}

// From src/Rendering/0x0053D150_GraphicsStructures_ObjectNodeLight_SetRoom.cpp
// FUNCTION: 0x0053D150
void GraphicsStructures::ObjectNodeLight::SetRoom(void *roomArg)
{
    CRoom *r = (CRoom *)roomArg;
    int id = -1;
    if (r)
        id = r->roomId;
    roomId = id;
    room = r;
    ECBase::ECDynArray<ObjectNode *> &nodes = children;
    for (ObjectNode **it = nodes.Begin(); it != RangeEnd(nodes); ++it)
        (*it)->SetRoom(r);
}

namespace GraphicsStructures
{
// FUNCTION: 0x0053D210
bool ObjectNodeLight::PassesRoomTest(int roomId)
{
    CRoom *currentRoom;
    if (roomId != -1)
    {
        currentRoom = room;
        if (currentRoom != 0)
        {
            if (roomId == this->roomId)
                return true;
            ECBase::ECDynArray<int> &list = currentRoom->lightVisList;
            unsigned int count = list.Count();
            if (count == 0)
                return false;
            if (count == 1)
            {
                if (*(int *)list.At(0) == -1)
                    return true;
            }
            return list.VectorContains(roomId) ? true : false;
        }
    }
    return true;
}

} // namespace GraphicsStructures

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

// From
// src/Rendering/0x0053D280_GraphicsStructures_ObjectNodePointLight_Score.cpp
// FUNCTION: 0x0053D280
void GraphicsStructures::ObjectNodePointLight::Score(const Math::Vector4f *center, float size, int room, int otherRoom)
{
    Math::Vector4f position;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    GetPosition(&position.x);

    float reach = radius + size;
    Math::Vector4f delta;
    delta.v = _mm_sub_ps(position.v, center->v);
    float distance = (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
    float reachSquared = reach * reach;
    if (distance > reachSquared)
    {
        score = 0.0f;
        return;
    }
    if (!PassesRoomTest(room) && (otherRoom == -1 || !PassesRoomTest(otherRoom)))
    {
        score = 0.0f;
        return;
    }

    distance = Math::FastSqrtNoRefine(distance);
    if (version == 0)
    {
        score = (float)fabs((double)intensity) * (float)(reach - distance);
        return;
    }
    if (version == 1)
    {
        score = (float)((reach - distance) * Math::ReciprocalNR(reach)) * ((float)fabs((double)intensity) * brightness);
    }
}

// From
// src/Rendering/0x0053D3E0_GraphicsStructures_ObjectNodeLightProbe_Score.cpp
// FUNCTION: 0x0053D3E0
void GraphicsStructures::ObjectNodeLightProbe::Score(const Math::Vector4f *center, float unused, int roomA, int roomB)
{
    if (!PassesRoomTest(roomA))
    {
        if (roomB == -1 || !PassesRoomTest(roomB))
        {
            score = 0.0f;
            return;
        }
    }
    Math::Vector4f d;
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    GetPosition(&v.x);
    _mm_store_ps(&d.x, _mm_sub_ps(_mm_load_ps(&v.x), _mm_load_ps(&center->x)));
    float s = Math::FastSqrt((d.x * d.x + d.y * d.y) + d.z * d.z);
    if (s == 0.0f)
    {
        s = 9.999999747378752e-06f;
    }
    float r;
    __m128 t = _mm_load_ss(&s);
    _mm_store_ss(&r, _mm_rcp_ss(t));
    r = (float)((2.0 - r * s) * r);
    score = r;
}

// the exe folds this trivial body with Stub::ReturnTwo (0x004CCAE0)
int GraphicsStructures::ObjectNodeAmbientLight::vf10()
{
    return 2;
}

// the exe folds this trivial body with Stub::ReturnThree (0x004CE240)
int GraphicsStructures::ObjectNodeLightProbe::vf10()
{
    return 3;
}

// the exe folds this trivial body with Stub::ReturnOne (0x0079B310)
int GraphicsStructures::ObjectNodePointLight::vf10()
{
    return 1;
}
