extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics {
class MaterialPass;

class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(unsigned* a, unsigned* b) = 0;
};

class MaterialTechnique : public IMemoryFootprint {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void GetPass();
    virtual ~MaterialTechnique();
    virtual void GetMemoryFootprint(unsigned* a, unsigned* b);
    int pad4[5];
    int unk18;
    int pad1C[6];
    int unk34;
    int unk38;
};
}

namespace ECBase {
template<class T> struct ECDynArray {
    static T s_default;
    T* first;
    T* last;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T* At(unsigned i) {
        if (first != 0) {
            if (i < size()) return &(*this)[i];
        }
        return &s_default;
    }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
};
}

// FUNCTION: 0x00506F80
void Graphics::MaterialTechnique::GetMemoryFootprint(unsigned* systemBytes, unsigned* otherBytes)
{
    unsigned tmpA, tmpB;
    unsigned* piVar2 = systemBytes;
    *piVar2 = 0;
    *otherBytes = 0;
    *piVar2 = *piVar2 + 0x40;
    *piVar2 = *piVar2 + unk18 * 2;
    int count;
    if (unk34 == 0) {
        count = 0;
    } else {
        count = (unk38 - unk34) >> 2;
    }
    for (int i = 0; i < count; ++i) {
        ECBase::ECDynArray<Graphics::MaterialPass*>& passes = *reinterpret_cast<ECBase::ECDynArray<Graphics::MaterialPass*>*>(&unk34);
        reinterpret_cast<IMemoryFootprint*>(*passes.At(i))->GetMemoryFootprint(&tmpA, &tmpB);
        *piVar2 = *piVar2 + tmpA;
        *otherBytes = tmpB + *otherBytes;
    }
}



