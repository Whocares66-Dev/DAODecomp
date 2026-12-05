#include "PCH/CorePCH.h"
#include "Map.h"
#include "EC/RoomBounds.h"
#include "ECBase/ECDynArray.h"
#include "Math/Float4.h"
#include "RefHandle.h"

typedef Map<unsigned int, RefHandle> HandleMap;

typedef ECBase::ECDynArray<Math::Float4> FloatArray;

typedef std::map<unsigned int, FloatArray>::_Mybase FloatArrayTree;

typedef Map<unsigned int, FloatArray> FloatArrayMap;

typedef Map<int, ECBase::ECDynArray<int> *> SoundSetMap;

typedef Map<int, ECBase::ECDynArray<void *> *> TeamMap;

typedef SoundSetMap::Tree::_Mybase SoundSetTree;

template __declspec(noinline) void SoundSetTree::_Erase(_Nodeptr);

template <> bool HandleMap::Insert(const unsigned int &key, const RefHandle &value);

template <> RefHandle &HandleMap::GetOrDefault(const unsigned int &key);

template <> void TeamMap::MapEraseDeleteVector(const int &key);

template <> void SoundSetMap::ClearMapOfOwnedVectors();

template <> void *&Map<unsigned int, void *>::FindValue(const unsigned int &key);

template <> FloatArray &FloatArrayMap::operator[](const unsigned int &key);

template <> HandleMap::Iterator HandleMap::Find(const unsigned int &key);

#include "GUI/ScaleformTokenObserver.h"

template <> void Map<unsigned int, GUI::ScaleformTokenObserver *>::DeleteValues();

typedef ECBase::ECDynArray<unsigned int> RoomDoorIds;

template <> inline RoomDoorIds::~ECDynArray()
{
}

#include "RoomDoorMap.h"

namespace Gff4
{
class Block;

} // namespace Gff4
typedef Map<unsigned int, Gff4::Block *> BlockMapStorage;

typedef BlockMapStorage::Tree::_Mybase BlockTree;

template <> BlockTree::_Nodeptr BlockTree::_Buynode();

// FUNCTION: 0x004DC000 Map<unsigned int,Gff4::Block*>::Map
template BlockMapStorage::Map(Gff4::Block *);

template __forceinline FloatArray &FloatArrayMap::Tree::operator[](const unsigned int &);

// FUNCTION: 0x004FF0E0
template <> HandleMap::Iterator HandleMap::Find(const unsigned int &key)
{
    Iterator result;
    Tree::iterator found = entries.find(key);
    if (found != entries.end())
    {
        result.valid = true;
        result.it = found;
    }
    return result;
}

// FUNCTION: 0x005016E0 std::_Tree::_Buynode
template FloatArrayTree::_Nodeptr FloatArrayTree::_Buynode(FloatArrayTree::_Nodeptr, FloatArrayTree::_Nodeptr,
                                                           FloatArrayTree::_Nodeptr, const FloatArrayTree::value_type &,
                                                           char);

// FUNCTION: 0x00501790 std::_Tree::_Copy
template FloatArrayTree::_Nodeptr FloatArrayTree::_Copy(FloatArrayTree::_Nodeptr, FloatArrayTree::_Nodeptr);

// FUNCTION: 0x00501D00 std::_Tree::_Copy
template void FloatArrayTree::_Copy(const FloatArrayTree &);

// FUNCTION: 0x00501F00 Map::Map
template Map<unsigned int, FloatArray>::Map(FloatArray);

// From src/Core/0x00501FA0_Map_Map.cpp: the implicit destructor, through
// std::_Destroy as for Map<unsigned int,RefHandle> below
// FUNCTION: 0x00501FA0 Map<unsigned int,ECBase::ECDynArray<Math::Float4>>::~Map
template void std::_Destroy<Map<unsigned int, FloatArray> >(Map<unsigned int, FloatArray> *);

