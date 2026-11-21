#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics {
class MaterialShader;
}

namespace Multithreading {
template <class T> class SynchSafePointer {
public:
    void* target;
    unsigned char weak;
    void MakeWeak();
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace std {
template <class T>
struct vector {
    int unk0;
    T* first;
    T* last;
    int unk1;
    void push_back(const T* value);
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& operator[](unsigned idx) {
        if (!(idx < size())) _invalid_parameter_noinfo();
        return first[idx];
    }
    __forceinline T& AtOrDefault(unsigned idx, T& def) {
        if (idx < size()) return (*this)[idx];
        return def;
    }
};
}

namespace Graphics {
class MaterialShaderManager {
public:
    void AddVertexShader(Multithreading::SynchSafePointer<MaterialShader> shader);
    static Multithreading::SynchSafePointer<MaterialShader> s_defaultVertexShader;
    char pad0[0x4];
    std::vector<Multithreading::SynchSafePointer<MaterialShader> > pixelShaders;
};
}

// FUNCTION: 0x004FE100
void Graphics::MaterialShaderManager::AddVertexShader(Multithreading::SynchSafePointer<MaterialShader> shader)
{
    std::vector<Multithreading::SynchSafePointer<MaterialShader> >* v = &pixelShaders;
    v->push_back(&shader);
    unsigned idx = v->size()-1;
    v->AtOrDefault(idx, s_defaultVertexShader).MakeWeak();
}
