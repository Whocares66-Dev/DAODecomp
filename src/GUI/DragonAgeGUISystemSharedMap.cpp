#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUIScene.h"
#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "GFxMovieView.h"
#include "GameModeExplore.h"
#include "CCCreature.h"
#include "CCArea.h"
#include "CClientExoApp.h"
#include "Math/Vector4f.h"
#include <math.h>
#include <xmmintrin.h>
#include <intrin.h>

template __declspec(noinline) void std::vector<float>::resize(unsigned int);

// Defined as a pick-any COMDAT in src/Data/Attribute.cpp (folded at 0x00403C70).
template <> ECBase::ECString *SmartData::Attribute<ECBase::ECString>::GetValueAddress();

namespace GUI
{
// This aggregate keeps the output pointer on the stack under VC8 fastcall.
struct MapOutput
{
    float *value;
};
// Both calls at 0x00610D50 pass the GUI system in ECX and three stack arguments.
__declspec(noinline) float *__fastcall WorldToMapPosition(DragonAgeGUISystem *system, MapOutput output, float x,
                                                          float y);
} // namespace GUI

// FUNCTION: 0x0060BDE0
inline __declspec(noinline) float *GUI::DragonAgeGUISystem::ClampToMapRadius(float *out, float x, float y, float cx,
                                                                             float cy, float radius, bool *inside)
{
    float local_34 = x;
    float local_38 = y;
    float local_3c = 0.0f;
    bool bVar3 = true;
    if (radius > local_3c)
    {
        Math::Vector4f a;
        Math::Vector4f b;
        a.x = x;
        a.y = y;
        a.z = local_3c;
        b.x = cx;
        b.y = cy;
        b.z = 0.0f;
        CCArea *areaRaw = g_clientExoApp->GetControlledCreatureArea();
        _mm_store_ps(&a.x, _mm_sub_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x)));
        b.v = a.v;
        float dx = b.x;
        float dy = b.y;
        CCArea *area = areaRaw;
        float d2 = (dx * dx + dy * dy) + b.z * b.z;
        float dist = (float)sqrt((double)d2);
        dist = dist * area->minimapScale;
        if (dist < radius + 5.0)
        {
            bVar3 = true;
        }
        else
        {
            bVar3 = false;
            local_34 = ((x - cx) / dist) * radius + cx;
            local_38 = ((y - cy) / dist) * radius + cy;
            float fy = y - cy;
            float fx = x - cx;
            float ang = (float)atan2((double)fy, (double)fx);
            float m = (float)(ang * 57.29577791868205);
            local_3c = (float)(m + 90.0);
        }
    }
    *inside = bVar3;
    out[0] = local_34;
    out[1] = local_38;
    out[2] = local_3c;
    return out;
}

