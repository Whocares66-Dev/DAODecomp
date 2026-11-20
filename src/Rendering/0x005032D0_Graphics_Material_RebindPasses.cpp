namespace Graphics {
class MaterialSemantic;
class MaterialPass;
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template <class T>
class vector {
public:
    // out of line here (0x0067D390, folded)
    unsigned int size() const;
    // the inlined size()
    int count() const { return first == 0 ? 0 : last - first; }
    T* At(unsigned int index) {
        if (first != 0) {
            if (index < (unsigned int)count()) {
                return &(*this)[index];
            }
        }
        return &s_default;
    }
    __forceinline T& operator[](unsigned int n) {
        if (!(n < (unsigned int)count())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    int alval;
    T* first;
    T* last;
    T* end;
    static T s_default;
};
}

namespace ECBase {
template <class T>
class ECDynArray : public std::vector<T> {
public:
    T* At(unsigned int index) {
        if (this->first != 0) {
            if (index < (unsigned int)this->count()) {
                return &(*this)[index];
            }
        }
        return &s_default;
    }
    static T s_default;
};
}

namespace Graphics {
class MaterialPass {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
};

class MaterialTechnique {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual ECBase::ECDynArray<MaterialPass*>* vf0C();
};

class MaterialSemantic {
public:
    MaterialTechnique* GetTechnique();
};

class Material {
public:
    char pad0[0x8];
    std::vector<MaterialSemantic*> semantics;
    void RebindPasses();
};
}

// FUNCTION: 0x005032D0
void Graphics::Material::RebindPasses() {
    int n = semantics.count();
    for (int i = 0; i < n; ++i) {
        if ((*semantics.At(i))->GetTechnique()) {
            ECBase::ECDynArray<MaterialPass*>* passes = (*semantics.At(i))->GetTechnique()->vf0C();
            for (unsigned int j = 0; j < passes->size(); ++j) {
                (*passes->At(j))->vf14();
            }
        }
    }
}
