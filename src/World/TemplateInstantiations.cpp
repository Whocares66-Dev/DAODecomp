#include "Map.h"
#include <string>

template <> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::basic_string();

namespace stdext
{
template <class K, class V> struct hash_map
{
    unsigned int erase(unsigned int *key);
};
} // namespace stdext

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

class WorldDatabase : public stdext::hash_map<unsigned int, int>
{
  public:
    WorldDatabase();
    static void *CreateInstance();
    void ReleaseObjectRef(GameObject **slot);

  private:
    char pad0[0x3c];
};

namespace ECBase
{
template <class T> struct ECStaticArray
{
    static T s_default;
};
} // namespace ECBase

class IRoomLayout
{
  public:
    void BuildVisibilityMasks(void *chunkManager);
};

namespace EC
{
class ChunkManager
{
  public:
    void BuildRoomMasks();
    char pad0[0x424];
    IRoomLayout **roomLayouts;
    int roomLayoutCount;
};
} // namespace EC

template <> IRoomLayout *ECBase::ECStaticArray<IRoomLayout *>::s_default;

class CCItem;
namespace GraphicsStructures
{
class Object;
}
extern "C" void __cdecl _invalid_parameter_noinfo(void);
namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    T *m_first;
    T *m_last;
    T *m_end;
    static T s_default;
    __forceinline unsigned int size() const
    {
        return m_first == 0 ? 0 : (unsigned int)(m_last - m_first);
    }
    __forceinline T &at(unsigned int i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return *(m_first + i);
    }
    __forceinline T &operator[](unsigned int i)
    {
        if (i < size())
            return at(i);
        return s_default;
    }
};
} // namespace ECBase
namespace EC
{
class CExteriorChunk
{
  public:
    int pad0[0x2ac / 4];
    ECBase::ECDynArray<GraphicsStructures::Object *> sceneObjects;
    void *GetSceneObject(unsigned int index);
};
} // namespace EC

namespace Core
{
struct Vector
{
    template <class T> void VectorRemoveValue(void *value);
};
} // namespace Core

class CCArea
{
  public:
    char pad0[0x680];
    Core::Vector mobileObjectIds;
    void RemoveFromMobileObjectList(unsigned int id);
};

// From src/World/0x004D6840_WorldDatabase_ReleaseObjectRef.cpp
// FUNCTION: 0x004D6840
void WorldDatabase::ReleaseObjectRef(GameObject **slot)
{
    if (*slot != 0)
    {
        unsigned int count = (*slot)->GetRefCount();
        if (count > 1)
        {
            (*slot)->Release();
            return;
        }
        unsigned int id = (*slot)->GetId();
        this->erase(&id);
        if (*slot != 0)
        {
            (*slot)->Delete(1);
        }
        *slot = 0;
    }
}

// From src/World/0x005C87F0_EC_ChunkManager_BuildRoomMasks.cpp
// FUNCTION: 0x005C87F0
void EC::ChunkManager::BuildRoomMasks()
{
    int n = roomLayoutCount;
    for (unsigned int i = 0; (int)i < n; ++i)
    {
        IRoomLayout **slot;
        if (i >= (unsigned int)roomLayoutCount)
            slot = &ECBase::ECStaticArray<IRoomLayout *>::s_default;
        else
            slot = &roomLayouts[i];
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
    mobileObjectIds.VectorRemoveValue<void *>(&id);
}

// From src/World/0x00686080_Map_Map.cpp
// FUNCTION: 0x00686080 Map<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t>>,float>::Map
template Map<std::wstring, float>::Map(float);
