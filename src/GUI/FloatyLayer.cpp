#include "PCH/GUIPCH.h"
#include "FloatyLayer.h"
#include "ActionBarFloaty.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "DebugWorldSpaceTextFloaty.h"
#include "EC/WorldTimer.h"
#include "Eclipse/IGraphicsInternal.h"
#include "GUI/GUIManager.h"
#include "GUI/ScaleformManager.h"
#include "Graphics/ISceneInstance.h"
#include "GuiMovie.h"
#include "IconFloaty.h"
#include "LocString.h"
#include "Math/Math.h"
#include "MessageFloaty.h"
#include "OffscreenIndicatorFloaty.h"
#include "StatsFloaty.h"

#pragma intrinsic(_ReadWriteBarrier)

extern Eclipse::IGraphicsInternal *g_graphics;

extern GUI::ScaleformManager *g_scaleformManager;

extern ECBase::ECString g_floatyLayerMovieName;

extern ECBase::ECDynArray<unsigned int> g_floatyBatchCreateIDs;

extern ECBase::ECDynArray<int> g_floatyBatchCreateSymbolIDs;

extern ECBase::ECDynArray<unsigned int> g_floatyBatchDestroyIDs;

extern ECBase::ECDynArray<unsigned int> g_floatyBatchShowIDs;

extern ECBase::ECDynArray<unsigned int> g_floatyBatchHideIDs;

extern ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateMessageIDs;

extern ECBase::ECDynArray<ECBase::ECString> g_floatyBatchUpdateMessageStrings;

extern ECBase::ECDynArray<int> g_floatyBatchUpdateMessageStyles;

extern ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateMessageColours;

extern ECBase::ECDynArray<float> g_floatyBatchUpdateMessageDurations;

extern ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateStatsIDs;

extern ECBase::ECDynArray<int> g_floatyBatchUpdateStatsFlags;

extern ECBase::ECDynArray<ECBase::ECString> g_floatyBatchUpdateStatsNames;

extern ECBase::ECDynArray<int> g_floatyBatchUpdateStatsCurrentHealths;

extern ECBase::ECDynArray<int> g_floatyBatchUpdateStatsTotalHealths;

extern ECBase::ECDynArray<int> g_floatyBatchUpdateStatsRanks;

extern ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateIconIDs;

extern ECBase::ECDynArray<ECBase::ECString> g_floatyBatchUpdateIconNames;

extern ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateOffscreenIDs;

extern ECBase::ECDynArray<long> g_floatyBatchUpdateOffscreenTypes;

extern ECBase::ECDynArray<long> g_floatyBatchUpdateOffscreenXs;

extern ECBase::ECDynArray<long> g_floatyBatchUpdateOffscreenYs;

extern template bool std::vector<unsigned int>::empty() const;

template __declspec(noinline) unsigned int &std::map<unsigned int, unsigned int>::operator[](
    const unsigned int &_Keyval);

template __declspec(noinline) void std::vector<StatsFloaty *>::resize(size_type);
template __declspec(noinline) void std::vector<MessageFloaty *>::resize(size_type);
template __declspec(noinline) void std::vector<IconFloaty *>::resize(size_type);
template __declspec(noinline) void std::vector<ActionBarFloaty *>::resize(size_type);
template __declspec(noinline) void std::vector<OffscreenIndicatorFloaty *>::resize(size_type);
template __declspec(noinline) void std::vector<DebugWorldSpaceTextFloaty *>::resize(size_type);

namespace GUI
{

template <class T> void FloatyPool<T>::Release(void *floatyRef)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    T **slot = static_cast<T **>(floatyRef);
    unsigned int idx = items.IndexOf(*slot);
    if (idx == 0xffffffff)
    {
        return;
    }
    if (idx >= count)
    {
        return;
    }
    (*slot)->~T();
    --count;
    items[idx] = items[count];
    items[count] = *slot;
    *slot = 0;
}

template <class T> void FloatyPool<T>::ReleaseAll()
{
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            Release(&items[i]);
            ++i;
        } while (i < count);
    }
    count = 0;
}

template <class T> FloatyPool<T>::~FloatyPool()
{
    ReleaseAll();
    for (unsigned int i = 0; i < chunks.size(); ++i)
    {
        ::operator delete(chunks[i]);
    }
}

template <class T> bool FloatyPool<T>::Grow(unsigned int count)
{
    if (count <= 1)
        count = 1;
    T *block = static_cast<T *>(::operator new(count * sizeof(T)));
    if (block == 0)
        return false;
    chunks.push_back(block);
    unsigned int first = items.size();
    items.resize(first + count);
    for (unsigned int i = 0; i < count; ++i)
        items[first + i] = &block[i];
    return true;
}

