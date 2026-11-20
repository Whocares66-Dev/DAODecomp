extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Graphics {
class MaterialSemantic {
public:
    void NotifyPasses(void* arg);
};
}

namespace std {
template <class T>
class vector {
public:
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

namespace Graphics {
class Material {
public:
    char pad0[0x8];
    std::vector<MaterialSemantic*> semantics;
    void VisitPassShaders(void* device);
};
}

// FUNCTION: 0x005034C0
void Graphics::Material::VisitPassShaders(void* device) {
    for (unsigned int i = 0; i < (unsigned int)semantics.count(); ++i) {
        (*semantics.At(i))->NotifyPasses(device);
    }
}