// Keep hinted insert out of line under the real tree specialization.
// FUNCTION: 0x00502060 std::_Tree<std::_Tmap_traits<unsigned int,ECBase::ECDynArray<Math::Float4>>>::insert
template __declspec(noinline) FloatArrayTree::iterator FloatArrayTree::insert(FloatArrayTree::iterator,
                                                                              const FloatArrayTree::value_type &);

// FUNCTION: 0x00502610
template <> FloatArray &FloatArrayMap::operator[](const unsigned int &key)
{
    return entries[key];
}

extern __declspec(selectany) void *&(Map<unsigned int, void *>::*const g_emit_UIntPtrMap_FindValue)(
    const unsigned int &) = &Map<unsigned int, void *>::FindValue;

// FUNCTION: 0x00519230
template <> void Map<unsigned int, GUI::ScaleformTokenObserver *>::DeleteValues()
{
    for (Tree::iterator it = entries.begin(); it != entries.end(); ++it)
        delete it->second;
    entries.clear();
}

// FUNCTION: 0x0051F4F0
template <> inline __declspec(noinline) void *&Map<unsigned int, void *>::FindValue(const unsigned int &key)
{
    Tree::iterator found;
    found = entries.find(key);
    return found != entries.end() ? found->second : defaultValue;
}

// FUNCTION: 0x005BDF30
template <> void SoundSetMap::ClearMapOfOwnedVectors()
{
    for (Tree::iterator it = entries.begin(); it != entries.end(); ++it)
    {
        delete it->second;
    }
    entries.clear();
}

// FUNCTION: 0x00680DE0
template <> void TeamMap::MapEraseDeleteVector(const int &key)
{
    Tree::iterator found;
    found = entries.find(key);
    if (found != entries.end())
    {
        delete found->second;
        entries.erase(found);
    }
}

// From src/Core/0x007BD6C0_Map_Map.cpp
// RefHandle's default constructor inline here (push 0; SynchSafePointer's
// constructor 0x00534A70); its out-of-line copy is 0x00812E80.
inline RefHandle::RefHandle() : Multithreading::SynchSafePointer<void>(0)
{
}

typedef RoomDoorMap RoomDoorMapStorage;

// The room-door map leaves the default key untouched.
// FUNCTION: 0x006889D0 Map<RoomDoorKey,ECBase::ECDynArray<unsigned int>>::Map
template RoomDoorMapStorage::Map(RoomDoorIds);

typedef Map<unsigned int, GUI::ScaleformTokenObserver *>::Tree ObserverMap;

// From src/Core/0x007B49D0_Map_GetOrDefault.cpp
// FUNCTION: 0x007B49D0
template <> RefHandle &HandleMap::GetOrDefault(const unsigned int &key)
{
    Tree::iterator found;
    found = entries.find(key);
    return found != entries.end() ? found->second : defaultValue;
}

// FUNCTION: 0x007BBC70 std::_Tree<std::_Tmap_traits<unsigned int,RefHandle>>::erase
template
    __declspec(noinline) HandleMap::Tree::_Mybase::iterator HandleMap::Tree::_Mybase::erase(HandleMap::Tree::iterator,
                                                                                            HandleMap::Tree::iterator);

// FUNCTION: 0x007BD6C0 Map<unsigned int,RefHandle>::Map
template HandleMap::Map(RefHandle);

typedef RoomDoorMapStorage::Tree::_Mybase RoomDoorTree;

// FUNCTION: 0x007BD760 Map<unsigned int,RefHandle>::~Map
template void std::_Destroy<HandleMap>(HandleMap *);

// FUNCTION: 0x007BD920
template <> bool HandleMap::Insert(const unsigned int &key, const RefHandle &value)
{
    return entries.insert(Tree::value_type(key, value)).second;
}

template __declspec(noinline) std::vector<unsigned int>::~vector();

template __declspec(noinline) void ObserverMap::_Mybase::_Erase(_Nodeptr);