template <class T> T *FloatyPool<T>::Acquire()
{
    T *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int capacity = items.size();
        unsigned int index = count;
        if (index < capacity)
        {
            count = index + 1;
            result = items[index];
        }
        else
        {
            if (capacity <= 1)
            {
                capacity = 1;
            }
            if (Grow(capacity))
            {
                index = count;
                count = index + 1;
                result = *items.At(index);
            }
        }
        lock.Unlock();
    }
    return result;
}

template <class T> FloatyPool<T>::FloatyPool(unsigned int initial) : chunks(0), items(0), count(0), mutex(false, 0)
{
    if (initial > 0)
    {
        Grow(initial);
    }
}

template <class T> T *FloatyPool<T>::AcquireAndConstruct()
{
    T *p = Acquire();
    if (p != 0)
    {
        new (p) T();
    }
    return p;
}

} // namespace GUI

namespace
{
enum FloatyKind
{
    FloatyUnassigned = 0,
    FloatyStats = 1,
    FloatyMessage = 2,
    FloatyIcon = 3,
    FloatyActionBar = 4,
    FloatyOffscreenIndicator = 5,
    FloatyDebugWorldSpaceText = 6
};
} // namespace

static inline float FloatyX(const Floaty *f)
{
    return f->stagePositionAndDistance.x;
}

static inline float FloatyY(const Floaty *f)
{
    return f->stagePositionAndDistance.y;
}

template <class T> static inline bool VecEmpty(const ECBase::ECDynArray<T> &v)
{
    return v.size() == 0;
}

template <class T> static inline const T *VecData(const ECBase::ECDynArray<T> &v)
{
    if (!VecEmpty(v))
        return &*v.begin();
    return 0;
}

// FUNCTION: 0x0063BF60
float __stdcall Math::Lerp(float fraction, float from, float to)
{
    return from + fraction * (to - from);
}

// FUNCTION: 0x0063BF80
float __stdcall Math::InverseLerp(float value, float from, float to)
{
    return (value - from) / (to - from);
}

// From src/GUI/0x0063BFA0_GUI_GUIFloatyLayer_CalcDistanceScale.cpp
// FUNCTION: 0x0063BFA0
float FloatyLayer::CalcDistanceScale(float distance)
{
    // Writable .data statics (0x00C00B18..0x00C00B24), referenced only by this function.
    static float s_scaleNear = 1.0f;      // 0x00C00B18
    static float s_depthNear = 5.0f;      // 0x00C00B1C
    static float s_scaleFar = 0.6666667f; // 0x00C00B20
    static float s_depthFar = 30.0f;      // 0x00C00B24
    float d = Math::InverseLerp(distance, s_depthNear, s_depthFar);
    d = min(max(d, 0.0f), 1.0f);
    return Math::Lerp(d, s_scaleNear, s_scaleFar);
}

// From src/GUI/0x0063C020_GUI_GUIFloatyLayer_CalcNearScale.cpp
// FUNCTION: 0x0063C020
float FloatyLayer::CalcNearScale(float distance)
{
    // Writable .data statics (0x00C00B28..0x00C00B34), referenced only by this function
    // (both s_valueNear and s_valueFar are 1.0f in the exe).
    static float s_valueNear = 1.0f; // 0x00C00B28
    static float s_depthNear = 2.0f; // 0x00C00B2C
    static float s_valueFar = 1.0f;  // 0x00C00B30
    static float s_depthFar = 7.0f;  // 0x00C00B34
    float d = Math::InverseLerp(distance, s_depthNear, s_depthFar);
    d = min(max(d, 0.0f), 1.0f);
    return Math::Lerp(d, s_valueNear, s_valueFar);
}

// FUNCTION: 0x0063C0A0
void FloatyLayer::WorldToStage(const Math::Vector4f &worldPos, float *x, float *y, char *onScreen)
{
    Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
    Graphics::ICamera *camera = scene->GetCamera();
    if (camera != 0)
    {
        {
            Math::Vector4f position(worldPos.x, worldPos.y, worldPos.z, 1.0f);
            camera->ProjectToScreen(position, x, y, onScreen);
        }
        if (stageSize.Width > 0 && stageSize.Height > 0)
        {
            __declspec(align(16)) GUI::ScreenRect rect = GUI::GUIManager::Get()->GetScreenRect();
            *x = (*x / (float)rect.right) * (float)stageSize.Width;
            *y = (*y / (float)rect.bottom) * (float)stageSize.Height;
        }
    }
}

// FUNCTION: 0x0063C140 ECBase::ECDynArray<StatsFloaty *>::At