// FUNCTION: 0x00610D50
void GUI::DragonAgeGUISystem::UpdateSharedMapCreatures(int sceneId, void *creatureVector, float dt)
{
    ECBase::ECDynArray<unsigned int> &creatures = *static_cast<ECBase::ECDynArray<unsigned int> *>(creatureVector);
    static ECBase::ECDynArray<unsigned int> s_creatureIds(0);
    static ECBase::ECDynArray<float> s_creaturePositions(0);
    static ECBase::ECDynArray<unsigned int> s_creatureFlags(0);
    if (sceneId == 42 && !attr148.Get())
        return;
    GUIScene *scene = Scene(sceneId);
    if (!scene)
        return;
    GuiMovie *movie = scaleformManager->FindMovie(*scene->filename.GetValueAddress());
    if (!movie)
        return;
    float &timer = field158;
    double delta = dt;
    _ReadWriteBarrier();
    timer = (float)(delta + timer);
    if (!(timer >= 0.06666667014360428f) && sceneId == 42)
        return;
    unsigned int n = creatures.size();
    unsigned int count = n + 1;
    if (s_creatureIds.size() < count)
    {
        s_creatureIds.resize(count);
        s_creaturePositions.resize(count * 3);
        s_creatureFlags.resize(count);
    }
    float y = GameModeExplore::s_cameraPivotPositionY.Get();
    Math::Vector4f center;
    MapOutput centerOut = {&center.x};
    WorldToMapPosition(this, centerOut, GameModeExplore::s_cameraPivotPositionX.Get(), y);
    s_creatureIds[0] = 0;
    s_creaturePositions[0] = center.x;
    s_creaturePositions[1] = center.y;
    float orientation = GameModeExplore::s_cameraOrientationY.Get();
    s_creaturePositions[2] = orientation;
    s_creatureFlags[0] = 0;
    if (n > 0)
    {
        unsigned int i = 0;
        do
        {
            CCCreature *c = g_clientExoApp->GetCreatureById(creatures[i]);
            if (c)
            {
                float *p = static_cast<float *>(c->UpdateMapIconPosition(timer));
                Math::Vector4f pos, out;
                MapOutput posOut = {&pos.x};
                WorldToMapPosition(this, posOut, p[0], p[1]);
                float radius = sceneId == 42 ? 73.0f : 0.0f;
                bool inside = true;
                float *q = ClampToMapRadius(&out.x, pos.x, pos.y, center.x, center.y, radius, &inside);
                pos.v = *reinterpret_cast<const __m128 *>(q);
                unsigned int id = c->CGameObject_data.Get();
                s_creatureIds[i + 1] = id;
                s_creaturePositions[(i + 1) * 3] = pos.x;
                s_creaturePositions[(i + 1) * 3 + 1] = pos.y;
                s_creaturePositions[(i + 1) * 3 + 2] = pos.z;
                s_creatureFlags[i + 1] = c->GetMinimapFlags();
                if (inside)
                    s_creatureFlags[i + 1] += 16;
            }
            ++i;
        } while (i < n);
    }
    movie->GetMovieView()->SetVariableArraySize("SharedLibrary.SharedMap.BatchCreatureIDs", count, GFxMovie::SV_Sticky);
    movie->GetMovieView()->SetVariableArraySize("SharedLibrary.SharedMap.BatchCreaturePositionsOrientations", count * 3,
                                                GFxMovie::SV_Sticky);
    movie->GetMovieView()->SetVariableArraySize("SharedLibrary.SharedMap.BatchCreatureFlags", count,
                                                GFxMovie::SV_Sticky);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "SharedLibrary.SharedMap.BatchCreatureIDs", 0,
                                            s_creatureIds.GetData(), count, GFxMovie::SV_Sticky);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Float,
                                            "SharedLibrary.SharedMap.BatchCreaturePositionsOrientations", 0,
                                            s_creaturePositions.GetData(), count * 3, GFxMovie::SV_Sticky);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "SharedLibrary.SharedMap.BatchCreatureFlags", 0,
                                            s_creatureFlags.GetData(), count, GFxMovie::SV_Sticky);
    if (sceneId == 42)
        movie->Invoke("MiniMap.Instance.UpdateMinimap", 0, 0, 0);
    timer = 0;
}

namespace GUI
{

// FUNCTION: 0x0060CA10
__declspec(noinline) float *__fastcall WorldToMapPosition(DragonAgeGUISystem *, MapOutput output, float x, float y)
{
    CCArea *area = g_clientExoApp->GetControlledCreatureArea();
    float a = area->minimapLeft.Get();
    area = g_clientExoApp->GetControlledCreatureArea();
    float b = area->minimapTop.Get();
    area = g_clientExoApp->GetControlledCreatureArea();
    float c = area->minimapRight.Get();
    area = g_clientExoApp->GetControlledCreatureArea();
    float d = area->minimapBottom.Get();
    area = g_clientExoApp->GetControlledCreatureArea();
    float e = area->mapPixelsX;
    area = g_clientExoApp->GetControlledCreatureArea();
    float t = (x - a) / (c - a);
    float *o = output.value;
    o[0] = t * e;
    float t2 = (y - b) / (d - b);
    o[1] = t2 * area->mapPixelsY;
    o[2] = 0.0f;
    return o;
}

} // namespace GUI
