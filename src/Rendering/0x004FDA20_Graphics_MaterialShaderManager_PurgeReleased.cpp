#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace General {
template <class T> struct SafePointer { int unk0; int unk4; };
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
    void RemoveAt(unsigned int index);
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class MaterialShaderManager : public IMemoryFootprint {
public:
    MaterialShaderManager();
    virtual void PurgeReleased();
    virtual ~MaterialShaderManager();
    virtual void GetMemoryFootprint(int* a, int* b);
    static General::SafePointer<int> s_defaultPixelShader;
    static General::SafePointer<int> s_defaultVertexShader;
    ECBase::ECDynArray<General::SafePointer<int> > vertexShaders;
    ECBase::ECDynArray<General::SafePointer<int> > pixelShaders;
};
}

// FUNCTION: 0x004FDA20
// Variant: checked operator[] for the in-range element (the sibling AtOrDefault idiom), with a barrier before each loop only.
void Graphics::MaterialShaderManager::PurgeReleased()
{
    ECBase::ECDynArray<General::SafePointer<int> >* a = &pixelShaders;
    unsigned int n = a->size();
    _ReadWriteBarrier();
    while (n != 0) {
        --n;
        General::SafePointer<int>* e;
        if (a->first == 0 || n >= a->size())
            e = &s_defaultPixelShader;
        else
            e = &(*a)[n];
        if (e->unk0 == 0)
            a->RemoveAt(n);
    }
    a = &vertexShaders;
    n = a->size();
    _ReadWriteBarrier();
    while (n != 0) {
        --n;
        General::SafePointer<int>* e;
        if (a->first == 0 || n >= a->size())
            e = &s_defaultVertexShader;
        else
            e = &(*a)[n];
        if (e->unk0 == 0)
            a->RemoveAt(n);
    }
}
