#include "PCH/CorePCH.h"
#include "Map.h"
#include "ECBase/ECDynArray.h"

typedef Map<int, ECBase::ECDynArray<int> *> SoundSetMap;

typedef SoundSetMap::Tree::_Mybase SoundSetTree;

template __declspec(noinline) void SoundSetTree::_Erase(_Nodeptr);

template <> void SoundSetMap::ClearMapOfOwnedVectors();

// FUNCTION: 0x005BDF30
template <> void SoundSetMap::ClearMapOfOwnedVectors()
{
    for (Tree::iterator it = entries.begin(); it != entries.end(); ++it)
    {
        delete it->second;
    }
    entries.clear();
}
