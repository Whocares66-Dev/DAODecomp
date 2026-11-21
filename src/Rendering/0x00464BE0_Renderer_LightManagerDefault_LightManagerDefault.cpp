namespace Math {
struct Vector4f {
    float x, y, z; volatile float w;
};
}

struct Vec3f {
    float x, y, z;
};

namespace Vector3 {
namespace UnitZ {
extern unsigned s_guard;
extern Vec3f s_vector;
}
}

namespace Renderer {
class LightList {
public:
    int unk0[6];
    static bool ScoreGreater(const void*, const void*);
    void SetLimits(int, bool (*)(const void*, const void*));
    LightList();
    ~LightList();
};
}

#include "Graphics/ISceneSubManager.h"

namespace Renderer {
class LightManagerDefault : public Graphics::ISceneSubManager {
public:
    LightManagerDefault(void* scene);
    virtual ~LightManagerDefault();
    virtual void PrepareFrame();
    virtual void BeginUpdate(void* unused1, void* unused2);
    virtual void OnObjectAdded(void* object);
    virtual void OnObjectRemoved(void* object);
    void ApplyQuality();
    LightList levelDynamic;
    LightList levelStatic;
    LightList probes;
    LightList ambient;
    LightList figureStatic;
    LightList figureDynamic;
    float unk9C;
    float unkA0;
    float unkA4;
    float unkA8;
    float unkAC;
    float unkB0;
    float unkB4;
    float unkB8;
    float unkBC;
    Math::Vector4f shadowDirection;
    volatile int lightsStamp;
    volatile int layoutStamp;
    volatile int frameStamp;
    float unkDC;
    volatile float unkE0;
    float unkE4;
    float unkE8;
    int unkEC;
    Math::Vector4f sunDirection;
    Math::Vector4f sunColorLevel;
    Math::Vector4f sunColorFigures;
    bool sunOccludable;
    volatile bool useLightSubsets;
};
}

namespace Quaternion {
float* FromDirectionZUp(float* out, float* dir);
}

__declspec(align(16)) struct Aligned4f {
    float v[4];
};

extern int g_graphicsDetailLevel;
void Renderer::LightList::SetLimits(int count, bool (*score)(const void*, const void*)) {
    unk0[1] = count;
    unk0[0] = (int)score;
}
void Renderer::LightManagerDefault::ApplyQuality() {
    int hi = 2;
    int lo = 3;
    if (g_graphicsDetailLevel == 0) { hi = 0; lo = 1; }
    levelDynamic.SetLimits(hi, LightList::ScoreGreater);
    levelStatic.SetLimits(lo, LightList::ScoreGreater);
    figureStatic.SetLimits(lo, LightList::ScoreGreater);
    figureDynamic.SetLimits(hi, LightList::ScoreGreater);
    probes.SetLimits(1, LightList::ScoreGreater);
    ambient.SetLimits(1, LightList::ScoreGreater);
}

// FUNCTION: 0x00464BE0
Renderer::LightManagerDefault::LightManagerDefault(void* scene)
    : Graphics::ISceneSubManager(1, scene)
{
    float fVar1;
    float fVar2;
    void* self = this;
    Aligned4f d;
    Aligned4f out;
    unk9C = 0.0f;
    unkA0 = 0.0f;
    unkA4 = 0.0f;
    unkA8 = 1.0f;
    unkB8 = 1.0f;
    unkAC = 0.0f;
    unkB0 = 0.0f;
    unkB4 = 0.0f;
    unkBC = 0.0f;
    if ((Vector3::UnitZ::s_guard & 1) == 0) {
        Vector3::UnitZ::s_guard = Vector3::UnitZ::s_guard | 1;
        Vector3::UnitZ::s_vector.x = 0.0f;
        Vector3::UnitZ::s_vector.y = 0.0f;
        Vector3::UnitZ::s_vector.z = 1.0f;
    }
    fVar1 = -Vector3::UnitZ::s_vector.y;
    fVar2 = -Vector3::UnitZ::s_vector.z;
    shadowDirection.x = -Vector3::UnitZ::s_vector.x;
    shadowDirection.y = fVar1;
    shadowDirection.z = fVar2;
    lightsStamp = 1;
    layoutStamp = 1;
    frameStamp = 1;
    unkE0 = 0.0f;
    unkE4 = 0.0f;
    unkE8 = 0.0f;
    sunDirection.x = 0.0f;
    sunDirection.y = 0.0f;
    sunDirection.z = 0.0f;
    sunDirection.w = 1.0f;
    sunColorLevel.x = 0.0f;
    sunColorLevel.y = 0.0f;
    sunColorLevel.z = 0.0f;
    sunColorLevel.w = 0.0f;
    sunColorFigures.x = 0.0f;
    sunColorFigures.y = 0.0f;
    sunColorFigures.z = 0.0f;
    sunColorFigures.w = 0.0f;
    useLightSubsets = true;
    float one = 0.0f;
    ApplyQuality();
    d.v[0] = one;
    d.v[1] = one;
    d.v[2] = -1.0f;
    d.v[3] = one;
    float* p = Quaternion::FromDirectionZUp(out.v, d.v);
    unkAC = p[0];
    unkB0 = p[1];
    unkB4 = p[2];
    unkB8 = p[3];
    unk9C = unkAC;
    unkA0 = unkB0;
    unkA4 = unkB4;
    unkA8 = unkB8;
}

