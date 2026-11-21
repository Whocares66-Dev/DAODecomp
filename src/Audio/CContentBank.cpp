#include "../../include/EclipsePrivate/CContentBank.h"

struct ECMemory {
    static void __cdecl Free(void* p);
};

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
    tree2._Erase(tree2.head->parent);
}



