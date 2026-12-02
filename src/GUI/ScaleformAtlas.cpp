// The original translation unit of the object 0x005234E0..0x00523900 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/ScaleformAtlas.h"
#include "ScaleformAtlasReader.h"

template <>
__declspec(noinline) stdext::hash_map<ECBase::ECString, GUI::AtlasEntry>::hash_map(const key_compare &compare,
                                                                                   const allocator_type &allocator)
    : _Mybase(compare, allocator)
{
}

template <>
__forceinline StringMap<GUI::AtlasEntry, ECBase::ECString>::StringMap(GUI::AtlasEntry value)
    : map(Map::key_compare(), Map::allocator_type())
{
    defaultValue = value;
}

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
#include "GFxMovieView.h"
#include "CClientExoApp.h"
#include "CGameObject.h"
#include "EC/WorldTimer.h"

namespace Math
{
float __stdcall Lerp(float a, float b, float t);

float __stdcall InverseLerp(float a, float b, float c);

} // namespace Math

extern Eclipse::IGraphicsInternal *g_graphics;

extern GUI::ScaleformManager *g_scaleformManager;

extern ECBase::ECString g_floatyLayerMovieName;

extern CClientExoApp *g_clientExoApp;

ECBase::ECDynArray<unsigned int> g_floatyBatchCreateIDs(0);

ECBase::ECDynArray<int> g_floatyBatchCreateSymbolIDs(0);

ECBase::ECDynArray<unsigned int> g_floatyBatchDestroyIDs(0);

ECBase::ECDynArray<unsigned int> g_floatyBatchShowIDs(0);

ECBase::ECDynArray<unsigned int> g_floatyBatchHideIDs(0);

ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateMessageIDs(0);

ECBase::ECDynArray<ECBase::ECString> g_floatyBatchUpdateMessageStrings(0);

ECBase::ECDynArray<int> g_floatyBatchUpdateMessageStyles(0);

ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateMessageColours(0);

ECBase::ECDynArray<float> g_floatyBatchUpdateMessageDurations(0);

ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateStatsIDs(0);

ECBase::ECDynArray<int> g_floatyBatchUpdateStatsFlags(0);

ECBase::ECDynArray<ECBase::ECString> g_floatyBatchUpdateStatsNames(0);

ECBase::ECDynArray<int> g_floatyBatchUpdateStatsCurrentHealths(0);

ECBase::ECDynArray<int> g_floatyBatchUpdateStatsTotalHealths(0);

ECBase::ECDynArray<int> g_floatyBatchUpdateStatsRanks(0);

ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateIconIDs(0);

ECBase::ECDynArray<ECBase::ECString> g_floatyBatchUpdateIconNames(0);

ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateOffscreenIDs(0);

ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateOffscreenTypes(0);

ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateOffscreenXs(0);

ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateOffscreenYs(0);

typedef Map<unsigned int, Floaty *> FloatyMap;

typedef FloatyMap::Tree FloatyTree;

// The executable calls these map operations out of line.
template <> Floaty *&FloatyMap::FindValue(const unsigned int &);

template <> FloatyTree::iterator FloatyTree::find(const key_type &);

template <> FloatyTree::size_type FloatyTree::erase(const key_type &);

template <> std::pair<FloatyTree::iterator, bool> FloatyTree::insert(const value_type &);

template <> inline __declspec(noinline) bool std::vector<unsigned int>::empty() const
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

template __declspec(noinline) void std::vector<const wchar_t *>::_Tidy();

template __declspec(noinline) unsigned int &std::map<unsigned int, unsigned int>::operator[](
    const unsigned int &_Keyval);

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

// Out of line in the exe (0x004072E0: std::vector<std::wstring>::~vector /
// _Tidy).
template <> void std::vector<ECBase::ECString>::_Tidy();

// From src/GUI/0x005234E0_GUI_ScaleformAtlas_LoadAtlasFile.cpp
// FUNCTION: 0x005234E0
bool GUI::ScaleformAtlas::LoadAtlasFile(const ECBase::ECString &xmlName)
{
    ScaleformAtlasReader reader(const_cast<ECBase::ECString *>(&xmlName), this, &textureNames);
    bool result = reader.Parse();
    return result;
}

// From src/GUI/0x00523570_GUI_ScaleformAtlas_GetTextureNames.cpp
// FUNCTION: 0x00523570
ECBase::ECDynArray<ECBase::ECString> *GUI::ScaleformAtlas::GetTextureNames()
{
    return &textureNames;
}

// From src/GUI/0x00523580_GUI_ScaleformAtlas_Find.cpp
// FUNCTION: 0x00523580
GUI::AtlasInfo GUI::ScaleformAtlas::Find(const ECBase::ECString &name)
{
    AtlasEntry *e = entries.FindOrDefault(name);
    AtlasInfo r;
    if (e->index != -1)
    {
        r.texture = *static_cast<ECBase::ECString *>(textureNames.At(e->index));
        r.u0 = e->u0;
        r.v0 = e->v0;
        r.u1 = e->u1;
        r.v1 = e->v1;
    }
    return r;
}

// From src/GUI/0x00523630_GUI_ScaleformAtlas_ScaleformAtlas.cpp
// FUNCTION: 0x00523630
GUI::ScaleformAtlas::~ScaleformAtlas()
{
}

// FUNCTION: 0x00523710 DefaultHashMap<ECBase::ECString,GUI::AtlasEntry>::DefaultHashMap
template <>
DefaultHashMap<ECBase::ECString, GUI::AtlasEntry>::DefaultHashMap(GUI::AtlasEntry value)
    : StringMap<GUI::AtlasEntry, ECBase::ECString>(value)
{
}

// From src/GUI/0x005237A0_GUI_ScaleformAtlas_ScaleformAtlas.cpp
// FUNCTION: 0x005237A0
GUI::ScaleformAtlas::ScaleformAtlas() : entries(AtlasEntry(-1, 0.0f, 0.0f, 0.0f, 0.0f)), textureNames(0)
{
}

// From src/GUI/0x00523830_GUI_ScaleformAtlas_Clear.cpp
// FUNCTION: 0x00523830
void GUI::ScaleformAtlas::Clear()
{
    entries.map.clear();
    textureNames.Clear(false);
}

// From src/GUI/0x00523880_FloatyLayer_Get.cpp
// FUNCTION: 0x00523880
FloatyLayer *FloatyLayer::Get()
{
    static FloatyLayer *s_instance;
    if (s_instance == 0)
    {
        FloatyLayer *p = new FloatyLayer();
        s_instance = p;
    }
    return s_instance;
}

GUI::FloatyPool<StatsFloaty> FloatyLayer::s_statsFloatyPool(12);

GUI::FloatyPool<MessageFloaty> FloatyLayer::s_messageFloatyPool(12);

GUI::FloatyPool<IconFloaty> FloatyLayer::s_iconFloatyPool(5);

GUI::FloatyPool<ActionBarFloaty> FloatyLayer::s_actionBarFloatyPool(5);

GUI::FloatyPool<OffscreenIndicatorFloaty> FloatyLayer::s_offscreenIndicatorFloatyPool(5);

GUI::FloatyPool<DebugWorldSpaceTextFloaty> FloatyLayer::s_debugWorldSpaceTextFloatyPool(2);
