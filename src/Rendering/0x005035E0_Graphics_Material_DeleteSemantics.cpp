namespace Graphics {
class MaterialSemantic {
public:
    virtual ~MaterialSemantic();
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template <class T>
class vector {
public:
    int pad0;
    T* first;
    T* last;
    T* end;
    static T s_default;

    int count() const { return first == 0 ? 0 : last - first; }
    __forceinline T* At(unsigned i) {
        if (first != 0 && i < (unsigned)count()) return &(*this)[i];
        return &s_default;
    }
    __forceinline T& operator[](unsigned i) {
        if (!(i < (unsigned)count())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}

namespace Graphics {
class Material {
public:
    char pad0[8];
    std::vector<MaterialSemantic*> semantics;
    char pad1[0x20];
    bool unk38;
    void DeleteSemantics();
};
}

class Core { public: template<class T> void VectorClear(bool release); };

// FUNCTION: 0x005035E0
void Graphics::Material::DeleteSemantics() {
    std::vector<MaterialSemantic*>* v = &semantics;
    if (v->first != 0) {
        int n = v->last - v->first;
        if (n != 0) {
            do {
                n = n - 1;
                Graphics::MaterialSemantic* s = *v->At(n);
                if (s) delete s;
                *v->At(n) = 0;
            } while (n != 0);
        }
    }
    ((Core*)v)->VectorClear<Graphics::MaterialSemantic*>(false);
    this->unk38 = true;
}


