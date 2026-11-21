#include "../../include/GUI/ScaleformAtlas.h"

class ScaleformAtlasReader {
public:
    char pad0[0x4c];
    ScaleformAtlasReader(void* xmlName, void* atlasTable, void* textureNames);
    bool FUN_00442940();
    ~ScaleformAtlasReader();
};

__forceinline Pair MakePair(void* a, void* b) { Pair p; p.second = b; p.first = a; return p; }

// From src/GUI/0x005234E0_GUI_ScaleformAtlas_LoadAtlasFile.cpp
// FUNCTION: 0x005234E0
bool GUI::ScaleformAtlas::LoadAtlasFile(void* xmlName)
{
    ScaleformAtlasReader reader(xmlName, this, &textureNames);
    bool result = reader.FUN_00442940();
    return result;
}

// From src/GUI/0x00523570_GUI_ScaleformAtlas_GetTextureNames.cpp
// FUNCTION: 0x00523570
int* GUI::ScaleformAtlas::GetTextureNames()
{
    return (int*)&textureNames;
}

// From src/GUI/0x00523580_GUI_ScaleformAtlas_Find.cpp
// FUNCTION: 0x00523580
AtlasInfo GUI::ScaleformAtlas::Find(std::wstring* name)
{
    ::AtlasEntry* e = entries.FindOrDefault(name);
    AtlasInfo r;
    if (e->index != -1) {
        r.texture = *textureNames.VectorAtOrEmpty(e->index);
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
GUI::ScaleformAtlas::ScaleformAtlas()
    : entries(GUI::AtlasKey(-1, 0.0f, 0.0f, 0.0f, 0.0f)), textureNames(0)
{
}

// From src/GUI/0x00523830_GUI_ScaleformAtlas_Clear.cpp
// FUNCTION: 0x00523830
void GUI::ScaleformAtlas::Clear()
{

    std::list<int>* l = (std::list<int>*)((char*)&this->entries + 4);
    l->clear();
    Pair key = MakePair(l, l->listHead);
    ((HashTable*)((char*)this + 0x10))->FUN_00519860(9, &key);
    *(int*)((char*)this + 0x20) = 1;
    *(int*)((char*)this + 0x24) = 1;
    ((ECBase::ECDynArray<std::wstring>*)&this->textureNames)->Clear(false);
}

