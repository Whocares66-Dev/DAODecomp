#include "FloatyLayer.h"

#include "CCObject.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ICamera.h"
#include "Graphics/ISceneInstance.h"
#include "GUI/GUIManager.h"
#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "dao_vc8_intrin.h"
#include "gfx/GFxPlayer.h"

namespace Math {
float __stdcall Lerp(float a, float b, float t);
float __stdcall InverseLerp(float a, float b, float c);
}

extern Eclipse::IGraphicsInternal* g_graphics;
extern GUI::ScaleformManager* g_scaleformManager;
extern ECBase::ECString g_floatyLayerMovieName;

typedef Map<unsigned int, Floaty*> FloatyMap;
typedef FloatyMap::Tree FloatyTree;

// The executable calls these map operations out of line.
template<> Floaty*& FloatyMap::FindValue(const unsigned int&);
template<> FloatyTree::iterator FloatyTree::find(const key_type&);
template<> FloatyTree::size_type FloatyTree::erase(const key_type&);
template<> std::pair<FloatyTree::iterator, bool> FloatyTree::insert(const value_type&);


// From src/GUI/0x00523880_FloatyLayer_Get.cpp
// FUNCTION: 0x00523880
FloatyLayer* FloatyLayer::Get()
{
    static FloatyLayer* s_instance;
    if (s_instance == 0) {
        FloatyLayer* p = new FloatyLayer();
        s_instance = p;
    }
    return s_instance;
}

// From src/GUI/0x0063BFA0_GUI_GUIFloatyLayer_CalcDistanceScale.cpp
// FUNCTION: 0x0063BFA0
float FloatyLayer::CalcDistanceScale(float distance)
{
    static float s_scaleNear = 1.0f;
    static float s_depthNear = 5.0f;
    static float s_scaleFar = 0.6666667f;
    static float s_depthFar = 30.0f;
    float d = Math::InverseLerp(distance, s_depthNear, s_depthFar);
    if (d > 0.0f) {
        if (d < 1.0f) {
            _ReadWriteBarrier();
        } else {
            d = 1.0f;
        }
    } else {
        d = 0.0f;
    }
    return Math::Lerp(d, s_scaleNear, s_scaleFar);
}

// From src/GUI/0x0063C020_GUI_GUIFloatyLayer_CalcNearScale.cpp
// FUNCTION: 0x0063C020
float FloatyLayer::CalcNearScale(float distance)
{
    static float s_valueNear = 1.0f;
    static float s_depthNear = 5.0f;
    static float s_valueFar = 0.6666667f;
    static float s_depthFar = 30.0f;
    float d = Math::InverseLerp(distance, s_depthNear, s_depthFar);
    if (d > 0.0f) {
        if (d < 1.0f) {
            _ReadWriteBarrier();
        } else {
            d = 1.0f;
        }
    } else {
        d = 0.0f;
    }
    return Math::Lerp(d, s_valueNear, s_valueFar);
}

// FUNCTION: 0x0063C0A0
void FloatyLayer::WorldToStage(const float* worldPos, float* x, float* y, bool* onScreen)
{
    Graphics::ISceneInstance* scene = g_graphics->GetCurrentScene();
    Graphics::ICamera* camera = static_cast<Graphics::ICamera*>(scene->GetCamera());
    if (camera != 0) {
        {
            Math::Vector4f position;
            position.x = worldPos[0];
            position.y = worldPos[1];
            position.z = worldPos[2];
            position.w = 1.0f;
            camera->ProjectToScreen(&position.x, x, y, reinterpret_cast<char*>(onScreen));
        }
        if (stageWidth > 0 && stageHeight > 0) {
            __declspec(align(16)) GUI::ScreenRect rect = GUI::GUIManager::Get()->GetScreenRect();
            *x = (*x / (float)rect.right) * (float)stageWidth;
            *y = (*y / (float)rect.bottom) * (float)stageHeight;
        }
    }
}

// FUNCTION: 0x0063C260
void FloatyLayer::DisplayStatusMessage(void* text, unsigned int colour)
{
    GuiMovie* movie = g_scaleformManager->FindMovie(g_floatyLayerMovieName);
    if (movie != 0) {
        GFxValue result;
        GFxValue args[2];
        args[0].SetStringW(static_cast<const ECBase::ECString*>(text)->c_str());
        args[1].SetNumber((double)colour);
        movie->Invoke("FloatyLayer.DisplayStatusMessage", &result, args, 2);
    }
}

// FUNCTION: 0x0063C320
bool FloatyLayer::HasDescriptionFloaty(CCObject* owner)
{
    FloatyMap::Iterator i;
    for (floaties.Begin(i); i.valid; floaties.Next(i)) {
        Floaty* f = floaties.Value(i);
        if (f->unk10 == owner && f->IsKind(2) && f->HasStyle(4))
            return true;
    }
    return false;
}

// FUNCTION: 0x0063C3F0
unsigned int FloatyLayer::CountFloatiesOfKind(unsigned int objectId, int type)
{
    unsigned int count = 0;
    FloatyMap::Iterator i;
    for (floaties.Begin(i); i.valid; floaties.Next(i)) {
        Floaty* f = floaties.Value(i);
        if (reinterpret_cast<unsigned int>(f->unk10) == objectId && f->IsKind(type))
            ++count;
    }
    return count;
}

