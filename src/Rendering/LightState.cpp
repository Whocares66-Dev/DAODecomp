#include "Math/Float4.h"
#include "Renderer/LightState.h"
#include "GraphicsStructures/ExportValue.h"
#include <stdlib.h>
#include <math.h>
#include "Physics/ISimulatableNode.h"
#include "FacialAnimation/IFaceAnimatableNode.h"
namespace Graphics
{
class IAnimatableNode
{
  public:
    virtual ~IAnimatableNode();
    virtual int *GetModelSpaceMatrix() = 0;
    virtual void GetWorldTranslation(float *) = 0;
    virtual void GetWorldRotation(float *) = 0;
    virtual void UpdateAndGetWorldTranslation(float *) = 0;
    virtual void UpdateAndGetWorldRotation(float *) = 0;
    virtual void EnsureTransformsUpdated() = 0;
    virtual int *GetVertexStreamMask() = 0;
    virtual int *GetLocalTranslation() = 0;
    virtual void GetBindMatrices(float *, float *) = 0;
    virtual void *GetName() = 0;
    virtual void vf2C();
    virtual void vf30();
};
class IMemoryFootprint
{
  public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int *, int *) = 0;
};
class Graphics
{
  public:
    int pad[15];
    float unk3C;
};
} // namespace Graphics
extern Graphics::Graphics *g_graphics;
struct ECString;
extern ECString g_defaultBlackCubemapName;
extern char g_gameRenderingEnabled;
extern int g_materialApplyGeneration;
namespace TexManager
{
class TextureManager
{
  public:
    static TextureManager *Get();
    Multithreading::SynchSafePointer< ::Graphics::Texture> Load(const ECString *, int, unsigned char);
};
} // namespace TexManager
namespace
{
struct PositionRef
{
    const Math::Vector4f &point;
    __forceinline PositionRef(const Math::Vector4f &v) : point(v)
    {
    }
    __forceinline PositionRef(const PositionRef &v) : point(v.point)
    {
    }
};
} // namespace
namespace GraphicsStructures
{
class Object
{
  public:
    ExportValue *FindExportValueByTarget(float *);
};
class ObjectNodePointLightBlueprint
{
  public:
    char pad[0x15c];
    bool isStatic;
};
struct ColorVec
{
    float g, r, b, w;
};
struct Color4
{
    float v[4];
    Color4()
    {
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 0.0f;
    }
};
class ObjectNode : public Graphics::IAnimatableNode,
                   public Physics::ISimulatableNode,
                   public FacialAnimation::IFaceAnimatableNode,
                   public Graphics::IMemoryFootprint
{
  public:
    virtual ~ObjectNode();
    virtual int *GetModelSpaceMatrix();
    virtual void GetWorldTranslation(float *pos4);
    virtual void GetWorldRotation(float *quat4);
    virtual void UpdateAndGetWorldTranslation(float *pos4);
    virtual void UpdateAndGetWorldRotation(float *quat4);
    virtual void EnsureTransformsUpdated();
    virtual int *GetVertexStreamMask();
    virtual int *GetLocalTranslation();
    virtual void GetBindMatrices(float *bind16, float *inverseBind16);
    virtual void *GetName();
    virtual void GetWorldMatrix(void *outMatrix);
    virtual int GetPhysicsActor();
    virtual void *GetOwnerSimulatable();
    virtual void ClearPhysicsActor();
    virtual void MarkPhysicsMoved();
    virtual void SetFaceFXTransform(const float *rotation4, const float *translation4, int unused);
    virtual FacialAnimation::IFaceAnimatableNode::Vector4Array *GetOrCreateVector4ArrayParameter(
        const ECBase::ECString &name);
    virtual int SetVector4ArrayParameter(void *thisAt8, const wchar_t *name, void *values);
    virtual void GetMemoryFootprint(int *a, int *b);
    virtual void GetKind();
    virtual void *GetExportValue(int id, unsigned char *found);
    virtual void SetRoom();
    virtual void vf40();
    virtual void UpdateWorldTransform();
    virtual void UpdateBindPose();
    virtual void ApplyMorph();
    virtual void BakeWorldPlacement();
    virtual void CreatePhysicsActors(void *physicsScene);
    virtual void AttachPhysicsActors(void *physicsScene);
    virtual void DetachPhysicsActors(void *arg);
    virtual void IsWorldPlacementBaked();
    virtual void AttachToObject();
    virtual void ClearAttachDependency();
    virtual void DeleteAttachDependency();
    virtual void CollectResourceFootprint(void *visitor);
    virtual void GetWorldTranslationXYZ(float *xyz);
    virtual void CopyLocalTransformFrom(const void *other);
    virtual void GetSimulatableNode();
    virtual void SetOwner(void *owner);
    char pad0[0x154 - 0x10];
    Object *object154;
    char pad158[0x174 - 0x158];
    ObjectNodePointLightBlueprint *blueprint;
    char pad178[0x180 - 0x178];
};
class ILight
{
  public:
    virtual ~ILight();
    virtual void MarkPriority();
    virtual void GetPosition(float *);
    virtual void *GetName();
    virtual void vf10();
    virtual void Get();
};
class ObjectNodeLight : public ObjectNode, public ILight
{
  public:
    ObjectNodeLight(void *, void *);
    virtual ~ObjectNodeLight();
    virtual void Score(PositionRef, float, int, int);
    virtual void RefreshBrightness();
    virtual void GetKind();
    virtual void *GetExportValue(int, unsigned char *);
    virtual void SetRoom();
    virtual void GetMemoryFootprint(int *, int *);
    virtual void MarkPriority();
    virtual void GetPosition(float *);
    virtual void *GetName();
    virtual void vf10();
    virtual void Get();
    void Color(ColorVec *);
    bool PassesRoomTest(int);
    float score;
    void *room;
    int affectDomain;
    int mmhId;
    bool priority;
    bool canBeOccluded;
    char useVariationTint;
    unsigned char version;
};
class ObjectNodePointLight : public ObjectNodeLight
{
  public:
    ObjectNodePointLight(void *, void *);
    virtual ~ObjectNodePointLight();
    virtual void *GetExportValue(int, unsigned char *);
    virtual void Score(PositionRef, float, int, int);
    virtual void RefreshBrightness();
    virtual void GetMemoryFootprint(int *, int *);
    virtual void vf10();
    float Reach();
    void SetIntensity(float);
    bool IsStatic() const;
    void SetColor(const float *);
    void SetRadius(float);
    char pad198[8];
    Color4 color;
    float radius;
    float intensity;
    float brightness;
    float flickerMultiplier;
};
} // namespace GraphicsStructures