// FUNCTION: 0x0063C170 ECBase::ECDynArray<MessageFloaty *>::At

// FUNCTION: 0x0063C1A0 ECBase::ECDynArray<IconFloaty *>::At

// FUNCTION: 0x0063C1D0 ECBase::ECDynArray<ActionBarFloaty *>::At

// FUNCTION: 0x0063C200 ECBase::ECDynArray<OffscreenIndicatorFloaty *>::At

// FUNCTION: 0x0063C230 ECBase::ECDynArray<DebugWorldSpaceTextFloaty *>::At

// FUNCTION: 0x0063C260
void FloatyLayer::DisplayStatusMessage(ECBase::ECString *text, unsigned int colour)
{
    GuiMovie *movie = g_scaleformManager->FindMovie(g_floatyLayerMovieName);
    if (movie != 0)
    {
        GFxValue result;
        GFxValue args[2];
        args[0].SetStringW(text->c_str());
        args[1].SetNumber((double)colour);
        movie->Invoke("FloatyLayer.DisplayStatusMessage", &result, args, 2);
    }
}

// FUNCTION: 0x0063C320
bool FloatyLayer::HasDescriptionFloaty(CCObject *owner)
{
    Map<unsigned int, Floaty *>::Iterator i;
    for (floaties.Begin(i); i.valid; floaties.Next(i))
    {
        Floaty *f = floaties.Value(i);
        if (f->targetObject == owner && f->IsKind(FloatyMessage) && f->HasStyle(4))
            return true;
    }
    return false;
}

// FUNCTION: 0x0063C3F0
unsigned int FloatyLayer::CountFloatiesOfKind(CCObject *objectId, int type)
{
    unsigned int count = 0;
    Map<unsigned int, Floaty *>::Iterator i;
    for (floaties.Begin(i); i.valid; floaties.Next(i))
    {
        Floaty *f = floaties.Value(i);
        if (f->targetObject == objectId && f->IsKind(type))
            ++count;
    }
    return count;
}

// The pool Release methods share this IndexOf body across pointer element types.
// FUNCTION: 0x0063C4B0 ECBase::ECDynArray<StatsFloaty *>::IndexOf

// FUNCTION: 0x0063C540 GUI::FloatyPool<StatsFloaty>::Release
// FUNCTION: 0x0063C660 GUI::FloatyPool<MessageFloaty>::Release
// FUNCTION: 0x0063C780 GUI::FloatyPool<IconFloaty>::Release
// FUNCTION: 0x0063C8A0 GUI::FloatyPool<ActionBarFloaty>::Release
// FUNCTION: 0x0063C9C0 GUI::FloatyPool<OffscreenIndicatorFloaty>::Release
// FUNCTION: 0x0063CAE0 GUI::FloatyPool<DebugWorldSpaceTextFloaty>::Release
// FUNCTION: 0x0063CC00 GUI::FloatyPool<StatsFloaty>::ReleaseAll
// FUNCTION: 0x0063CC50 GUI::FloatyPool<MessageFloaty>::ReleaseAll
// FUNCTION: 0x0063CCA0 GUI::FloatyPool<IconFloaty>::ReleaseAll
// FUNCTION: 0x0063CCF0 GUI::FloatyPool<ActionBarFloaty>::ReleaseAll
// FUNCTION: 0x0063CD40 GUI::FloatyPool<OffscreenIndicatorFloaty>::ReleaseAll
// FUNCTION: 0x0063CD90 GUI::FloatyPool<DebugWorldSpaceTextFloaty>::ReleaseAll

// From src/GUI/0x0063CDE0_GUI_GUIFloatyLayer_ReleaseFloaty.cpp
// FUNCTION: 0x0063CDE0
void FloatyLayer::ReleaseFloaty(Floaty **slot)
{
    Floaty *f = *slot;
    if (f != 0)
    {
        f->QueueDestroy();
        (*slot)->Init(false, 0, 0);
        Floaty *g = *slot;
        int kind = g->poolKind;
        g->poolKind = FloatyUnassigned;
        (*slot)->pendingRemoval = 1;
        switch (kind)
        {
        case FloatyStats:
            s_statsFloatyPool.Release(slot);
            return;
        case FloatyMessage:
            s_messageFloatyPool.Release(slot);
            return;
        case FloatyIcon:
            s_iconFloatyPool.Release(slot);
            return;
        case FloatyActionBar:
            s_actionBarFloatyPool.Release(slot);
            return;
        case FloatyOffscreenIndicator:
            s_offscreenIndicatorFloatyPool.Release(slot);
            return;
        case FloatyDebugWorldSpaceText:
            s_debugWorldSpaceTextFloatyPool.Release(slot);
            return;
        }
    }
}

