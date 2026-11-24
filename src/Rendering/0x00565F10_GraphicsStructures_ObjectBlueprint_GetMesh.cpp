#include "Multithreading/SynchSafePointer.h"
void __cdecl _invalid_parameter_noinfo();
namespace Multithreading {
}
extern Multithreading::SynchSafePointer<void> DAT_00c31c1c;
namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline T* tryAt(unsigned i, T* fallback) {
        if (i < size()) { if (!(i < size())) _invalid_parameter_noinfo(); return first + i; }
        return fallback;
    }
};
}
namespace GraphicsStructures {
struct ObjectBlueprint {
    int pad0[13];
    std::vector<Multithreading::SynchSafePointer<void>> meshes;
    int meshCount() { return meshes.first == 0 ? 0 : meshes.last - meshes.first; }
    __forceinline Multithreading::SynchSafePointer<void>* meshAt(unsigned i) {
        if (!(i < (unsigned)meshCount())) _invalid_parameter_noinfo();
        return meshes.first + i;
    }
    Multithreading::SynchSafePointer<void>* GetMesh(unsigned index);
};
}
// FUNCTION: 0x00565F10
Multithreading::SynchSafePointer<void>* GraphicsStructures::ObjectBlueprint::GetMesh(unsigned index)
{
    if (index < (unsigned)meshCount()) return meshes.tryAt(index, &DAT_00c31c1c);
    if (meshCount() != 0) return meshAt(0);
    return &DAT_00c31c1c;
}

