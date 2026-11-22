#include <xmmintrin.h>
// Candidate for 0x005C89B0 EC::ChunkManager::LoadTrees.

class __declspec(align(16)) Vec4f {
public:
    union { __m128 v; struct { float x, y, z, w; }; };
};

class Vector3 { public: static Vec4f* Normalized(Vec4f* out, const Vec4f* v); };

namespace GraphicsStructures {
class SpeedTreeLibrary {
public:
    char pad0[0x21c];
    SpeedTreeLibrary();
    bool IsAcceptingTrees() const;
    void LoadWinds(void* windSettings);
    bool AddTree(void* sptName, float size, float sizeVariance);
    bool FinishLoading();
};
class CSpeedTreeWind {
public:
    void GetStrengthAndDirection(float* outStrength, void* outDirection);
    void GetGustDurationMinMax(float* minDuration, float* maxDuration);
    float GetGustFrequency();
};
}

namespace EclipsePrivate {
class CContent {
public:
    void GetOcclusion(float* direct, float* reverb);
};
}

namespace Math {
class __declspec(align(16)) VectorUA4f {
public:
    VectorUA4f() {}
    VectorUA4f(float x, float y, float z, float w);
    VectorUA4f(const void* src);
    void Set(float x, float y, float z, float w);
    float x, y, z, w;
};
}

namespace Graphics {
class ISceneInstance {
public:
    void* GetManager(int kind);
};
}

namespace Renderer {
class LightManagerDefault {
public:
    bool GetSun(float* a, float* b, float* c, unsigned char* d);
};
}

namespace SpeedTree {
void SetLightDirection(float* param_1);
extern Math::VectorUA4f LightDiffuse;
}

void NoOp(int v);

namespace EC {
class ChunkManager {
public:
    char pad0[0x4E0];
    Graphics::ISceneInstance* scene4E0;
    char pad1[0x534 - 0x4E4];
    GraphicsStructures::SpeedTreeLibrary* f534;
    char pad2[0x53C - 0x538];
    GraphicsStructures::CSpeedTreeWind* speedTreeWind;
    unsigned int GetDword_0x84();
    void* GetTreeController(int index);
    void LoadTrees();
};
}

// FUNCTION: 0x005C89B0
void EC::ChunkManager::LoadTrees()
{
    if (!f534->IsAcceptingTrees()) {
        return;
    }
    unsigned int count = GetDword_0x84();
    if (f534 == 0) {
        f534 = new GraphicsStructures::SpeedTreeLibrary();
    }
    GraphicsStructures::CSpeedTreeWind* wind = speedTreeWind;
    struct WindSettings { Vec4f dir; float strength, occDirect, occReverb, gustMin, gustMax, gustFreq; } settings;
    Vec4f& dir = settings.dir;
    dir.x = 1.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    settings.gustFreq = 0.0f;
    settings.gustMax = 0.0f;
    settings.gustMin = 0.0f;
    settings.occReverb = 0.0f;
    settings.occDirect = 0.0f;
    if (wind != 0) {
        wind->GetStrengthAndDirection(&settings.strength, &dir);
        Vec4f tmp;
        dir.v = Vector3::Normalized(&tmp, &dir)->v;
        wind->GetGustDurationMinMax(&settings.gustMin, &settings.gustMax);
        ((EclipsePrivate::CContent*)wind)->GetOcclusion(&settings.occDirect, &settings.occReverb);
        settings.gustFreq = wind->GetGustFrequency();
    }
    f534->LoadWinds(&settings);
    NoOp(10);
    int i = 0;
    if (0 < (int)count) {
        do {
            void* tree = GetTreeController(i);
            f534->AddTree(tree, -1.0f, -1.0f);
            ++i;
        } while (i < (int)count);
    }
    NoOp(10);
    f534->FinishLoading();
    float sun[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float diffuseColor[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    float figure[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    unsigned char sunFlag;
    void* mgr = scene4E0->GetManager(1);
    bool sunOk = false;
    if (mgr != 0) {
        sunOk = static_cast<Renderer::LightManagerDefault*>(mgr)->GetSun(&sun[0], diffuseColor, figure, &sunFlag);
    }
    Math::VectorUA4f light;
    if (sunOk) {
        light.Set(-sun[0], -sun[1], -sun[2], 1.0f);
    } else {
        light.Set(0.5773502f, 0.5773502f, 0.5773502f, 0.0f);
    }
    SpeedTree::SetLightDirection(&light.x);
    Math::VectorUA4f diffuse(diffuseColor[0], diffuseColor[1], diffuseColor[2], diffuseColor[3]);
    SpeedTree::LightDiffuse.Math::VectorUA4f::VectorUA4f(&diffuse);
}
