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

template <> void std::vector<int>::_Tidy();
template <> void std::vector<void *>::_Tidy();
template <> void SoundSetTree::_Erase(_Nodeptr);

template <> ECBase::ECDynArray<Math::Float4>::ECDynArray(const FloatArray &);
template <> ECBase::ECDynArray<Math::Float4>::ECDynArray(unsigned int);
template <> FloatArray &ECBase::ECDynArray<Math::Float4>::operator=(const FloatArray &);

// Keep hinted insert out of line under the real tree specialization.
// FUNCTION: 0x00502060 std::_Tree<std::_Tmap_traits<unsigned int,ECBase::ECDynArray<Math::Float4>>>::insert
template __declspec(noinline) FloatArrayTree::iterator FloatArrayTree::insert(FloatArrayTree::iterator,
                                                                              const FloatArrayTree::value_type &);

template __forceinline FloatArray &FloatArrayMap::Tree::operator[](const unsigned int &);

// FUNCTION: 0x00502610
template <> FloatArray &FloatArrayMap::operator[](const unsigned int &key)
{
    return entries[key];
}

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

// FUNCTION: 0x0051F4F0
template <> void *&Map<unsigned int, void *>::FindValue(const unsigned int &key)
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

// FUNCTION: 0x005D0B10
template <> EC::RoomBounds &Map<int, EC::RoomBounds>::FindValue(const int &key)
{
    Tree::iterator found;
    found = entries.find(key);
    return found != entries.end() ? found->second : defaultValue;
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
// FUNCTION: 0x007BD6C0 Map<unsigned int,RefHandle>::Map
template HandleMap::Map(RefHandle);

// FUNCTION: 0x007BD920
template <> bool HandleMap::Insert(const unsigned int &key, const RefHandle &value)
{
    return entries.insert(Tree::value_type(key, value)).second;
}

// From src/Core/0x007B49D0_Map_GetOrDefault.cpp
// FUNCTION: 0x007B49D0
template <> RefHandle &HandleMap::GetOrDefault(const unsigned int &key)
{
    Tree::iterator found;
    found = entries.find(key);
    return found != entries.end() ? found->second : defaultValue;
}

#include "GUI/ScaleformTokenObserver.h"
typedef Map<unsigned int, void *>::Tree ObserverMap;
template <> void ObserverMap::_Mybase::_Erase(_Nodeptr);

// FUNCTION: 0x00519230
template <> void Map<unsigned int, void *>::DeleteValues()
{
    for (Tree::iterator it = entries.begin(); it != entries.end(); ++it)
        delete static_cast<GUI::ScaleformTokenObserver *>(it->second);
    entries.clear();
}

// FUNCTION: 0x007BBC70 std::_Tree<std::_Tmap_traits<unsigned int,RefHandle>>::erase
template __declspec(noinline) HandleMap::Tree::_Mybase::iterator HandleMap::Tree::_Mybase::erase(
    HandleMap::Tree::iterator, HandleMap::Tree::iterator);

// FUNCTION: 0x007BD760 Map<unsigned int,RefHandle>::~Map
template void std::_Destroy<HandleMap>(HandleMap *);

typedef ECBase::ECDynArray<unsigned int> RoomDoorIds;
// The tree and array calls in this constructor are out of line.
template <> RoomDoorIds::ECDynArray(unsigned int);
template <> RoomDoorIds &RoomDoorIds::operator=(const RoomDoorIds &);
template <> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();
template <> inline RoomDoorIds::~ECDynArray()
{
}

#include "RoomDoorMap.h"
typedef RoomDoorMap::Base RoomDoorMapStorage;
typedef RoomDoorMapStorage::Tree::_Mybase RoomDoorTree;
template <> RoomDoorTree::_Nodeptr RoomDoorTree::_Buynode();
template <> void RoomDoorTree::_Tidy();

// The room-door map leaves the default key untouched.
// FUNCTION: 0x006889D0 Map<RoomDoorKey,ECBase::ECDynArray<unsigned int>>::Map
template RoomDoorMapStorage::Map(RoomDoorIds);

namespace Gff4
{
class Block;
}
typedef Map<unsigned int, Gff4::Block *> BlockMapStorage;
typedef BlockMapStorage::Tree::_Mybase BlockTree;
template <> BlockTree::_Nodeptr BlockTree::_Buynode();

// FUNCTION: 0x004DC000 Map<unsigned int,Gff4::Block*>::Map
template BlockMapStorage::Map(Gff4::Block *);
