#include "EclipsePrivate/CContentBank.h"

typedef Map<int, ECBase::ECDynArray<int> *>::Tree OwnedVectorTree;
typedef Map<int, int>::Tree IntTree;

template <> OwnedVectorTree::_Nodeptr OwnedVectorTree::_Buynode();
template <> IntTree::_Nodeptr IntTree::_Buynode();
template __declspec(noinline) OwnedVectorTree::iterator OwnedVectorTree::_Mybase::erase(iterator, iterator);
template <> IntTree::iterator IntTree::erase(iterator, iterator);
template <> void IntTree::_Erase(_Nodeptr);

namespace Core
{
template <class T> void __fastcall ClearMapOfOwnedVectors(T *map);
}

// FUNCTION: 0x005BDFD0
EclipsePrivate::CContentBank::CContentBank()
{
    users = 1;
}

// FUNCTION: 0x005BE080
EclipsePrivate::CContentBank::~CContentBank()
{
    users--;
    Core::ClearMapOfOwnedVectors(&soundSets);
    lastPlayed.entries.clear();
}
