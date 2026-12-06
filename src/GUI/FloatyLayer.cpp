#include "PCH/GUIPCH.h"
#include "FloatyLayer.h"
#include "MapWithDescriptor.h"
#include "ObjectMap.h"
#include "StatsFloaty.h"
#include "MessageFloaty.h"
#include "IconFloaty.h"
#include "ActionBarFloaty.h"
#include "OffscreenIndicatorFloaty.h"
#include "DebugWorldSpaceTextFloaty.h"
#include "CCObject.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ICamera.h"
#include "Graphics/ISceneInstance.h"
#include "GUI/GUIManager.h"
#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "dao_vc8_intrin.h"
#include "gfx/GFxPlayer.h"
#include "GFxMovieView.h"
#include "CClientExoApp.h"
#include "CGameObject.h"
#include "EC/WorldTimer.h"
#include "GUI/GUIFloatyLayer.h"
#include "CCArea.h"
#include "ECBase/ECDynArray.h"
#include <new>
#include <vector>
#include "ECBase/ECDynArrayOps.h"

#pragma intrinsic(_ReadWriteBarrier)

namespace Math
{
float __stdcall Lerp(float a, float b, float t);

float __stdcall InverseLerp(float a, float b, float c);

} // namespace Math

extern Eclipse::IGraphicsInternal *g_graphics;

extern GUI::ScaleformManager *g_scaleformManager;

extern ECBase::ECString g_floatyLayerMovieName;

extern CClientExoApp *g_clientExoApp;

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

typedef Map<unsigned int, Floaty *> FloatyMap;

typedef FloatyMap::Tree FloatyTree;

template __declspec(noinline) FloatyTree::iterator FloatyTree::_Mybase::find(const key_type &);

template <> inline __declspec(noinline) bool std::vector<unsigned int>::empty() const
{
    return size() == 0;
}

template <> inline __declspec(noinline) bool std::vector<long>::empty() const
{
    return size() == 0;
}

template <> inline __declspec(noinline) bool std::vector<void *>::empty() const
{
    return size() == 0;
}

template __declspec(noinline) void std::vector<void *>::push_back(void *const &_Val);

template __declspec(noinline) void std::vector<float>::push_back(const float &_Val);

template __declspec(noinline) void std::vector<unsigned int>::push_back(const unsigned int &_Val);

template __declspec(noinline) void std::vector<long>::push_back(const long &_Val);

template __declspec(noinline) unsigned int &std::map<unsigned int, unsigned int>::operator[](
    const unsigned int &_Keyval);

template __declspec(noinline) void std::vector<StatsFloaty *>::resize(size_type);
template __declspec(noinline) void std::vector<MessageFloaty *>::resize(size_type);
template __declspec(noinline) void std::vector<IconFloaty *>::resize(size_type);
template __declspec(noinline) void std::vector<ActionBarFloaty *>::resize(size_type);
template __declspec(noinline) void std::vector<OffscreenIndicatorFloaty *>::resize(size_type);
template __declspec(noinline) void std::vector<DebugWorldSpaceTextFloaty *>::resize(size_type);

template __declspec(noinline) StatsFloaty *&ECBase::ECDynArray<StatsFloaty *>::operator[](unsigned int);
template __declspec(noinline) MessageFloaty *&ECBase::ECDynArray<MessageFloaty *>::operator[](unsigned int);
template __declspec(noinline) IconFloaty *&ECBase::ECDynArray<IconFloaty *>::operator[](unsigned int);
template __declspec(noinline) ActionBarFloaty *&ECBase::ECDynArray<ActionBarFloaty *>::operator[](unsigned int);
template __declspec(noinline) OffscreenIndicatorFloaty *&ECBase::ECDynArray<OffscreenIndicatorFloaty *>::operator[](
    unsigned int);
template __declspec(noinline) DebugWorldSpaceTextFloaty *&ECBase::ECDynArray<DebugWorldSpaceTextFloaty *>::operator[](
    unsigned int);

namespace
{

// The growth loop keeps its byte offset in the stack slot used by push_back.
template <class T>
__forceinline void SlotAtOffset(ECBase::ECDynArray<T> &array, unsigned int index,
                                const volatile unsigned int &byteOffset, T *&slot)
{
    if (index < array.InlineSize())
    {
        slot = array.RawFirst();
        _ReadWriteBarrier();
        slot = reinterpret_cast<T *>(reinterpret_cast<char *>(slot) + byteOffset);
    }
    else
    {
        slot = &ECBase::ECDynArray<T>::s_default;
    }
}

} // namespace