// FUNCTION: 0x0063CEA0 GUI::FloatyPool<StatsFloaty>::~FloatyPool
// FUNCTION: 0x0063CF50 GUI::FloatyPool<MessageFloaty>::~FloatyPool
// FUNCTION: 0x0063D000 GUI::FloatyPool<IconFloaty>::~FloatyPool
// FUNCTION: 0x0063D0B0 GUI::FloatyPool<ActionBarFloaty>::~FloatyPool
// FUNCTION: 0x0063D160 GUI::FloatyPool<OffscreenIndicatorFloaty>::~FloatyPool
// FUNCTION: 0x0063D210 GUI::FloatyPool<DebugWorldSpaceTextFloaty>::~FloatyPool
// FUNCTION: 0x0063D340 GUI::FloatyPool<StatsFloaty>::Grow
// FUNCTION: 0x0063D3F0 GUI::FloatyPool<StatsFloaty>::Acquire
// FUNCTION: 0x0063D4E0 GUI::FloatyPool<MessageFloaty>::Grow
// FUNCTION: 0x0063D590 GUI::FloatyPool<MessageFloaty>::Acquire
// FUNCTION: 0x0063D680 GUI::FloatyPool<IconFloaty>::Grow
// FUNCTION: 0x0063D730 GUI::FloatyPool<IconFloaty>::Acquire
// FUNCTION: 0x0063D820 GUI::FloatyPool<ActionBarFloaty>::Grow
// FUNCTION: 0x0063D8D0 GUI::FloatyPool<ActionBarFloaty>::Acquire
// FUNCTION: 0x0063D9C0 GUI::FloatyPool<OffscreenIndicatorFloaty>::Grow
// FUNCTION: 0x0063DA70 GUI::FloatyPool<OffscreenIndicatorFloaty>::Acquire

// FUNCTION: 0x0063DB60 GUI::FloatyPool<DebugWorldSpaceTextFloaty>::Grow
// FUNCTION: 0x0063DC10 GUI::FloatyPool<DebugWorldSpaceTextFloaty>::Acquire

// FUNCTION: 0x0063DD00
void FloatyLayer::RemoveFloaty(unsigned int floatyId)
{
    Map<unsigned int, Floaty *>::Tree::iterator end = floaties.entries.end();
    if (floaties.entries.find(floatyId) != end)
    {
        Floaty *floaty = floaties.FindValue(floatyId);
        if (floaty != 0)
        {
            floaty->Hide();
            ReleaseFloaty(&floaty);
        }
        floaties.entries.erase(floatyId);
    }
}

// FUNCTION: 0x0063DD70
void FloatyLayer::RemoveFloatiesOfOwner(CCObject *owner)
{
    Map<unsigned int, Floaty *>::Iterator it;
    floaties.Begin(it);
    while (it.valid)
    {
        unsigned int id = floaties.Key(it);
        Floaty *floaty = floaties.Value(it);
        floaties.Next(it);
        if (floaty && floaty->targetObject == owner)
            RemoveFloaty(id);
    }
}

// FUNCTION: 0x0063DE60 GUI::FloatyPool<StatsFloaty>::FloatyPool
// FUNCTION: 0x0063DEF0 GUI::FloatyPool<StatsFloaty>::AcquireAndConstruct
// FUNCTION: 0x0063DF50 GUI::FloatyPool<MessageFloaty>::FloatyPool
// FUNCTION: 0x0063DFE0 GUI::FloatyPool<MessageFloaty>::AcquireAndConstruct
// FUNCTION: 0x0063E040 GUI::FloatyPool<IconFloaty>::FloatyPool
// FUNCTION: 0x0063E0D0 GUI::FloatyPool<IconFloaty>::AcquireAndConstruct
// FUNCTION: 0x0063E130 GUI::FloatyPool<ActionBarFloaty>::FloatyPool
// FUNCTION: 0x0063E1C0 GUI::FloatyPool<ActionBarFloaty>::AcquireAndConstruct
// FUNCTION: 0x0063E220 GUI::FloatyPool<OffscreenIndicatorFloaty>::FloatyPool
// FUNCTION: 0x0063E2B0 GUI::FloatyPool<OffscreenIndicatorFloaty>::AcquireAndConstruct
// FUNCTION: 0x0063E310 GUI::FloatyPool<DebugWorldSpaceTextFloaty>::FloatyPool
// FUNCTION: 0x0063E3A0 GUI::FloatyPool<DebugWorldSpaceTextFloaty>::AcquireAndConstruct

// From src/GUI/0x0063E400_GUI_GUIFloatyLayer_GUIFloatyLayer.cpp