namespace GraphicsStructures
{
class ObjectNodeLightProbe : public ObjectNodeLight
{
  public:
    void *GetEnvMapHandle();
    float *GetIrradianceRed();
    float *GetIrradianceGreen();
    float *GetIrradianceBlue();
};
} // namespace GraphicsStructures
namespace Renderer
{
class ObjectNodeLightReference
{
  public:
    int pad[6];
    GraphicsStructures::ObjectNodeLight *node;
};
class LightSlot
{
  public:
    Multithreading::SynchSafePointer<ObjectNodeLightReference> light;
    int fadeState;
    float fadeSeconds;
    bool chosen;
    float Weight();
};
} // namespace Renderer
static __forceinline void CopyMatrixRows(void *dst, const void *src)
{
    __m128 *d = (__m128 *)dst;
    const __m128 *s = (const __m128 *)src;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}
static __forceinline void CopyIrradianceBlock(__m128 *d, const __m128 *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}
static __forceinline void SetVector(Math::Vector4f &v, float x, float y, float z, float w)
{
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
}
static __forceinline void AddVector(Math::Vector4f &v, float x, float y)
{
    v.x += x;
    v.y = y + v.y;
}
static __forceinline Math::Vector4f *LightRegister(Math::Vector4f *const &base, int index)
{
    return base + index;
}
// resize(unsigned int) 0x0046C420 is a function of its own in the exe (it
// passes a default Float4 to resize(n, T) 0x0046C2F0).
namespace std
{
template <> void vector<Math::Float4>::resize(unsigned int);
}
extern std::vector<Math::Float4> g_lightStateVec4Array13, g_lightStateVec4Array14;
class OwnerGuard
{
  public:
    Renderer::LightState *owner;
    __forceinline OwnerGuard(Renderer::LightState *p) : owner(p)
    {
        p->LightState::LightState();
        static_cast<Renderer::LightStateOwner *>(p)->lightsStamp = 0;
        static_cast<Renderer::LightStateOwner *>(p)->layoutStamp = 0;
        static_cast<Renderer::LightStateOwner *>(p)->frameStamp = 0;
        static_cast<Renderer::LightStateOwner *>(p)->useOwnerBounds = false;
    }
    __forceinline ~OwnerGuard()
    {
        owner = 0;
    }
};

