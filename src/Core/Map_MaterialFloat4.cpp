#include "PCH/CorePCH.h"
#include "Map.h"
#include "ECBase/ECDynArray.h"
#include "Math/Float4.h"

typedef ECBase::ECDynArray<Math::Float4> FloatArray;

typedef std::map<unsigned int, FloatArray>::_Mybase FloatArrayTree;

typedef Map<unsigned int, FloatArray> FloatArrayMap;

template <> FloatArray &FloatArrayMap::operator[](const unsigned int &key);

template __forceinline FloatArray &FloatArrayMap::Tree::operator[](const unsigned int &);

// FUNCTION: 0x005016E0 std::_Tree::_Buynode
template FloatArrayTree::_Nodeptr FloatArrayTree::_Buynode(FloatArrayTree::_Nodeptr, FloatArrayTree::_Nodeptr,
                                                           FloatArrayTree::_Nodeptr, const FloatArrayTree::value_type &,
                                                           char);

// FUNCTION: 0x00501790 std::_Tree::_Copy
template FloatArrayTree::_Nodeptr FloatArrayTree::_Copy(FloatArrayTree::_Nodeptr, FloatArrayTree::_Nodeptr);

// FUNCTION: 0x00501CC0 std::_Tree<>::_Tidy

// FUNCTION: 0x00501D00 std::_Tree::_Copy
template void FloatArrayTree::_Copy(const FloatArrayTree &);

// FUNCTION: 0x00501F00 Map::Map
template Map<unsigned int, FloatArray>::Map(FloatArray);

// From src/Core/0x00501FA0_Map_Map.cpp: the implicit destructor, through std::_Destroy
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

// FUNCTION: 0x005026F0 Map::operator=
template FloatArrayMap &FloatArrayMap::operator=(const FloatArrayMap &);
