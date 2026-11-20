#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

extern "C" void __cdecl _invalid_parameter_noinfo(void);

extern unsigned int DAT_00c31060;
extern unsigned int DAT_00c3107c;

namespace Graphics { class IMemoryFootprint; }

namespace General {
template <class T> struct SafePointer {
    int unk0; int unk4;
    Graphics::IMemoryFootprint* GetDword_0x0();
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
    static General::SafePointer<int> s_defaultPixelShader;
    static General::SafePointer<int> s_defaultVertexShader;
    ECBase::ECDynArray<General::SafePointer<int> > vertexShaders;
    ECBase::ECDynArray<General::SafePointer<int> > pixelShaders;
};
}

// FUNCTION: 0x004FD470
void Graphics::MaterialShaderManager::GetMemoryFootprint(unsigned int* total, unsigned int* video)
{
    *total = 0;
    *video = 0;
    *total += 0x24;
    *total += DAT_00c31060 * 2;
    *total += DAT_00c3107c * 2;

    unsigned int n = vertexShaders.size();
    for (unsigned int i = 0; i < n; ++i) {
        General::SafePointer<int>* e;
        if (i < vertexShaders.size())
            { e = &vertexShaders.first[i]; _ReadWriteBarrier(); }
        else
            e = &s_defaultVertexShader;
        if (e->unk0 != 0) {
            unsigned int a, b;
            e->GetDword_0x0()->GetMemoryFootprint(&a, &b);
            *total += a;
            *video += b;
        }
    }

    n = pixelShaders.size();
    for (unsigned int i = 0; i < n; ++i) {
        General::SafePointer<int>* e;
        if (i < pixelShaders.size())
            e = &pixelShaders.first[i];
        else
            e = &s_defaultPixelShader;
        if (e->unk0 != 0) {
            unsigned int a, b;
            e->GetDword_0x0()->GetMemoryFootprint(&a, &b);
            *total += a;
            *video += b;
        }
    }
}
