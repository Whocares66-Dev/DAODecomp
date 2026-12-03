#include "EclipsePrivate/CContentBank.h"

typedef Map<int, ECBase::ECDynArray<int> *>::Tree OwnedVectorTree;
typedef Map<int, int>::Tree IntTree;

template __declspec(noinline) OwnedVectorTree::iterator OwnedVectorTree::_Mybase::erase(iterator, iterator);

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

// the exe folds this trivial body with Stub::ReturnFalse_12 (0x004137D0)
bool EclipsePrivate::CContentBank::GetGroupProperty(ECBase::ECString *,ECBase::ECString *,int *)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool EclipsePrivate::CContentBank::Load()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool EclipsePrivate::CContentBank::Precache(bool)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool EclipsePrivate::CContentBank::PrecacheGroup(ECBase::ECString *,bool)
{
    return 0;
}