// FUNCTION: 0x0063E400
FloatyLayer::FloatyLayer() : enabled(1), hideAllFloaties(0), stageSize(0, 0)
{
}

// FUNCTION: 0x0063E4A0
Floaty *FloatyLayer::CreateFloaty(int kind)
{
    Floaty *floaty;
    switch (kind)
    {
    case FloatyStats:
        floaty = s_statsFloatyPool.AcquireAndConstruct();
        break;
    case FloatyMessage:
        floaty = s_messageFloatyPool.AcquireAndConstruct();
        break;
    case FloatyIcon:
        floaty = s_iconFloatyPool.AcquireAndConstruct();
        break;
    case FloatyActionBar:
        floaty = s_actionBarFloatyPool.AcquireAndConstruct();
        break;
    case FloatyOffscreenIndicator:
        floaty = s_offscreenIndicatorFloatyPool.AcquireAndConstruct();
        break;
    case FloatyDebugWorldSpaceText:
        floaty = s_debugWorldSpaceTextFloatyPool.AcquireAndConstruct();
        break;
    default:
        floaty = 0;
        break;
    }
    if (floaty != 0)
        floaty->poolKind = kind;
    return floaty;
}

// FUNCTION: 0x0063E530
unsigned int FloatyLayer::AddFloaty(CCObject *owner, int kind)
{
    static unsigned int s_lastFloatyId;
    if (owner != 0 && owner->CGameObject_data.Get() != 0xffffffff)
    {
        ++s_lastFloatyId;
        Floaty *floaty = CreateFloaty(kind);
        if (floaty != 0)
        {
            floaty->Init(true, owner, s_lastFloatyId);
            floaties.entries.insert(Map<unsigned int, Floaty *>::Tree::value_type(s_lastFloatyId, floaty));
        }
        return s_lastFloatyId;
    }
    return 0;
}

static inline unsigned int &MessageCount(Map<unsigned int, unsigned int> &counts, CGameObject *target)
{
    return counts.entries[target->CGameObject_data.Get()];
}