#include <stddef.h>
namespace
{
typedef Renderer::LightStateOwner StdLayoutClass0;
typedef char StdOffset0_dynamicGroup[offsetof(StdLayoutClass0, dynamicGroup) == 0x0 ? 1 : -1];
typedef char StdOffset0_staticGroup[offsetof(StdLayoutClass0, staticGroup) == 0x10 ? 1 : -1];
typedef char StdOffset0_probeGroup[offsetof(StdLayoutClass0, probeGroup) == 0x20 ? 1 : -1];
typedef char StdOffset0_ambientGroup[offsetof(StdLayoutClass0, ambientGroup) == 0x30 ? 1 : -1];
typedef char StdOffset0_lightParams[offsetof(StdLayoutClass0, lightParams) == 0x40 ? 1 : -1];
typedef char StdOffset0_filledGeneration[offsetof(StdLayoutClass0, filledGeneration) == 0x1FC ? 1 : -1];
typedef char StdOffset0_sunShare[offsetof(StdLayoutClass0, sunShare) == 0x200 ? 1 : -1];
typedef char StdOffset0_unk204[offsetof(StdLayoutClass0, unk204) == 0x204 ? 1 : -1];
typedef char StdOffset0_unk208[offsetof(StdLayoutClass0, unk208) == 0x208 ? 1 : -1];
typedef char StdOffset0_pad20c[offsetof(StdLayoutClass0, pad20c) == 0x20C ? 1 : -1];
typedef char StdOffset0_lightsStamp[offsetof(StdLayoutClass0, lightsStamp) == 0x210 ? 1 : -1];
typedef char StdOffset0_layoutStamp[offsetof(StdLayoutClass0, layoutStamp) == 0x214 ? 1 : -1];
typedef char StdOffset0_frameStamp[offsetof(StdLayoutClass0, frameStamp) == 0x218 ? 1 : -1];
typedef char StdOffset0_useOwnerBounds[offsetof(StdLayoutClass0, useOwnerBounds) == 0x21C ? 1 : -1];
} // namespace

// From src/Rendering/0x0046A4E0_Renderer_LightState_Reset.cpp
// FUNCTION: 0x0046A4E0
void Renderer::LightState::Reset(int value)
{
    unk208 = value;
    _ReadWriteBarrier();
    dynamicRegisters = 2;
    staticRegisters = 3;
    switch (value)
    {
    case 1:
        memset(lightParams, 0, 0xd0);
        break;
    default:
        memset(lightParams, 0, 0xd0);
        break;
    }
}

// From src/Rendering/0x0046A520_Renderer_LightState_EaseSun.cpp
// FUNCTION: 0x0046A520
void Renderer::LightState::EaseSun(float target, char snap)
{
    if (target == sunShare)
    {
        return;
    }
    if (snap == 0)
    {
        float diff = target - sunShare;
        float step = g_graphics->unk3C * s_fadeRate;
        float m = ((float)fabs(diff) < step) ? (float)fabs(diff) : step;
        float sign;
        if (diff < 0.0f)
        {
            sign = -1.0f;
        }
        else
        {
            sign = 1.0f;
        }
        float delta = sign * m;
        sunShare = sunShare + delta;
    }
    else
    {
        sunShare = target;
    }
}

