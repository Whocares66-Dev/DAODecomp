#include "Map.h"
#include "ECBase/ECDynArray.h"
#include "Math/Float4.h"
#include "RefHandle.h"

typedef Map<unsigned int, RefHandle> HandleMap;
typedef ECBase::ECDynArray<Math::Float4> FloatArray;
typedef std::map<unsigned int, FloatArray>::_Mybase FloatArrayTree;

template<> ECBase::ECDynArray<Math::Float4>::ECDynArray(const FloatArray&);
template<> ECBase::ECDynArray<Math::Float4>::ECDynArray(unsigned int);
template<> FloatArray& ECBase::ECDynArray<Math::Float4>::operator=(const FloatArray&);

// FUNCTION: 0x004FF0E0
template<>
HandleMap::Iterator HandleMap::Find(const unsigned int& key)
{
    Iterator result;
    Tree::iterator found = entries.find(key);
    if (found != entries.end()) {
        result.valid = true;
        result.it = found;
    }
    return result;
}

// FUNCTION: 0x005016E0 std::_Tree::_Buynode
template FloatArrayTree::_Nodeptr FloatArrayTree::_Buynode(
    FloatArrayTree::_Nodeptr, FloatArrayTree::_Nodeptr, FloatArrayTree::_Nodeptr,
    const FloatArrayTree::value_type&, char);

// FUNCTION: 0x00501790 std::_Tree::_Copy
template FloatArrayTree::_Nodeptr FloatArrayTree::_Copy(FloatArrayTree::_Nodeptr, FloatArrayTree::_Nodeptr);

// FUNCTION: 0x00501D00 std::_Tree::_Copy
template void FloatArrayTree::_Copy(const FloatArrayTree&);

// FUNCTION: 0x00501F00 Map::Map
template Map<unsigned int, FloatArray>::Map(FloatArray);

// FUNCTION: 0x007BD920
template<>
bool HandleMap::Insert(const unsigned int& key, const RefHandle& value)
{
    return entries.insert(Tree::value_type(key, value)).second;
}