// FUNCTION: 0x0063E5B0
void FloatyLayer::Update()
{
    if (!enabled)
    {
        return;
    }
    GuiMovie *movie = g_scaleformManager->FindMovie(g_floatyLayerMovieName);
    if (movie == 0)
    {
        return;
    }

    unsigned int count = floaties.entries.size();
    batchUpdateIds.ReserveIfAboveSize(count);
    batchUpdatePositionsScalesAlphas.ReserveIfAboveSize(count * 5);
    batchUpdateOffsets.ReserveIfAboveSize(count);

    Map<unsigned int, unsigned int> messageCounts;

    {
        Map<unsigned int, Floaty *>::Iterator it;
        for (floaties.Begin(it); it.valid; floaties.Next(it))
        {
            Floaty *f = floaties.Value(it);
            if (f->IsKind(FloatyMessage))
            {
                CGameObject *obj = f->targetObject;
                MessageCount(messageCounts, obj)++;
            }
        }

        for (floaties.Begin(it); it.valid;)
        {
            unsigned int id = floaties.Key(it);
            Floaty *f = floaties.Value(it);
            floaties.Next(it);

            if (!g_floatyBatchCreateIDs.VectorContains(id))
            {
                if (f->poolKind != FloatyUnassigned && f->floatyId > 0 && !f->pendingRemoval)
                {
                    f->Update(g_clientExoApp->worldTimer->GetDeltaSeconds());
                }
                if (f->pendingRemoval)
                {
                    if (f->IsKind(FloatyMessage))
                    {
                        CGameObject *obj = f->targetObject;
                        MessageCount(messageCounts, obj)--;
                    }
                    RemoveFloaty(id);
                }
                else
                {
                    long offset = 0;
                    if (f->IsKind(FloatyMessage))
                    {
                        CGameObject *obj = f->targetObject;
                        offset = MessageCount(messageCounts, obj);
                    }
                    if (f->stagePositionChanged || offset != f->lastStackOffset)
                    {
                        float dist = f->stagePositionAndDistance.z;
                        float distScale = CalcDistanceScale(dist);
                        float nearScale = CalcNearScale(dist);
                        batchUpdateIds.push_back(id);
                        batchUpdatePositionsScalesAlphas.push_back(FloatyX(f));
                        batchUpdatePositionsScalesAlphas.push_back(FloatyY(f));
                        batchUpdatePositionsScalesAlphas.push_back(dist);
                        batchUpdatePositionsScalesAlphas.push_back(distScale);
                        batchUpdatePositionsScalesAlphas.push_back(nearScale);
                        batchUpdateOffsets.push_back(offset);
                    }
                    f->lastStackOffset = offset;
                    if (f->IsKind(FloatyMessage))
                    {
                        CGameObject *obj = f->targetObject;
                        MessageCount(messageCounts, obj)--;
                    }
                }
            }
        }
    }

    bool anyUpdates = false;
    if (!g_floatyBatchCreateIDs.empty())
    {
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchCreateIDs", 0,
                                                VecData(g_floatyBatchCreateIDs), g_floatyBatchCreateIDs.size(),
                                                GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchCreateSymbolIDs", 0,
                                                g_floatyBatchCreateSymbolIDs.GetData(),
                                                g_floatyBatchCreateSymbolIDs.size(), GFxMovie::SV_Sticky);
        anyUpdates = true;
    }
    if (!g_floatyBatchDestroyIDs.empty())
    {
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchDestroyIDs", 0,
                                                VecData(g_floatyBatchDestroyIDs), g_floatyBatchDestroyIDs.size(),
                                                GFxMovie::SV_Sticky);
        anyUpdates = true;
    }
    if (!g_floatyBatchShowIDs.empty())
    {
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchShowIDs", 0,
                                                VecData(g_floatyBatchShowIDs), g_floatyBatchShowIDs.size(),
                                                GFxMovie::SV_Sticky);
        anyUpdates = true;
    }
    if (!g_floatyBatchHideIDs.empty())
    {
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchHideIDs", 0,
                                                VecData(g_floatyBatchHideIDs), g_floatyBatchHideIDs.size(),
                                                GFxMovie::SV_Sticky);
        anyUpdates = true;
    }
    if (!batchUpdateIds.empty())
    {
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateIDs", 0,
                                                VecData(batchUpdateIds), batchUpdateIds.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Float, "FloatyLayer.BatchUpdatePositionsScalesAlphas", 0,
                                                batchUpdatePositionsScalesAlphas.GetData(),
                                                batchUpdatePositionsScalesAlphas.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateOffsets", 0,
                                                VecData(batchUpdateOffsets), batchUpdateOffsets.size(),
                                                GFxMovie::SV_Sticky);
        anyUpdates = true;
    }
    if (!g_floatyBatchUpdateMessageIDs.empty())
    {
        ECBase::ECDynArray<const wchar_t *> ptrs(g_floatyBatchUpdateMessageStrings.size());
        for (unsigned int i = 0; i < g_floatyBatchUpdateMessageStrings.size(); ++i)
        {
            ptrs[i] = g_floatyBatchUpdateMessageStrings[i].c_str();
        }
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateMessageIDs", 0,
                                                VecData(g_floatyBatchUpdateMessageIDs),
                                                g_floatyBatchUpdateMessageIDs.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_StringW, "FloatyLayer.BatchUpdateMessageStrings", 0,
                                                ptrs.GetData(), ptrs.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateMessageStyles", 0,
                                                g_floatyBatchUpdateMessageStyles.GetData(),
                                                g_floatyBatchUpdateMessageStyles.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateMessageColours", 0,
                                                VecData(g_floatyBatchUpdateMessageColours),
                                                g_floatyBatchUpdateMessageColours.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Float, "FloatyLayer.BatchUpdateMessageDurations", 0,
                                                g_floatyBatchUpdateMessageDurations.GetData(),
                                                g_floatyBatchUpdateMessageDurations.size(), GFxMovie::SV_Sticky);
        anyUpdates = true;
    }
    if (!g_floatyBatchUpdateStatsIDs.empty())
    {
        ECBase::ECDynArray<const wchar_t *> ptrs(g_floatyBatchUpdateStatsNames.size());
        for (unsigned int i = 0; i < g_floatyBatchUpdateStatsNames.size(); ++i)
        {
            ptrs[i] = g_floatyBatchUpdateStatsNames[i].c_str();
        }
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateStatsIDs", 0,
                                                VecData(g_floatyBatchUpdateStatsIDs),
                                                g_floatyBatchUpdateStatsIDs.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateStatsFlags", 0,
                                                g_floatyBatchUpdateStatsFlags.GetData(),
                                                g_floatyBatchUpdateStatsFlags.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_StringW, "FloatyLayer.BatchUpdateStatsNames", 0,
                                                ptrs.GetData(), ptrs.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateStatsCurrentHealths", 0,
                                                g_floatyBatchUpdateStatsCurrentHealths.GetData(),
                                                g_floatyBatchUpdateStatsCurrentHealths.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateStatsTotalHealths", 0,
                                                g_floatyBatchUpdateStatsTotalHealths.GetData(),
                                                g_floatyBatchUpdateStatsTotalHealths.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateStatsRanks", 0,
                                                g_floatyBatchUpdateStatsRanks.GetData(),
                                                g_floatyBatchUpdateStatsRanks.size(), GFxMovie::SV_Sticky);
        anyUpdates = true;
    }
    if (!g_floatyBatchUpdateIconIDs.empty())
    {
        ECBase::ECDynArray<const wchar_t *> ptrs(g_floatyBatchUpdateIconNames.size());
        for (unsigned int i = 0; i < g_floatyBatchUpdateIconNames.size(); ++i)
        {
            ptrs[i] = g_floatyBatchUpdateIconNames[i].c_str();
        }
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateIconIDs", 0,
                                                VecData(g_floatyBatchUpdateIconIDs), g_floatyBatchUpdateIconIDs.size(),
                                                GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_StringW, "FloatyLayer.BatchUpdateIconNames", 0,
                                                ptrs.GetData(), ptrs.size(), GFxMovie::SV_Sticky);
        anyUpdates = true;
    }
    if (!g_floatyBatchUpdateOffscreenIDs.empty())
    {
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateOffscreenIDs", 0,
                                                VecData(g_floatyBatchUpdateOffscreenIDs),
                                                g_floatyBatchUpdateOffscreenIDs.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateOffscreenTypes", 0,
                                                VecData(g_floatyBatchUpdateOffscreenTypes),
                                                g_floatyBatchUpdateOffscreenTypes.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateOffscreenXs", 0,
                                                VecData(g_floatyBatchUpdateOffscreenXs),
                                                g_floatyBatchUpdateOffscreenXs.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateOffscreenYs", 0,
                                                VecData(g_floatyBatchUpdateOffscreenYs),
                                                g_floatyBatchUpdateOffscreenYs.size(), GFxMovie::SV_Sticky);
        anyUpdates = true;
    }

    if (anyUpdates)
    {
        movie->Invoke("FloatyLayer.ProcessBatchUpdates", 0, 0, 0);
    }

    batchUpdateIds.Clear(false);
    batchUpdatePositionsScalesAlphas.Clear(false);
    batchUpdateOffsets.Clear(false);
    g_floatyBatchCreateIDs.Clear(false);
    g_floatyBatchCreateSymbolIDs.Clear(false);
    g_floatyBatchDestroyIDs.Clear(false);
    g_floatyBatchShowIDs.Clear(false);
    g_floatyBatchHideIDs.Clear(false);
    g_floatyBatchUpdateMessageIDs.Clear(false);
    g_floatyBatchUpdateMessageStrings.Clear(false);
    g_floatyBatchUpdateMessageStyles.Clear(false);
    g_floatyBatchUpdateMessageColours.Clear(false);
    g_floatyBatchUpdateMessageDurations.Clear(false);
    g_floatyBatchUpdateStatsIDs.Clear(false);
    g_floatyBatchUpdateStatsFlags.Clear(false);
    g_floatyBatchUpdateStatsNames.Clear(false);
    g_floatyBatchUpdateStatsCurrentHealths.Clear(false);
    g_floatyBatchUpdateStatsTotalHealths.Clear(false);
    g_floatyBatchUpdateStatsRanks.Clear(false);
    g_floatyBatchUpdateIconIDs.Clear(false);
    g_floatyBatchUpdateIconNames.Clear(false);
    g_floatyBatchUpdateOffscreenIDs.Clear(false);
    g_floatyBatchUpdateOffscreenTypes.Clear(false);
    g_floatyBatchUpdateOffscreenXs.Clear(false);
    g_floatyBatchUpdateOffscreenYs.Clear(false);
}

