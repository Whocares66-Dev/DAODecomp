extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics {
class MaterialSemantic { public: void SelectTechnique(); };
}
namespace std {
template<class T> class vector {
public:
    int count() const { return first == 0 ? 0 : last - first; }
    T* At(unsigned index) {
        if (first != 0) {
            if (index < (unsigned)count()) return &(*this)[index];
        }
        return &s_default;
    }
    __forceinline T& operator[](unsigned index) {
        if (!(index < (unsigned)count())) _invalid_parameter_noinfo();
        return *(first + index);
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
    char pad0[8];
    std::vector<MaterialSemantic*> semantics;
    void RebindPasses();
    void SelectTechniques();
};
}
// FUNCTION: 0x005033B0
void Graphics::Material::SelectTechniques() {
    int i;
    int n = semantics.count();
    for (i = 0; i < n; ++i) {
        (*semantics.At(i))->SelectTechnique();
    }
    RebindPasses();
}
