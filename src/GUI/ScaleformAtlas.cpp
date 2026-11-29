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

// FUNCTION: 0x00523710 DefaultHashMap<ECBase::ECString,GUI::AtlasEntry>::DefaultHashMap
template <>
DefaultHashMap<ECBase::ECString, GUI::AtlasEntry>::DefaultHashMap(GUI::AtlasEntry value)
    : StringMap<GUI::AtlasEntry, ECBase::ECString>(value)
{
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