// From src/Rendering/0x0046B040_Renderer_LightState_LightState.cpp
// FUNCTION: 0x0046B040
Renderer::LightState::~LightState()
{
    unk204 = 0.0f;
}

// From src/Rendering/0x0046B1E0_Renderer_LightState_SetDefaultProbeCube.cpp
// FUNCTION: 0x0046B1E0
void Renderer::LightState::SetDefaultProbeCube()
{
    envMapHandle = TexManager::TextureManager::Get()->Load(&g_defaultBlackCubemapName, 0, 0);
    currentProbe = 0;
}

// From src/Rendering/0x0046B260_Renderer_LightState_Fill.cpp
// FUNCTION: 0x0046B260
void Renderer::LightState::Fill(void *ambient)
{
    static const int s_dynamicPositionRegisters[] = {9, 10, 0};
    static const int s_dynamicColourRegisters[] = {11, 12, 0};
    static const int s_staticPositionRegisters[] = {0, 5, 7};
    static const int s_staticColourRegisters[] = {1, 6, 8};

    filledGeneration = g_materialApplyGeneration;
    SetVector(lightParams[4], 0.0, 0.0, 0.0, 1.0);
    float *ambientColour = (float *)ambient;
    lightParams[4].x = ambientColour[0] + 0.0f;
    lightParams[4].y = ambientColour[1] + 0.0f;
    lightParams[4].z = ambientColour[2] + 0.0f;

    unsigned ambientCount = ambientGroup.size();
    if (ambientCount)
    {
        for (unsigned i = 0; i < ambientCount; ++i)
        {
            LightSlot *const &slot = ambientGroup[i];
            if (slot->light.target)
            {
                GraphicsStructures::ObjectNodeLight *light = slot->light.Get()->node;
                __declspec(align(16)) GraphicsStructures::ColorVec color = {0, 0, 0, 0};
                light->Color(&color);
                AddVector(lightParams[4], color.g, color.r);
                lightParams[4].z += color.b;
            }
        }
    }

    flag1f0 = 1;
    GraphicsStructures::ObjectNodePointLight *light;
    unsigned index;
    unsigned dynamicCount;
    dynamicCount = dynamicGroup.slots.size();
    __declspec(align(16)) struct
    {
        float x, y, z, w;
    } pos;
    pos.x = 0.0;
    pos.y = 0.0;
    pos.z = 0.0;

    Math::Vector4f *const &colourBase = lightParams;
    for (index = 0; index < dynamicCount; ++index)
    {
        LightSlot *slot = dynamicGroup[index];
        if (slot->light.target)
        {
            light = (GraphicsStructures::ObjectNodePointLight *)dynamicGroup[index]->light.Get()->node;
            Math::Vector4f *positionParam = LightRegister(lightParams, s_dynamicPositionRegisters[index]);
            Math::Vector4f *colourParam = LightRegister(colourBase, s_dynamicColourRegisters[index]);
            light->GetPosition(&pos.x);
            positionParam->x = pos.x;
            positionParam->y = pos.y;
            positionParam->z = pos.z;
            positionParam->w = light->Reach();
            float slotWeight = slot->Weight();
            float intensity = light->flickerMultiplier * light->intensity;
            float weight = intensity * slotWeight;
            __declspec(align(16)) GraphicsStructures::ColorVec color = {0, 0, 0, 0};
            light->Color(&color);
            colourParam->x = color.g * weight;
            colourParam->y = color.r * weight;
            colourParam->z = weight * color.b;
            colourParam->w = color.w;
        }
    }

    for (unsigned count = dynamicCount; count < dynamicRegisters; ++count)
    {
        Math::Vector4f *positionParam = LightRegister(lightParams, s_dynamicPositionRegisters[count]);
        Math::Vector4f *colourParam = LightRegister(lightParams, s_dynamicColourRegisters[count]);
        positionParam->x = 0.0;
        positionParam->y = 0.0;
        positionParam->z = 0.0;
        positionParam->w = 0.0;
        colourParam->x = 0.0;
        colourParam->y = 0.0;
        colourParam->z = 0.0;
        colourParam->w = 0.0;
    }

    unsigned staticCount;
    staticCount = staticGroup.slots.size();
    for (index = 0; index < staticCount; ++index)
    {
        LightSlot *slot = staticGroup[index];
        if (slot->light.target)
        {
            light = (GraphicsStructures::ObjectNodePointLight *)slot->light.Get()->node;
            Math::Vector4f *positionParam = LightRegister(lightParams, s_staticPositionRegisters[index]);
            Math::Vector4f *colourParam = LightRegister(lightParams, s_staticColourRegisters[index]);
            light->GetPosition(&pos.x);
            positionParam->x = pos.x;
            positionParam->y = pos.y;
            positionParam->z = pos.z;
            positionParam->w = light->Reach();
            float slotWeight = slot->Weight();
            float intensity = light->flickerMultiplier * light->intensity;
            float weight = intensity * slotWeight;
            __declspec(align(16)) GraphicsStructures::ColorVec color = {0, 0, 0, 0};
            light->Color(&color);
            colourParam->x = color.g * weight;
            colourParam->y = color.r * weight;
            colourParam->z = weight * color.b;
            colourParam->w = color.w;
        }
    }
    flag1f1 = 1;

    for (unsigned count = staticCount; count < staticRegisters; ++count)
    {
        Math::Vector4f *positionParam = LightRegister(lightParams, s_staticPositionRegisters[count]);
        Math::Vector4f *colourParam = LightRegister(lightParams, s_staticColourRegisters[count]);
        positionParam->x = 0.0;
        positionParam->y = 0.0;
        positionParam->z = 0.0;
        positionParam->w = 0.0;
        colourParam->x = 0.0;
        colourParam->y = 0.0;
        colourParam->z = 0.0;
        colourParam->w = 0.0;
    }

    unsigned probeCount;
    probeCount = probeGroup.slots.size();
    if (probeCount)
    {
        if (probeGroup[0]->light.IsValid())
        {
            GraphicsStructures::ObjectNodeLightProbe *probe =
                (GraphicsStructures::ObjectNodeLightProbe *)probeGroup[0]->light.Get()->node;
            if (probe == currentProbe && g_gameRenderingEnabled)
                return;
            Multithreading::SynchSafePointer< ::Graphics::Texture> *probeHandle =
                (Multithreading::SynchSafePointer< ::Graphics::Texture> *)probe->GetEnvMapHandle();
            envMapHandle = *probeHandle;
            envMapHandle.MakeWeak();
            CopyMatrixRows(irradianceRed, probe->GetIrradianceRed());
            CopyMatrixRows(irradianceGreen, probe->GetIrradianceGreen());
            CopyMatrixRows(irradianceBlue, probe->GetIrradianceBlue());
            currentProbe = probe;
            return;
        }
    }

    if (currentProbe)
    {
        envMapHandle = TexManager::TextureManager::Get()->Load(&g_defaultBlackCubemapName, 1, 0);
        CopyMatrixRows(irradianceBlue, Math::Matrix4x4f::GetZero());
        CopyMatrixRows(irradianceGreen, irradianceBlue);
        CopyMatrixRows(irradianceRed, irradianceGreen);
        currentProbe = 0;
    }
}

