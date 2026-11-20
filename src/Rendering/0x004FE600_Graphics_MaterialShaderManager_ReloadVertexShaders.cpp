#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace Graphics { class MaterialShader; }

class Stub {
public:
    void* GetAddress_0x4();
};

namespace Multithreading {
template <class T> class __declspec(align(8)) SynchSafePointer {
public:
    T* ptr;
    void Release();
};
}

namespace General {
template <class T> struct SafePointer {
    int unk0; int unk4;
    Stub* GetDword_0x0();
};
}

namespace ECBase {
template <class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* cap;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return *(first + pos);
    }
    __forceinline T& AtOrDefault(unsigned int pos, T& def) {
        T* p;
        if (pos < size())
            p = &(*this)[pos];
        else
            p = &def;
        return *p;
    }
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};

class MaterialShaderManager : public IMemoryFootprint {
public:
    MaterialShaderManager();
    virtual void PurgeReleased();
    virtual ~MaterialShaderManager();
    virtual void GetMemoryFootprint(unsigned int* total, unsigned int* video);
    void* LoadVertexShader(Multithreading::SynchSafePointer<Graphics::MaterialShader>* out, void* name, General::SafePointer<int>* existing);
    void ReloadVertexShaders();
    static General::SafePointer<int> s_defaultPixelShader;
    static General::SafePointer<int> s_defaultVertexShader;
    ECBase::ECDynArray<General::SafePointer<int> > vertexShaders;
    ECBase::ECDynArray<General::SafePointer<int> > pixelShaders;
};
}

// FUNCTION: 0x004FE600
void Graphics::MaterialShaderManager::ReloadVertexShaders()
{
    unsigned int n = vertexShaders.size();
    for (unsigned int i = 0; i < n; ++i) {
        General::SafePointer<int>* e = &vertexShaders.AtOrDefault(i, s_defaultVertexShader);
        if (e->unk0 != 0) {
            Multithreading::SynchSafePointer<Graphics::MaterialShader> local;
            LoadVertexShader(&local, e->GetDword_0x0()->GetAddress_0x4(), e);
            local.Release();
        }
    }
}
