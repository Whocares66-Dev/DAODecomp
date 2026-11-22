#include <xmmintrin.h>
#include <ResourceHandle.h>
#include <stdlib.h>

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Renderer { class ObjectNodeLightReference; }

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    T* target;
    int weak;
    __forceinline bool IsValid() const { return target != 0; }
    __declspec(noinline) T* Get() { return target; }
    void MakeWeak();
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace Renderer {
class LightSlot {
public:
    Multithreading::SynchSafePointer<ObjectNodeLightReference> light;
    int fadeState;
    float fadeSeconds;
    bool chosen;
    float Weight();
};
}

struct ECString { int pad[7]; };
extern ECString g_defaultBlackCubemapName;
extern char g_gameRenderingEnabled;

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    Multithreading::SynchSafePointer<int> Load(const ECString*, int, unsigned char);
};
}

namespace Math {
class Matrix4x4f {
public:
    static void* GetZero();
};
}

static __forceinline void CopyMatrixRows(void* dst, const void* src) {
    __m128* d = (__m128*)dst;
    const __m128* s = (const __m128*)src;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

#include <GraphicsStructures/ObjectNodePointLight.h>

namespace GraphicsStructures {
class ObjectNodeLightProbe : public ObjectNodeLight {
public:
    void* GetEnvMapHandle();
    float* GetIrradianceRed();
    float* GetIrradianceGreen();
    float* GetIrradianceBlue();
};
}

namespace Renderer {
class ObjectNodeLightReference {
public:
    int pad[6];
    GraphicsStructures::ObjectNodeLight* node;
};
}
extern int g_materialApplyGeneration;
extern Renderer::LightSlot* DAT_00C1EF24;

namespace Renderer {
struct LightGroup {
    int unk0;
    LightSlot** first;
    LightSlot** last;
    LightSlot** end;
    unsigned size() const { return first ? last - first : 0; }
    LightSlot*& operator[](unsigned i) {
        if (size() > i) {
            if (!(i < size()))
                _invalid_parameter_noinfo();
            return first[i];
        } else {
            return DAT_00C1EF24;
        }
    }
};

class LightState {
public:
    LightGroup dynamicGroup, staticGroup, probeGroup, ambientGroup;
    Math::Vector4f lightParams[13];
    GraphicsStructures::ObjectNodeLightProbe* currentProbe;
    ResourceHandle envMapHandle;
    int pad11c[5];
    __m128 irradianceRed[4], irradianceGreen[4], irradianceBlue[4];
    char flag1f0, flag1f1;
    char pad1f2[2];
    unsigned staticRegisters, dynamicRegisters;
    int filledGeneration;
    void Fill(void* ambient);
};
}

static __forceinline void SetVector(Math::Vector4f& v, float x, float y, float z, float w) {
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
}

static __forceinline void AddVector(Math::Vector4f& v, float x, float y) {
    v.x += x;
    v.y = y + v.y;
}

static __forceinline Math::Vector4f* LightRegister(Math::Vector4f* const& base, int index) { return base + index; }

// FUNCTION: 0x0046B260
void Renderer::LightState::Fill(void* ambient) {
    static const int s_dynamicPositionRegisters[] = {9, 10, 0};
    static const int s_dynamicColourRegisters[] = {11, 12, 0};
    static const int s_staticPositionRegisters[] = {0, 5, 7};
    static const int s_staticColourRegisters[] = {1, 6, 8};

    filledGeneration = g_materialApplyGeneration;
    SetVector(lightParams[4], 0.0, 0.0, 0.0, 1.0);
    float* ambientColour = (float*)ambient;
    lightParams[4].x = ambientColour[0] + 0.0f;
    lightParams[4].y = ambientColour[1] + 0.0f;
    lightParams[4].z = ambientColour[2] + 0.0f;

    unsigned ambientCount = ambientGroup.size();
    if (ambientCount) {
        for (unsigned i = 0; i < ambientCount; ++i) {
            LightSlot* const& slot = ambientGroup[i];
            if (slot->light.target) {
                GraphicsStructures::ObjectNodeLight* light = slot->light.Get()->node;
                __declspec(align(16)) GraphicsStructures::ColorVec color = {0, 0, 0, 0};
                light->Color(&color);
                AddVector(lightParams[4], color.g, color.r);
                lightParams[4].z += color.b;
            }
        }
    }

    flag1f0 = 1;
    GraphicsStructures::ObjectNodePointLight* light;
    unsigned index;
    unsigned dynamicCount;
    if (!dynamicGroup.first) dynamicCount = 0;
    else dynamicCount = dynamicGroup.last - dynamicGroup.first;
    __declspec(align(16)) struct { float x, y, z, w; } pos;
    pos.x = 0.0;
    pos.y = 0.0;
    pos.z = 0.0;

    Math::Vector4f* const& colourBase = lightParams;
    for (index = 0; index < dynamicCount; ++index) {
        LightSlot* slot = dynamicGroup[index];
        if (slot->light.target) {
            light = (GraphicsStructures::ObjectNodePointLight*)dynamicGroup[index]->light.Get()->node;
            Math::Vector4f* positionParam = LightRegister(lightParams, s_dynamicPositionRegisters[index]);
            Math::Vector4f* colourParam = LightRegister(colourBase, s_dynamicColourRegisters[index]);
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

    for (unsigned count = dynamicCount; count < dynamicRegisters; ++count) {
        Math::Vector4f* positionParam = LightRegister(lightParams, s_dynamicPositionRegisters[count]);
        Math::Vector4f* colourParam = LightRegister(lightParams, s_dynamicColourRegisters[count]);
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
    if (!staticGroup.first) staticCount = 0;
    else staticCount = staticGroup.last - staticGroup.first;
    for (index = 0; index < staticCount; ++index) {
        LightSlot* slot = staticGroup[index];
        if (slot->light.target) {
            light = (GraphicsStructures::ObjectNodePointLight*)slot->light.Get()->node;
            Math::Vector4f* positionParam = LightRegister(lightParams, s_staticPositionRegisters[index]);
            Math::Vector4f* colourParam = LightRegister(lightParams, s_staticColourRegisters[index]);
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

    for (unsigned count = staticCount; count < staticRegisters; ++count) {
        Math::Vector4f* positionParam = LightRegister(lightParams, s_staticPositionRegisters[count]);
        Math::Vector4f* colourParam = LightRegister(lightParams, s_staticColourRegisters[count]);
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
    if (!probeGroup.first) probeCount = 0;
    else probeCount = probeGroup.last - probeGroup.first;
    if (probeCount) {
        if (probeGroup[0]->light.IsValid()) {
            GraphicsStructures::ObjectNodeLightProbe* probe = (GraphicsStructures::ObjectNodeLightProbe*)probeGroup[0]->light.Get()->node;
            if (probe == currentProbe && g_gameRenderingEnabled)
                return;
            ResourceHandle* probeHandle = (ResourceHandle*)probe->GetEnvMapHandle();
            envMapHandle = *probeHandle;
            ((Multithreading::SynchSafePointer<int>*)&envMapHandle)->MakeWeak();
            CopyMatrixRows(irradianceRed, probe->GetIrradianceRed());
            CopyMatrixRows(irradianceGreen, probe->GetIrradianceGreen());
            CopyMatrixRows(irradianceBlue, probe->GetIrradianceBlue());
            currentProbe = probe;
            return;
        }
    }

    if (currentProbe) {
        envMapHandle = *(ResourceHandle*)&TexManager::TextureManager::Get()->Load(&g_defaultBlackCubemapName, 1, 0);
        CopyMatrixRows(irradianceBlue, Math::Matrix4x4f::GetZero());
        CopyMatrixRows(irradianceGreen, irradianceBlue);
        CopyMatrixRows(irradianceRed, irradianceGreen);
        currentProbe = 0;
    }
}