// From src/Rendering/0x0046B920_Renderer_LightState_LightState.cpp
// FUNCTION: 0x0046B920
Renderer::LightState::LightState()
{
    sunShare = 1.0f;
    flag1f0 = 0;
    flag1f1 = 0;
    filledGeneration = -1;
    int r = rand() / 0x7fff;
    unk204 = (float)r * 0.009999999776482582;
    void *p = irradianceRed;
    blocks.push_back(p);
    p = irradianceGreen;
    blocks.push_back(p);
    p = irradianceBlue;
    blocks.push_back(p);
    SetDefaultProbeCube();
    CopyMatrixRows(irradianceRed, Math::Matrix4x4f::GetZero());
    CopyMatrixRows(irradianceGreen, Math::Matrix4x4f::GetZero());
    CopyMatrixRows(irradianceBlue, Math::Matrix4x4f::GetZero());
    Reset(0);
}

// From src/Rendering/0x0046BAF0_Renderer_LightState_ProvideLightParams.cpp
// FUNCTION: 0x0046BAF0
void Renderer::LightState::ProvideLightParams(void *node, void **outData, unsigned int *outSize, void *ambient)
{
    if (g_materialApplyGeneration != filledGeneration)
    {
        Fill(ambient);
    }
    *outData = lightParams;
    *outSize = 0xd0;
}