// FUNCTION: 0x0063FAF0
int FloatyLayer::AddMessageFloaty(CCObject *object, const ECBase::ECString *text, int style, unsigned int colour,
                                  float duration)
{
    if (style == 4 && HasDescriptionFloaty(object))
    {
        return -1;
    }
    if (CountFloatiesOfKind(object, FloatyMessage) >= 6)
    {
        return -1;
    }
    unsigned int id = AddFloaty(object, FloatyMessage);
    unsigned int key = id;
    Floaty *f = floaties.FindValue(key);
    if (f != 0)
    {
        f->SetMessage(text, style, colour, duration);
    }
    else
    {
        id = 0xffffffff;
    }
    return (int)id;
}

// FUNCTION: 0x0063FB80
void FloatyLayer::SignalDamage(CCCreature *owner)
{
    Map<unsigned int, Floaty *>::Iterator i;
    unsigned int id;
    for (floaties.Begin(i); i.valid; floaties.Next(i))
    {
        if (floaties.Value(i)->targetObject == owner && floaties.Value(i)->IsKind(FloatyOffscreenIndicator))
        {
            id = floaties.Key(i);
            if (id != 0)
                goto found;
            break;
        }
    }
    id = AddFloaty(owner, FloatyOffscreenIndicator);
found:
    Map<unsigned int, Floaty *>::Tree::iterator entry;
    entry = floaties.entries.find(id);
    Floaty *const &floaty = entry != floaties.entries.end() ? entry->second : floaties.defaultValue;
    floaty->OnSignalDamage(owner);
    _ReadWriteBarrier();
}