namespace GUI
{

template <class T> void FloatyPool<T>::Release(void *floatyRef)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = items.IndexOf(*static_cast<T **>(floatyRef));
    if (idx == 0xffffffff)
    {
        return;
    }
    if (idx >= count)
    {
        return;
    }
    T **slot = static_cast<T **>(floatyRef);
    (*slot)->~T();
    --count;
    *items.GetOrDefault(idx) = *items.GetOrDefault(count);
    *items.GetOrDefault(count) = *slot;
    *slot = 0;
}

template <class T> void FloatyPool<T>::ReleaseAll()
{
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            T **ref;
            if (i < items.InlineSize())
            {
                ref = items.RawFirst() + i;
            }
            else
            {
                ref = &ECBase::ECDynArray<T *>::s_default;
            }
            Release(ref);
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

template <class T> bool FloatyPool<T>::Grow(unsigned int n)
{
    // The pool rounds each slot up to a 16-byte stride.
    const unsigned int stride = (sizeof(T) + 15) & ~15u;
    unsigned int slots = n;
    if (slots <= 1)
    {
        slots = 1;
    }
    char *block = static_cast<char *>(::operator new(slots * stride));
    if (block == 0)
    {
        return false;
    }
    n = reinterpret_cast<unsigned int>(block);
    chunks.push_back(reinterpret_cast<void *const &>(n));
    ECBase::ECDynArray<T *> *list = &items;
    unsigned int index = list->InlineSize();
    list->resize(index + slots);
    if (slots > 0)
    {
        n = index * sizeof(T *);
        do
        {
            T **slot;
            SlotAtOffset(*list, index, n, slot);
            _ReadWriteBarrier();
            n += sizeof(T *);
            *slot = reinterpret_cast<T *>(block);
            ++index;
            block += stride;
            --slots;
        } while (slots != 0);
    }
    return true;
}

// FUNCTION: 0x0063DB60
template <> bool FloatyPool<DebugWorldSpaceTextFloaty>::Grow(unsigned int slots)
{
    if (slots <= 1)
    {
        slots = 1;
    }
    const unsigned int stride = (sizeof(DebugWorldSpaceTextFloaty) + 15) & ~15u;
    char *block = static_cast<char *>(::operator new(slots * stride));
    if (block == 0)
    {
        return false;
    }
    chunks.push_back(block);
    unsigned int used = items.InlineSize();
    items.resize(used + slots);
    for (unsigned int i = 0; i < slots; ++i, block += stride)
    {
        *items.GetOrDefault(used + i) = reinterpret_cast<DebugWorldSpaceTextFloaty *>(block);
    }
    return true;
}

template <class T> T *FloatyPool<T>::Acquire()
{
    T *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int capacity = items.InlineSize();
        unsigned int index = count;
        if (index < capacity)
        {
            count = index + 1;
            result = *items.GetOrDefault(index);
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
                result = items[index];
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

static __forceinline float FloatyX(const Floaty *f)
{
    return f->stagePositionAndDistance.x;
}

static __forceinline float FloatyY(const Floaty *f)
{
    return f->stagePositionAndDistance.y;
}

template <class T> static __forceinline bool VecEmpty(const ECBase::ECDynArray<T> &v)
{
    return v.size() == 0;
}

template <class T> static __forceinline const T *VecData(const ECBase::ECDynArray<T> &v)
{
    if (!VecEmpty(v))
        return &*v.begin();
    return 0;
}

// The map walk through an "at end" predicate (negated at every use), and the
// array data through a negated "is empty" predicate: same bytes as the plain
// tests, but the forms the original's register choices need.
static __forceinline bool Done(const FloatyMap::Iterator &i)
{
    return !i.valid;
}

static __forceinline const unsigned int &MKey(const FloatyMap &m, const FloatyMap::Iterator &i)
{
    if (!Done(i))
        return i.it->first;
    return m.key;
}

static __forceinline Floaty *const &MValue(const FloatyMap &m, const FloatyMap::Iterator &i)
{
    if (!Done(i))
        return i.it->second;
    return m.defaultValue;
}

static __forceinline void MNext(const FloatyMap &m, FloatyMap::Iterator &i)
{
    if (!Done(i))
    {
        ++i.it;
        if (i.it == const_cast<FloatyMap::Tree &>(m.entries).end())
            i.valid = false;
    }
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
    if (d > 0.0f)
    {
        if (d < 1.0f)
        {
            _ReadWriteBarrier();
        }
        else
        {
            d = 1.0f;
        }
    }
    else
    {
        d = 0.0f;
    }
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
    if (d > 0.0f)
    {
        if (d < 1.0f)
        {
            _ReadWriteBarrier();
        }
        else
        {
            d = 1.0f;
        }
    }
    else
    {
        d = 0.0f;
    }
    return Math::Lerp(d, s_valueNear, s_valueFar);
}

// FUNCTION: 0x0063C0A0
void FloatyLayer::WorldToStage(const float *worldPos, float *x, float *y, bool *onScreen)
{
    Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
    Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(scene->GetCamera());
    if (camera != 0)
    {
        {
            Math::Vector4f position;
            position.x = worldPos[0];
            position.y = worldPos[1];
            position.z = worldPos[2];
            position.w = 1.0f;
            camera->ProjectToScreen(&position.x, x, y, reinterpret_cast<char *>(onScreen));
        }
        if (stageWidth > 0 && stageHeight > 0)
        {
            __declspec(align(16)) GUI::ScreenRect rect = GUI::GUIManager::Get()->GetScreenRect();
            *x = (*x / (float)rect.right) * (float)stageWidth;
            *y = (*y / (float)rect.bottom) * (float)stageHeight;
        }
    }
}

// FUNCTION: 0x0063C260
void FloatyLayer::DisplayStatusMessage(void *text, unsigned int colour)
{
    GuiMovie *movie = g_scaleformManager->FindMovie(g_floatyLayerMovieName);
    if (movie != 0)
    {
        GFxValue result;
        GFxValue args[2];
        args[0].SetStringW(static_cast<const ECBase::ECString *>(text)->c_str());
        args[1].SetNumber((double)colour);
        movie->Invoke("FloatyLayer.DisplayStatusMessage", &result, args, 2);
    }
}

// FUNCTION: 0x0063C320
bool FloatyLayer::HasDescriptionFloaty(CCObject *owner)
{
    FloatyMap::Iterator i;
    for (floaties.Begin(i); i.valid; floaties.Next(i))
    {
        Floaty *f = floaties.Value(i);
        if (f->targetObject == owner && f->IsKind(2) && f->HasStyle(4))
            return true;
    }
    return false;
}

// FUNCTION: 0x0063C3F0
unsigned int FloatyLayer::CountFloatiesOfKind(unsigned int objectId, int type)
{
    unsigned int count = 0;
    FloatyMap::Iterator i;
    for (floaties.Begin(i); i.valid; floaties.Next(i))
    {
        Floaty *f = floaties.Value(i);
        if (reinterpret_cast<unsigned int>(f->targetObject) == objectId && f->IsKind(type))
            ++count;
    }
    return count;
}

// From src/GUI/0x0063CDE0_GUI_GUIFloatyLayer_ReleaseFloaty.cpp
// FUNCTION: 0x0063CDE0
void FloatyLayer::ReleaseFloaty(void *floatyRef)
{
    Floaty *f = *(Floaty **)floatyRef;
    if (f != 0)
    {
        f->QueueDestroy();
        (*(Floaty **)floatyRef)->Init(false, 0, 0);
        Floaty *g = *(Floaty **)floatyRef;
        int kind = g->poolKind;
        g->poolKind = 0;
        (*(Floaty **)floatyRef)->pendingRemoval = 1;
        switch (kind)
        {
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
void ObjectMap::EraseAllWithValue(void *owner)
{
    FloatyLayer *self = reinterpret_cast<FloatyLayer *>(this);
    Map<unsigned int, Floaty *>::Iterator it;
    self->floaties.Begin(it);
    while (it.valid)
    {
        unsigned int id = self->floaties.Key(it);
        Floaty *floaty = self->floaties.Value(it);
        self->floaties.Next(it);
        if (floaty && floaty->targetObject == static_cast<CCObject *>(owner))
            self->RemoveFloaty(id);
    }
}

// The original leaves EAX unspecified when the class is already registered.
#pragma warning(push)
#pragma warning(disable : 4715 4716)
#pragma warning(pop)

// From src/GUI/0x0063E400_GUI_GUIFloatyLayer_GUIFloatyLayer.cpp

static __forceinline int InitializeVisibility(unsigned char &enabled, unsigned char &hidden)
{
    static_cast<unsigned char volatile &>(enabled) = 1;
    static_cast<unsigned char volatile &>(hidden) = 0;
    return 0;
}

// FUNCTION: 0x0063E400
FloatyLayer::FloatyLayer() : stageWidth(InitializeVisibility(pad_0014, hideAllFloaties)), stageHeight(0)
{
}

// FUNCTION: 0x0063E4A0
Floaty *FloatyLayer::CreateFloaty(int kind)
{
    Floaty *floaty;
    switch (kind)
    {
    case 1:
        floaty = s_statsFloatyPool.AcquireAndConstruct();
        break;
    case 2:
        floaty = s_messageFloatyPool.AcquireAndConstruct();
        break;
    case 3:
        floaty = s_iconFloatyPool.AcquireAndConstruct();
        break;
    case 4:
        floaty = s_actionBarFloatyPool.AcquireAndConstruct();
        break;
    case 5:
        floaty = s_offscreenIndicatorFloatyPool.AcquireAndConstruct();
        break;
    case 6:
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
            floaties.entries.insert(FloatyTree::value_type(s_lastFloatyId, floaty));
        }
        return s_lastFloatyId;
    }
    return 0;
}

// FUNCTION: 0x0063E5B0
void FloatyLayer::Update()
{
    if (!pad_0014)
    {
        return;
    }
    GuiMovie *movie = g_scaleformManager->FindMovie(g_floatyLayerMovieName);
    if (movie == 0)
    {
        return;
    }

    unsigned int count = floaties.entries.size();
    unk20.ReserveIfAboveSize(count);
    unk30.ReserveIfAboveSize(count * 5);
    unk40.ReserveIfAboveSize(count);

    Map<unsigned int, unsigned int> messageCounts;

    {
        Map<unsigned int, Floaty *>::Iterator it;
        for (floaties.Begin(it); !Done(it); MNext(floaties, it))
        {
            Floaty *f = MValue(floaties, it);
            if (f->IsKind(2))
            {
                CGameObject *obj = (CGameObject *)f->targetObject;
                messageCounts.entries[obj->CGameObject_data.Get()]++;
            }
        }

        for (floaties.Begin(it); !Done(it);)
        {
            unsigned int id = MKey(floaties, it);
            Floaty *f = MValue(floaties, it);
            MNext(floaties, it);

            if (!g_floatyBatchCreateIDs.VectorContains(id))
            {
                if (f->poolKind != 0 && f->floatyId > 0 && !f->pendingRemoval)
                {
                    f->Update(g_clientExoApp->worldTimer->GetDeltaSeconds());
                }
                if (f->pendingRemoval)
                {
                    if (f->IsKind(2))
                    {
                        CGameObject *obj = (CGameObject *)f->targetObject;
                        messageCounts.entries[obj->CGameObject_data.Get()]--;
                    }
                    RemoveFloaty(id);
                }
                else
                {
                    unsigned int offset = 0;
                    if (f->IsKind(2))
                    {
                        CGameObject *obj = (CGameObject *)f->targetObject;
                        offset = messageCounts.entries[obj->CGameObject_data.Get()];
                    }
                    if (f->stagePositionChanged || offset != (unsigned int)f->lastStackOffset)
                    {
                        float dist = f->stagePositionAndDistance.z;
                        float distScale = CalcDistanceScale(dist);
                        float nearScale = CalcNearScale(dist);
                        unk20.push_back(id);
                        unk30.push_back(FloatyX(f));
                        unk30.push_back(FloatyY(f));
                        unk30.push_back(dist);
                        unk30.push_back(distScale);
                        unk30.push_back(nearScale);
                        unk40.push_back(*(long *)&offset);
                    }
                    f->lastStackOffset = (int)offset;
                    if (f->IsKind(2))
                    {
                        CGameObject *obj = (CGameObject *)f->targetObject;
                        messageCounts.entries[obj->CGameObject_data.Get()]--;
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
    if (!unk20.empty())
    {
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateIDs", 0, VecData(unk20),
                                                unk20.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Float, "FloatyLayer.BatchUpdatePositionsScalesAlphas", 0,
                                                unk30.GetData(), unk30.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateOffsets", 0, VecData(unk40),
                                                unk40.size(), GFxMovie::SV_Sticky);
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

    unk20.Clear(false);
    unk30.Clear(false);
    unk40.Clear(false);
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
int FloatyLayer::AddMessageFloaty(void *object, void *text, int style, unsigned int colour, float duration)
{
    if (style == 4 && HasDescriptionFloaty(static_cast<CCObject *>(object)))
    {
        return -1;
    }
    if (CountFloatiesOfKind((unsigned int)object, 2) >= 6)
    {
        return -1;
    }
    unsigned int id = AddFloaty(static_cast<CCObject *>(object), 2);
    unsigned int key = id;
    Floaty *f = floaties.FindValue(key);
    if (f != 0)
    {
        f->SetMessage((ECBase::ECString *)text, style, colour, duration);
    }
    else
    {
        id = 0xffffffff;
    }
    return (int)id;
}

// FUNCTION: 0x0063FB80
void FloatyLayer::SignalDamage(CCObject *owner)
{
    FloatyMap::Iterator i;
    unsigned int id;
    for (floaties.Begin(i); i.valid; floaties.Next(i))
    {
        if (floaties.Value(i)->targetObject == owner && floaties.Value(i)->IsKind(5))
        {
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
    Floaty *const &floaty = entry != floaties.entries.end() ? entry->second : floaties.defaultValue;
    floaty->OnSignalDamage(owner);
    _ReadWriteBarrier();
}

// FUNCTION: 0x0063FCF0
void FloatyLayer::ShowFloatyIcon(CCObject *owner, void *icon)
{
    FloatyMap::Iterator i;
    for (floaties.Begin(i); i.valid; floaties.Next(i))
    {
        if (floaties.Value(i)->targetObject == owner && floaties.Value(i)->IsKind(3))
        {
            unsigned int id = floaties.Key(i);
            if (id > 0)
                RemoveFloaty(id);
            break;
        }
    }
    if (!static_cast<const ECBase::ECString *>(icon)->empty())
    {
        unsigned int id = AddFloaty(owner, 3);
        i.it = floaties.entries.find(id);
        Floaty *const &floaty = i.it != floaties.entries.end() ? i.it->second : floaties.defaultValue;
        if (floaty != 0)
            floaty->SetIcon(static_cast<const std::wstring *>(icon));
    }
}

GUI::FloatyPool<StatsFloaty> FloatyLayer::s_statsFloatyPool(12);

GUI::FloatyPool<MessageFloaty> FloatyLayer::s_messageFloatyPool(12);

GUI::FloatyPool<IconFloaty> FloatyLayer::s_iconFloatyPool(5);

GUI::FloatyPool<ActionBarFloaty> FloatyLayer::s_actionBarFloatyPool(5);

GUI::FloatyPool<OffscreenIndicatorFloaty> FloatyLayer::s_offscreenIndicatorFloatyPool(5);

GUI::FloatyPool<DebugWorldSpaceTextFloaty> FloatyLayer::s_debugWorldSpaceTextFloatyPool(2);

// The out-of-line ECDynArray and FloatyPool members this unit instantiates.
namespace GUI
{

// FUNCTION: 0x0063C540 GUI::FloatyPool<StatsFloaty>::Release
template void FloatyPool<StatsFloaty>::Release(void *);
// FUNCTION: 0x0063C660 GUI::FloatyPool<MessageFloaty>::Release
template void FloatyPool<MessageFloaty>::Release(void *);
// FUNCTION: 0x0063C780 GUI::FloatyPool<IconFloaty>::Release
template void FloatyPool<IconFloaty>::Release(void *);
// FUNCTION: 0x0063C8A0 GUI::FloatyPool<ActionBarFloaty>::Release
template void FloatyPool<ActionBarFloaty>::Release(void *);
// FUNCTION: 0x0063C9C0 GUI::FloatyPool<OffscreenIndicatorFloaty>::Release
template void FloatyPool<OffscreenIndicatorFloaty>::Release(void *);
// FUNCTION: 0x0063CAE0 GUI::FloatyPool<DebugWorldSpaceTextFloaty>::Release
template void FloatyPool<DebugWorldSpaceTextFloaty>::Release(void *);

// FUNCTION: 0x0063CC00 GUI::FloatyPool<StatsFloaty>::ReleaseAll
template void FloatyPool<StatsFloaty>::ReleaseAll();
// FUNCTION: 0x0063CC50 GUI::FloatyPool<MessageFloaty>::ReleaseAll
template void FloatyPool<MessageFloaty>::ReleaseAll();
// FUNCTION: 0x0063CCA0 GUI::FloatyPool<IconFloaty>::ReleaseAll
template void FloatyPool<IconFloaty>::ReleaseAll();
// FUNCTION: 0x0063CCF0 GUI::FloatyPool<ActionBarFloaty>::ReleaseAll
template void FloatyPool<ActionBarFloaty>::ReleaseAll();
// FUNCTION: 0x0063CD40 GUI::FloatyPool<OffscreenIndicatorFloaty>::ReleaseAll
template void FloatyPool<OffscreenIndicatorFloaty>::ReleaseAll();
// FUNCTION: 0x0063CD90 GUI::FloatyPool<DebugWorldSpaceTextFloaty>::ReleaseAll
template void FloatyPool<DebugWorldSpaceTextFloaty>::ReleaseAll();

// FUNCTION: 0x0063CEA0 GUI::FloatyPool<StatsFloaty>::~FloatyPool
template FloatyPool<StatsFloaty>::~FloatyPool();
// FUNCTION: 0x0063CF50 GUI::FloatyPool<MessageFloaty>::~FloatyPool
template FloatyPool<MessageFloaty>::~FloatyPool();
// FUNCTION: 0x0063D000 GUI::FloatyPool<IconFloaty>::~FloatyPool
template FloatyPool<IconFloaty>::~FloatyPool();
// FUNCTION: 0x0063D0B0 GUI::FloatyPool<ActionBarFloaty>::~FloatyPool
template FloatyPool<ActionBarFloaty>::~FloatyPool();
// FUNCTION: 0x0063D160 GUI::FloatyPool<OffscreenIndicatorFloaty>::~FloatyPool
template FloatyPool<OffscreenIndicatorFloaty>::~FloatyPool();
// FUNCTION: 0x0063D210 GUI::FloatyPool<DebugWorldSpaceTextFloaty>::~FloatyPool
template FloatyPool<DebugWorldSpaceTextFloaty>::~FloatyPool();

// FUNCTION: 0x0063D340 GUI::FloatyPool<StatsFloaty>::Grow
template bool FloatyPool<StatsFloaty>::Grow(unsigned int);
// FUNCTION: 0x0063D3F0 GUI::FloatyPool<StatsFloaty>::Acquire
template StatsFloaty *FloatyPool<StatsFloaty>::Acquire();
// FUNCTION: 0x0063D4E0 GUI::FloatyPool<MessageFloaty>::Grow
template bool FloatyPool<MessageFloaty>::Grow(unsigned int);
// FUNCTION: 0x0063D590 GUI::FloatyPool<MessageFloaty>::Acquire
template MessageFloaty *FloatyPool<MessageFloaty>::Acquire();
// FUNCTION: 0x0063D680 GUI::FloatyPool<IconFloaty>::Grow
template bool FloatyPool<IconFloaty>::Grow(unsigned int);
// FUNCTION: 0x0063D730 GUI::FloatyPool<IconFloaty>::Acquire
template IconFloaty *FloatyPool<IconFloaty>::Acquire();
// FUNCTION: 0x0063D820 GUI::FloatyPool<ActionBarFloaty>::Grow
template bool FloatyPool<ActionBarFloaty>::Grow(unsigned int);
// FUNCTION: 0x0063D8D0 GUI::FloatyPool<ActionBarFloaty>::Acquire
template ActionBarFloaty *FloatyPool<ActionBarFloaty>::Acquire();
// FUNCTION: 0x0063D9C0 GUI::FloatyPool<OffscreenIndicatorFloaty>::Grow
template bool FloatyPool<OffscreenIndicatorFloaty>::Grow(unsigned int);
// FUNCTION: 0x0063DA70 GUI::FloatyPool<OffscreenIndicatorFloaty>::Acquire
template OffscreenIndicatorFloaty *FloatyPool<OffscreenIndicatorFloaty>::Acquire();
// FUNCTION: 0x0063DC10 GUI::FloatyPool<DebugWorldSpaceTextFloaty>::Acquire
template DebugWorldSpaceTextFloaty *FloatyPool<DebugWorldSpaceTextFloaty>::Acquire();

// FUNCTION: 0x0063DE60 GUI::FloatyPool<StatsFloaty>::FloatyPool
template FloatyPool<StatsFloaty>::FloatyPool(unsigned int);
// FUNCTION: 0x0063DEF0 GUI::FloatyPool<StatsFloaty>::AcquireAndConstruct
template StatsFloaty *FloatyPool<StatsFloaty>::AcquireAndConstruct();
// FUNCTION: 0x0063DF50 GUI::FloatyPool<MessageFloaty>::FloatyPool
template FloatyPool<MessageFloaty>::FloatyPool(unsigned int);
// FUNCTION: 0x0063DFE0 GUI::FloatyPool<MessageFloaty>::AcquireAndConstruct
template MessageFloaty *FloatyPool<MessageFloaty>::AcquireAndConstruct();
// FUNCTION: 0x0063E040 GUI::FloatyPool<IconFloaty>::FloatyPool
template FloatyPool<IconFloaty>::FloatyPool(unsigned int);
// FUNCTION: 0x0063E0D0 GUI::FloatyPool<IconFloaty>::AcquireAndConstruct
template IconFloaty *FloatyPool<IconFloaty>::AcquireAndConstruct();
// FUNCTION: 0x0063E130 GUI::FloatyPool<ActionBarFloaty>::FloatyPool
template FloatyPool<ActionBarFloaty>::FloatyPool(unsigned int);
// FUNCTION: 0x0063E1C0 GUI::FloatyPool<ActionBarFloaty>::AcquireAndConstruct
template ActionBarFloaty *FloatyPool<ActionBarFloaty>::AcquireAndConstruct();
// FUNCTION: 0x0063E220 GUI::FloatyPool<OffscreenIndicatorFloaty>::FloatyPool
template FloatyPool<OffscreenIndicatorFloaty>::FloatyPool(unsigned int);
// FUNCTION: 0x0063E2B0 GUI::FloatyPool<OffscreenIndicatorFloaty>::AcquireAndConstruct
template OffscreenIndicatorFloaty *FloatyPool<OffscreenIndicatorFloaty>::AcquireAndConstruct();
// FUNCTION: 0x0063E310 GUI::FloatyPool<DebugWorldSpaceTextFloaty>::FloatyPool
template FloatyPool<DebugWorldSpaceTextFloaty>::FloatyPool(unsigned int);
// FUNCTION: 0x0063E3A0 GUI::FloatyPool<DebugWorldSpaceTextFloaty>::AcquireAndConstruct
template DebugWorldSpaceTextFloaty *FloatyPool<DebugWorldSpaceTextFloaty>::AcquireAndConstruct();

} // namespace GUI

MapWithDescriptor DAT_00c343c8((LocString()));
MapWithDescriptor DAT_00c34400((LocString()));
MapWithDescriptor DAT_00c34438((LocString()));
MapWithDescriptor DAT_00c34470((LocString()));

// FUNCTION: 0x00AD08D0 `dynamic initializer for 'DAT_00c343c8''
// FUNCTION: 0x00AD0900 `dynamic initializer for 'DAT_00c34400''
// FUNCTION: 0x00AD0930 `dynamic initializer for 'DAT_00c34438''
// FUNCTION: 0x00AD0960 `dynamic initializer for 'DAT_00c34470''
// FUNCTION: 0x00AD6C50 `dynamic atexit destructor for 'DAT_00c343c8''
// FUNCTION: 0x00AD6C60 `dynamic atexit destructor for 'DAT_00c34400''
// FUNCTION: 0x00AD6C70 `dynamic atexit destructor for 'DAT_00c34438''
// FUNCTION: 0x00AD6C80 `dynamic atexit destructor for 'DAT_00c34470''
