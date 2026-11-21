#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics { class Material; }
namespace Multithreading {
class ScopedLock {
public:
    int unk[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
};

template<class T> class SynchSafePointer {
public:
    T* object;
    int unk4;
    T* Get();
};
}
namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    int unkC;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& AtOrDefault(unsigned i) {
        if (first == 0 || i >= size()) return s_default;
        return (*this)[i];
    }
};
}
namespace Graphics {
class Material { public: void RebindPasses(); };
class MaterialShaderManager {
public:
    static MaterialShaderManager* Get();
    void ReloadVertexShaders();
    void ReloadPixelShaders();
};
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int*, int*);
};
class MaterialManager : public IMemoryFootprint {
public:
    std::vector<Multithreading::SynchSafePointer<Material> > IMemoryFootprint_data;
    Multithreading::Mutex lock;
    void ReloadShaders();
};
}
// FUNCTION: 0x004F7B20
void Graphics::MaterialManager::ReloadShaders()
{
    Multithreading::ScopedLock lk(&lock, true);
    MaterialShaderManager* m = MaterialShaderManager::Get();
    m->ReloadVertexShaders();
    m->ReloadPixelShaders();
    int n = (int)IMemoryFootprint_data.size();
    for (int i = 0; i < n; ++i) {
        IMemoryFootprint_data.AtOrDefault(i).Get()->RebindPasses();
    }
}
