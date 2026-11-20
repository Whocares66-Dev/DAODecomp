extern "C" void __cdecl _invalid_parameter_noinfo(void);
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace General {
struct SafePointer {
    void* raw;
    void* Assign(void* target);
};
}

namespace Graphics {
struct MaterialState;
}

namespace Multithreading {
template <class T>
struct SynchSafePointer : General::SafePointer {
    int unk4;
};
}

namespace std {
template <class T>
struct vector {
    static T s_default;
    int unk0;
    T* begin;
    T* end;
    int unk10;
    __forceinline int Size() {
        return begin == 0 ? 0 : end - begin;
    }
    __forceinline T* At(unsigned int index) {
        if (index < (unsigned int)Size()) return &at(index);
        return &s_default;
    }
    __forceinline T& at(unsigned int index) {
        if (!(index < (unsigned int)Size())) _invalid_parameter_noinfo();
        return begin[index];
    }    void erase_at(unsigned int index);
};
}

namespace Graphics {
class MaterialStateManager {
public:
    void Shutdown();
    int pad0;
    std::vector<Multithreading::SynchSafePointer<MaterialState> > IMemoryFootprint_data;
    Multithreading::SynchSafePointer<MaterialState> sp14;
};
}

// FUNCTION: 0x004FC480
void Graphics::MaterialStateManager::Shutdown()
{
    if (sp14.raw != 0) {
        sp14.Assign(0);
    }
    int n = IMemoryFootprint_data.Size();
    _ReadWriteBarrier();
    while (n != 0) {
        n = n - 1;
        if (IMemoryFootprint_data.At(n)->raw == 0) {
            IMemoryFootprint_data.erase_at(n);
        }
    }
}


