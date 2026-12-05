// The original translation unit of the object 0x005234E0..0x00523900 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/ScaleformAtlas.h"
#include "ScaleformAtlasReader.h"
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

typedef stdext::hash_map<ECBase::ECString, GUI::AtlasEntry> AtlasEntryTable;
typedef stdext::_Hmap_traits<ECBase::ECString, GUI::AtlasEntry, AtlasEntryTable::key_compare,
                             AtlasEntryTable::allocator_type, false>
    AtlasEntryTraits;
template <> __forceinline AtlasEntryTraits::_Hmap_traits(const key_compare &) : comp()
{
}

template <>
__forceinline StringMap<GUI::AtlasEntry, ECBase::ECString>::StringMap(GUI::AtlasEntry value)
    : map(Map::key_compare(), Map::allocator_type())
{
    defaultValue = value;
}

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

extern ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateOffscreenTypes;

extern ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateOffscreenXs;

extern ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateOffscreenYs;

typedef Map<unsigned int, Floaty *> FloatyMap;

typedef FloatyMap::Tree FloatyTree;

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

template __declspec(noinline) unsigned int &std::map<unsigned int, unsigned int>::operator[](
    const unsigned int &_Keyval);

// The map walk through an "at end" predicate (negated at every use), and the
// array data through a negated "is empty" predicate: same bytes as the plain
// tests, but the forms the original's register choices need.

// From src/GUI/0x005234E0_GUI_ScaleformAtlas_LoadAtlasFile.cpp
// FUNCTION: 0x005234E0
bool GUI::ScaleformAtlas::LoadAtlasFile(const ECBase::ECString &xmlName)
{
    ScaleformAtlasReader reader(const_cast<ECBase::ECString *>(&xmlName), this, &textureNames);
    bool result = reader.ParseAtlas();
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

// FUNCTION: 0x00523690 stdext::_Hash<GUI::AtlasEntry>::_Hash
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
