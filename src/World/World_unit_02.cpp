#include "EC/ChunkManager.h"
#include "Graphics/ISceneInstance.h"
#include "GraphicsStructures/CSpeedTreeWind.h"
#include "GraphicsStructures/SpeedTreeLibrary.h"
#include "Stub.h"
#include "EclipsePrivate/CContent.h"
#include "Renderer/LightManagerDefault.h"
#include "SpeedTree.h"
#include "Math/VectorUA4f.h"
#include "Math/Vector4f.h"
#include "Math/Vector3.h"
// From src/World/0x005C89B0_EC_ChunkManager_LoadTrees.cpp
// (not in ChunkManager.cpp: there the compiler sees GetTreeController's body,
// which the original's unit did not)
__forceinline Math::VectorUA4f::VectorUA4f()
{
}

// FUNCTION: 0x005C89B0
void EC::ChunkManager::LoadTrees()
{
    if (!f534->IsAcceptingTrees())
    {
        return;
    }
    unsigned int count = GetTreeControllerCount();
    if (f534 == 0)
    {
        f534 = new GraphicsStructures::SpeedTreeLibrary();
    }
    GraphicsStructures::CSpeedTreeWind *wind = speedTreeWind;
    // the wind block LoadWinds reads
    struct WindSettings
    {
        Math::Vector4f dir;
        float strength, occDirect, occReverb, gustMin, gustMax, gustFreq;
    } settings;
    Math::Vector4f &dir = settings.dir;
    dir.x = 1.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    settings.gustFreq = 0.0f;
    settings.gustMax = 0.0f;
    settings.gustMin = 0.0f;
    settings.occReverb = 0.0f;
    settings.occDirect = 0.0f;
    if (wind != 0)
    {
        wind->GetStrengthAndDirection(&settings.strength, &dir);
        Math::Vector4f tmp;
        dir.v = *reinterpret_cast<__m128 *>(
            Vector3::Normalized(reinterpret_cast<Vector3 *>(&tmp), reinterpret_cast<const Vector3 *>(&dir)));
        wind->GetGustDurationMinMax(&settings.gustMin, &settings.gustMax);
        ((EclipsePrivate::CContent *)wind)
            ->EclipsePrivate::CContent::GetOcclusion(&settings.occDirect, &settings.occReverb);
        settings.gustFreq = wind->GetGustFrequency();
    }
    f534->LoadWinds(&settings);
    Stub::NoOp(10);
    int i = 0;
    if (0 < (int)count)
    {
        do
        {
            ECBase::ECString *tree = static_cast<ECBase::ECString *>(GetTreeController(i));
            f534->AddTree(*tree, -1.0f, -1.0f);
            ++i;
        } while (i < (int)count);
    }
    Stub::NoOp(10);
    f534->FinishLoading();
    float sun[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    float diffuseColor[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    float figure[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    unsigned char sunFlag;
    void *mgr = scene->GetManager(1);
    bool sunOk = false;
    if (mgr != 0)
    {
        sunOk = static_cast<Renderer::LightManagerDefault *>(mgr)->GetSun(&sun[0], diffuseColor, figure, &sunFlag);
    }
    __declspec(align(16)) Math::VectorUA4f light;
    if (sunOk)
    {
        light.Set(-sun[0], -sun[1], -sun[2], 1.0f);
    }
    else
    {
        light.Set(0.5773502f, 0.5773502f, 0.5773502f, 0.0f);
    }
    SpeedTree::SetLightDirection(&light.x);
    __declspec(align(16)) Math::VectorUA4f diffuse(diffuseColor[0], diffuseColor[1], diffuseColor[2], diffuseColor[3]);
    SpeedTree::LightDiffuse.Math::VectorUA4f::VectorUA4f(&diffuse);
}