// FUNCTION: 0x0063FCF0
void FloatyLayer::ShowFloatyIcon(CCObject *owner, const ECBase::ECString *icon)
{
    Map<unsigned int, Floaty *>::Iterator i;
    for (floaties.Begin(i); i.valid; floaties.Next(i))
    {
        if (floaties.Value(i)->targetObject == owner && floaties.Value(i)->IsKind(FloatyIcon))
        {
            unsigned int id = floaties.Key(i);
            if (id > 0)
                RemoveFloaty(id);
            break;
        }
    }
    if (!icon->empty())
    {
        unsigned int id = AddFloaty(owner, FloatyIcon);
        i.it = floaties.entries.find(id);
        Floaty *const &floaty = i.it != floaties.entries.end() ? i.it->second : floaties.defaultValue;
        if (floaty != 0)
            floaty->SetIcon(icon);
    }
}

Map<int, LocString> DAT_00c343c8((LocString()));
Map<int, LocString> DAT_00c34400((LocString()));
Map<int, LocString> DAT_00c34438((LocString()));
Map<int, LocString> DAT_00c34470((LocString()));

// FUNCTION: 0x00AD08D0 `dynamic initializer for 'DAT_00c343c8''
// FUNCTION: 0x00AD0900 `dynamic initializer for 'DAT_00c34400''
// FUNCTION: 0x00AD0930 `dynamic initializer for 'DAT_00c34438''
// FUNCTION: 0x00AD0960 `dynamic initializer for 'DAT_00c34470''
// FUNCTION: 0x00AD6C50 `dynamic atexit destructor for 'DAT_00c343c8''
// FUNCTION: 0x00AD6C60 `dynamic atexit destructor for 'DAT_00c34400''
// FUNCTION: 0x00AD6C70 `dynamic atexit destructor for 'DAT_00c34438''
// FUNCTION: 0x00AD6C80 `dynamic atexit destructor for 'DAT_00c34470''

// FUNCTION: 0x00AD0990 `dynamic initializer for 'FloatyLayer::s_statsFloatyPool''
// FUNCTION: 0x00AD6BF0 `dynamic atexit destructor for 'FloatyLayer::s_statsFloatyPool''
GUI::FloatyPool<StatsFloaty> FloatyLayer::s_statsFloatyPool(12);

// FUNCTION: 0x00AD09B0 `dynamic initializer for 'FloatyLayer::s_messageFloatyPool''
// FUNCTION: 0x00AD6C00 `dynamic atexit destructor for 'FloatyLayer::s_messageFloatyPool''
GUI::FloatyPool<MessageFloaty> FloatyLayer::s_messageFloatyPool(12);

// FUNCTION: 0x00AD09D0 `dynamic initializer for 'FloatyLayer::s_iconFloatyPool''
// FUNCTION: 0x00AD6C10 `dynamic atexit destructor for 'FloatyLayer::s_iconFloatyPool''
GUI::FloatyPool<IconFloaty> FloatyLayer::s_iconFloatyPool(5);

// FUNCTION: 0x00AD09F0 `dynamic initializer for 'FloatyLayer::s_actionBarFloatyPool''
// FUNCTION: 0x00AD6C20 `dynamic atexit destructor for 'FloatyLayer::s_actionBarFloatyPool''
GUI::FloatyPool<ActionBarFloaty> FloatyLayer::s_actionBarFloatyPool(5);

// FUNCTION: 0x00AD0A10 `dynamic initializer for 'FloatyLayer::s_offscreenIndicatorFloatyPool''
// FUNCTION: 0x00AD6C30 `dynamic atexit destructor for 'FloatyLayer::s_offscreenIndicatorFloatyPool''
GUI::FloatyPool<OffscreenIndicatorFloaty> FloatyLayer::s_offscreenIndicatorFloatyPool(5);

// FUNCTION: 0x00AD0A30 `dynamic initializer for 'FloatyLayer::s_debugWorldSpaceTextFloatyPool''
// FUNCTION: 0x00AD6C40 `dynamic atexit destructor for 'FloatyLayer::s_debugWorldSpaceTextFloatyPool''
GUI::FloatyPool<DebugWorldSpaceTextFloaty> FloatyLayer::s_debugWorldSpaceTextFloatyPool(2);
