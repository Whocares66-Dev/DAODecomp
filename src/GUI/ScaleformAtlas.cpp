#include "PCH/GUIPCH.h"
#include "GUI/ScaleformAtlas.h"
#include "ScaleformAtlasReader.h"

typedef stdext::hash_map<ECBase::ECString, GUI::AtlasEntry> AtlasEntryTable;

typedef stdext::_Hmap_traits<ECBase::ECString, GUI::AtlasEntry, AtlasEntryTable::key_compare,
                             AtlasEntryTable::allocator_type, false>
    AtlasEntryTraits;

template <> __forceinline AtlasEntryTraits::_Hmap_traits(const key_compare &) : comp()
{
}

template <> StringMap<GUI::AtlasEntry, ECBase::ECString>::StringMap(GUI::AtlasEntry value);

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
// FUNCTION: 0x00523710 StringMap<GUI::AtlasEntry,ECBase::ECString>::StringMap
template <>
StringMap<GUI::AtlasEntry, ECBase::ECString>::StringMap(GUI::AtlasEntry value)
    : map(Map::key_compare(), Map::allocator_type())
{
    defaultValue = value;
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
