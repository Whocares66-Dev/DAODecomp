#include "D3DDriver/D3DResetable.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace D3DDriver {
class D3DStateCache {
public:
    void Reset(D3DGraphicsDriver* drv);
};

}

namespace std {
template<class T> class vector {
public:
    T* first;
    T* last;
    static T s_default;
    unsigned int size() const {
        if (first == 0) return 0;
        return (unsigned int)(last - first);
    }
    T& operator[](unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    T& At(unsigned int i) {
        if (i < size()) return (*this)[i];
        return s_default;
    }
};
}

namespace D3DDriver {

struct ResetableDriverLayout {
public:
    int pad0[0x100 / 4];
    IDirect3DDevice9* device;                   // +0x100
    int pad1[(0x174 - 0x104) / 4];
    int pad174;
    std::vector<D3DResetable*> resetables;      // +0x178 (first), +0x17C (last)
    int pad2[(0x1ac - 0x180) / 4];
    D3DStateCache stateCache;                   // +0x1AC

};
}

// FUNCTION: 0x0086AFB0
void D3DDriver::D3DGraphicsDriver::vf104() // RestoreResetables
{
    ResetableDriverLayout& layout = *reinterpret_cast<ResetableDriverLayout*>(this);
    if (layout.device != 0) {
        unsigned int count = layout.resetables.size();
        for (unsigned int i = 0; i < count; ++i) {
            typedef void (__thiscall *ResetWithDevice)(D3DResetable*, IDirect3DDevice9*);
            D3DResetable* resource = layout.resetables.At(i);
            (*reinterpret_cast<ResetWithDevice**>(resource))[2](resource, layout.device);
        }
        layout.stateCache.Reset(this);
    }
}