// From src/Rendering/0x0046BB30_Renderer_LightState_ProvideLightProbeCube.cpp
// FUNCTION: 0x0046BB30
void Renderer::LightState::ProvideLightProbeCube(void **outData, unsigned int *outSize, void *ambient)
{
    if (g_materialApplyGeneration != filledGeneration)
    {
        Fill(ambient);
    }
    *outData = &envMapHandle;
    *outSize = 8;
}

// From src/Rendering/0x0046BB80_Renderer_LightState_SetSun.cpp
// FUNCTION: 0x0046BB80
void Renderer::LightState::SetSun(float *direction, float *colour)
{
    lightParams[2].x = direction[0];
    lightParams[2].y = direction[1];
    lightParams[2].z = direction[2];
    lightParams[2].w = direction[3];
    lightParams[3].x = colour[0];
    lightParams[3].y = colour[1];
    lightParams[3].z = colour[2];
    lightParams[3].w = colour[3];
}

// From
// src/Rendering/0x0046BC40_Renderer_LightState_ProvideLightProbeIrradiance.cpp
// FUNCTION: 0x0046BC40
void Renderer::LightState::ProvideLightProbeIrradiance(void *node, void **outData, unsigned int *outSize, void *ambient)
{
    static __m128 s_irradiance[12];
    if (g_materialApplyGeneration != filledGeneration)
    {
        Fill(ambient);
    }
    unsigned int count;
    void **p;
    if (blocks.RawFirst() == 0 || (count = blocks.RawLast() - blocks.RawFirst()) == 0)
    {
        p = &s_defaultIrradiancePtr;
    }
    else
    {
        if (!(count > 0))
        {
            _invalid_parameter_noinfo();
        }
        p = blocks.RawFirst();
    }
    CopyIrradianceBlock(s_irradiance, (const __m128 *)*p);

    p = &(blocks.size() > 1 ? blocks.RawFirst()[1] : s_defaultIrradiancePtr);
    CopyIrradianceBlock(s_irradiance + 4, (const __m128 *)*p);

    p = &(blocks.size() > 2 ? blocks.RawFirst()[2] : s_defaultIrradiancePtr);
    CopyIrradianceBlock(s_irradiance + 8, (const __m128 *)*p);

    *outData = s_irradiance;
    *outSize = 0xc0;
}

// From
// src/Rendering/0x0046BE70_Renderer_LightState_SetShaderControlBooleans.cpp
// FUNCTION: 0x0046BE70
void Renderer::LightState::SetShaderControlBooleans(ShaderControlBooleans *booleans, bool asFloat)
{
    bool value = !dynamicGroup.slots.empty() && dynamicGroup[0]->fadeState != 0;
    booleans->SetBoolean(0, asFloat, value);
    value = staticGroup.slots.size() > 1 && staticGroup[1]->fadeState != 0;
    booleans->SetBoolean(1, asFloat, value);
    value = staticGroup.slots.size() > 2 && staticGroup[2]->fadeState != 0;
    booleans->SetBoolean(2, asFloat, value);
    value = lightParams[3].w > 0.0f;
    booleans->SetBoolean(3, asFloat, value);
}

// From src/Rendering/0x0046C440_Renderer_LightState_LightState_Complete.cpp
// FUNCTION: 0x0046C440
void *Renderer::LightState::LightState_Complete()
{
    OwnerGuard guard(this);
    if (g_lightStateVec4Array13.size() != 13)
        g_lightStateVec4Array13.resize(13);
    if (g_lightStateVec4Array14.size() != 14)
        g_lightStateVec4Array14.resize(14);
    return this;
}
