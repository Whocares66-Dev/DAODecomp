#include <intrin.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics { class MaterialState; }
namespace Multithreading {
template<class T> class SynchSafePointer { public: T* ptr; int unk4; };
}
namespace std {
template<class T> struct vector {
    int pad0; T* first; T* last; T* end;
    static T s_default;
    void erase_at(unsigned int index);
    __forceinline unsigned size() const { if (first == 0) return 0; return last - first; }
    __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& AtOrDefault(unsigned i) {
        if (first == 0 || i >= size()) return s_default;
        return (*this)[i];
    }
};
}
namespace Graphics {
class IMemoryFootprint { public: virtual ~IMemoryFootprint() {} virtual void GetMemoryFootprint(int*, int*) = 0; };
class MaterialStateManager : public IMemoryFootprint {
public:
    virtual void PurgeExpired();
    std::vector<Multithreading::SynchSafePointer<MaterialState> > IMemoryFootprint_data;
};
}
// FUNCTION: 0x004FC4F0
void Graphics::MaterialStateManager::PurgeExpired() {
    std::vector<Multithreading::SynchSafePointer<MaterialState> >* vec = &IMemoryFootprint_data;
    unsigned index = vec->size();
    _ReadWriteBarrier();
    while (index != 0) {
        --index;
        if (vec->AtOrDefault(index).ptr == 0) vec->erase_at(index);
    }
}

