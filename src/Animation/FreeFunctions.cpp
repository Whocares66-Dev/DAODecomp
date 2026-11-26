#include "ECBase/ECDynArray.h"
#include <string>
#include <vector>
#include <algorithm>

// From src/Animation/0x00569410_Vec16_AtOrDefault.cpp
namespace SmartData {
struct Attribute {
    int pad[4];
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();



// FUNCTION: 0x00569410
void* ECBase::ECDynArray<SmartData::Attribute>::GetAt(unsigned int index)
{
    return index < size() ? &(*this)[index] : &s_default;
}

// From src/Animation/0x006EEB10_Vector_RemoveValue.cpp
// Candidate for 0x006EEB10 Vector_RemoveValue.


// FUNCTION: 0x006EEB10
void __fastcall Vector_RemoveValue(std::vector<std::wstring>* self, int, const std::wstring* value)
{
    self->erase(std::remove(self->begin(), self->end(), *value), self->end());
}

// From src/Animation/0x00AD8BE0_FacialAnimationManager_Instance_atexit.cpp
// Candidate for 0x00AD8BE0 FacialAnimationManager_Instance_atexit.

namespace FacialAnimation {
class FacialAnimationManager {
public:
    ~FacialAnimationManager();
    struct Get {
        static FacialAnimationManager s_instance;
    };
};
}

// FUNCTION: 0x00AD8BE0
void FacialAnimationManager_Instance_atexit(void)
{
    FacialAnimation::FacialAnimationManager::Get::s_instance.~FacialAnimationManager();
}

// From src/Animation/0x00AD94C0_AnimBaseWield_LoadWeapon_MeshList_atexit.cpp
// Candidate for 0x00AD94C0 AnimBaseWield_LoadWeapon_MeshList_atexit. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

template<> __declspec(noinline) void std::vector<void*>::_Tidy();


namespace AnimBaseWield {
struct LoadWeapon {
    static std::vector<void*> s_meshList;
};
}

// FUNCTION: 0x00AD94C0
void AnimBaseWield_LoadWeapon_MeshList_atexit(void)
{
    typedef std::vector<void*> MeshList;
    AnimBaseWield::LoadWeapon::s_meshList.~MeshList();
}