// From src/GUI/0x0063CDE0_GUI_GUIFloatyLayer_ReleaseFloaty.cpp
// FUNCTION: 0x0063CDE0
void FloatyLayer::ReleaseFloaty(void* floatyRef)
{
    Floaty* f = *(Floaty**)floatyRef;
    if (f != 0) {
        f->QueueDestroy();
        (*(Floaty**)floatyRef)->Init(false, 0, 0);
        Floaty* g = *(Floaty**)floatyRef;
        int kind = g->unk28;
        g->unk28 = 0;
        (*(Floaty**)floatyRef)->unk20 = 1;
        switch (kind) {
        case 1:
            s_statsFloatyPool.Release(floatyRef);
            return;
        case 2:
            s_messageFloatyPool.Release(floatyRef);
            return;
        case 3:
            s_iconFloatyPool.Release(floatyRef);
            return;
        case 4:
            s_actionBarFloatyPool.Release(floatyRef);
            return;
        case 5:
            s_offscreenIndicatorFloatyPool.Release(floatyRef);
            return;
        case 6:
            s_debugWorldSpaceTextFloatyPool.Release(floatyRef);
            return;
        }
    }
}

// FUNCTION: 0x0063DD00
void FloatyLayer::RemoveFloaty(unsigned int floatyId)
{
    FloatyTree::iterator end = floaties.entries.end();
    if (floaties.entries.find(floatyId) != end) {
        Floaty* floaty = floaties.FindValue(floatyId);
        if (floaty != 0) {
            floaty->Hide();
            ReleaseFloaty(&floaty);
        }
        floaties.entries.erase(floatyId);
    }
}

// FUNCTION: 0x0063E4A0
Floaty* FloatyLayer::CreateFloaty(int kind)
{
    Floaty* floaty;
    switch (kind) {
    case 1:
        floaty = reinterpret_cast<Floaty*>(s_statsFloatyPool.AcquireAndConstruct());
        break;
    case 2:
        floaty = reinterpret_cast<Floaty*>(s_messageFloatyPool.AcquireAndConstruct());
        break;
    case 3:
        floaty = reinterpret_cast<Floaty*>(s_iconFloatyPool.AcquireAndConstruct());
        break;
    case 4:
        floaty = reinterpret_cast<Floaty*>(s_actionBarFloatyPool.AcquireAndConstruct());
        break;
    case 5:
        floaty = reinterpret_cast<Floaty*>(s_offscreenIndicatorFloatyPool.AcquireAndConstruct());
        break;
    case 6:
        floaty = reinterpret_cast<Floaty*>(s_debugWorldSpaceTextFloatyPool.AcquireAndConstruct());
        break;
    default:
        floaty = 0;
        break;
    }
    if (floaty != 0)
        floaty->unk28 = kind;
    return floaty;
}

// FUNCTION: 0x0063E530
unsigned int FloatyLayer::AddFloaty(CCObject* owner, int kind)
{
    static unsigned int s_lastFloatyId;
    if (owner != 0 && owner->CGameObject_data.Get() != 0xffffffff) {
        ++s_lastFloatyId;
        Floaty* floaty = CreateFloaty(kind);
        if (floaty != 0) {
            floaty->Init(true, owner, s_lastFloatyId);
            floaties.entries.insert(FloatyTree::value_type(s_lastFloatyId, floaty));
        }
        return s_lastFloatyId;
    }
    return 0;
}

// FUNCTION: 0x0063FAF0
int FloatyLayer::AddMessageFloaty(void* object, void* text, int style, unsigned int colour, float duration)
{
    if (style == 4 && HasDescriptionFloaty(static_cast<CCObject*>(object))) {
        return -1;
    }
    if (CountFloatiesOfKind((unsigned int)object, 2) >= 6) {
        return -1;
    }
    unsigned int id = AddFloaty(static_cast<CCObject*>(object), 2);
    unsigned int key = id;
    Floaty* f = floaties.FindValue(key);
    if (f != 0) {
        // Floaty::SetMessage occupies slot 0x14; the header omits its arguments.
        typedef void (__thiscall *SetMessageFn)(Floaty*, ECBase::ECString*, int, unsigned int, float);
        ((SetMessageFn)(*(void***)f)[0x14 / 4])(f, (ECBase::ECString*)text, style, colour, duration);
    } else {
        id = 0xffffffff;
    }
    return (int)id;
}

// FUNCTION: 0x0063FB80
void FloatyLayer::SignalDamage(CCObject* owner)
{
    FloatyMap::Iterator i;
    unsigned int id;
    for (floaties.Begin(i); i.valid; floaties.Next(i)) {
        if (floaties.Value(i)->unk10 == owner && floaties.Value(i)->IsKind(5)) {
            id = floaties.Key(i);
            if (id != 0)
                goto found;
            break;
        }
    }
    id = AddFloaty(owner, 5);
found:
    FloatyTree::iterator entry;
    entry = floaties.entries.find(id);
    Floaty* const& floaty = entry != floaties.entries.end() ? entry->second : floaties.defaultValue;
    floaty->OnSignalDamage(owner);
}

// FUNCTION: 0x0063FCF0
void FloatyLayer::ShowFloatyIcon(CCObject* owner, void* icon)
{
    FloatyMap::Iterator i;
    for (floaties.Begin(i); i.valid; floaties.Next(i)) {
        if (floaties.Value(i)->unk10 == owner && floaties.Value(i)->IsKind(3)) {
            unsigned int id = floaties.Key(i);
            if (id > 0)
                RemoveFloaty(id);
            break;
        }
    }
    if (!static_cast<const ECBase::ECString*>(icon)->empty()) {
        unsigned int id = AddFloaty(owner, 3);
        i.it = floaties.entries.find(id);
        Floaty* const& floaty = i.it != floaties.entries.end() ? i.it->second : floaties.defaultValue;
        if (floaty != 0)
            floaty->SetIcon(static_cast<const std::wstring*>(icon));
    }
}
