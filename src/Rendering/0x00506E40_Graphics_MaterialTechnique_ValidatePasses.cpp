namespace Graphics {
class MaterialPass {
public:
    virtual void vf00();
    virtual void vf04();
    virtual bool vf08();
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* At(unsigned int index) {
        if (first != 0) {
            if (index < size()) {
                return &(*this)[index];
            }
        }
        return &s_default;
    }
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    T* first;
    T* last;
    static T s_default;
};
}

namespace Graphics {
class MaterialTechnique {
public:
    bool ValidatePasses();
    char pad0[0x21];
    unsigned char unk21;
    char pad1[0x12];
    ECBase::ECDynArray<Graphics::MaterialPass*> passes;
};
}

// FUNCTION: 0x00506E40
bool Graphics::MaterialTechnique::ValidatePasses()
{
    if (unk21 == 1) {
        return true;
    }
    int count = passes.size();
    for (unsigned i = 0; i < (unsigned)count; ++i) {
        Graphics::MaterialPass* p = *passes.At(i);
        if (!p->vf08()) {
            return false;
        }
    }
    unk21 = 1;
    return true;
}
