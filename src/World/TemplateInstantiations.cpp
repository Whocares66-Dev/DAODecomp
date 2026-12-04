#include "Map.h"
#include "WStringMap.h"
#include <string>
#include "WorldDatabase.h"
#include "IAreaLayout.h"
#include "EC/ChunkManager.h"
#include "EC/CExteriorChunk.h"
#include "FixedArray.h"
#include "Core/Vector.h"
#include "CCArea.h"

template <> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::basic_string();

class GameObject
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void Release();
    virtual unsigned int GetRefCount();
    virtual void Delete(int flags);
    virtual unsigned int GetId();
};

// From src/World/0x005C87F0_EC_ChunkManager_BuildRoomMasks.cpp
// FUNCTION: 0x005C87F0
void EC::ChunkManager::BuildRoomMasks()
{
    int n = rooms.count;
    for (unsigned int i = 0; (int)i < n; ++i)
    {
        IRoomLayout **slot = &reinterpret_cast<FixedArray<IRoomLayout *> &>(rooms)[i];
        if (*slot)
            (*slot)->BuildVisibilityMasks(this);
    }
}

// From src/World/0x005CE3D0_EC_CExteriorChunk_GetSceneObject.cpp
// FUNCTION: 0x005CE3D0
void *EC::CExteriorChunk::GetSceneObject(unsigned int index)
{
    return sceneObjects[index];
}

// From src/World/0x0067FBF0_CCArea_RemoveFromMobileObjectList.cpp
// FUNCTION: 0x0067FBF0
void CCArea::RemoveFromMobileObjectList(unsigned int id)
{
    reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(&creatures)->RemoveValue(id);
}

// From src/World/0x00686080_Map_Map.cpp
// FUNCTION: 0x00686080 WStringMap<float>::WStringMap
template <> inline __declspec(noinline) WStringMap<float>::WStringMap(float value)
{
    defaultValue = value;
}

void EmitWorldTemplateInstantiations(void *p)
{
    new (p) WStringMap<float>(0.0f);
}
