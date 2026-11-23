#include "EclipsePrivate/CContentBank.h"

typedef EclipsePrivate::ContentBankMap<std::vector<void*>*>::_Mybase OwnedVectorTree;
typedef EclipsePrivate::ContentBankMap<int>::_Mybase IntTree;

template<> OwnedVectorTree::_Nodeptr OwnedVectorTree::_Buynode();
template<> IntTree::_Nodeptr IntTree::_Buynode();
template<> OwnedVectorTree::iterator OwnedVectorTree::erase(iterator, iterator);
template<> IntTree::iterator IntTree::erase(iterator, iterator);
template<> void IntTree::_Erase(_Nodeptr);

namespace Core {
template<class T> void __fastcall ClearMapOfOwnedVectors(T* map);
}

// From src/Audio/0x005BDFD0_EclipsePrivate_CContentBank_CContentBank.cpp
// FUNCTION: 0x005BDFD0
EclipsePrivate::CContentBank::CContentBank()
{
    unk20 = 1;
}

// From src/Audio/0x005BE080_EclipsePrivate_CContentBank_CContentBank.cpp
// FUNCTION: 0x005BE080
EclipsePrivate::CContentBank::~CContentBank()
{
    unk20--;
    Core::ClearMapOfOwnedVectors(&tree1);
    tree2.clear();
}
