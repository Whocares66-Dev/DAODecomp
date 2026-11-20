extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics {
class MaterialPass {
public:
    void VisitShaders(void* visitor);
};
}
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
    char pad0[0x34];
    ECBase::ECDynArray<MaterialPass*> passes;
    void VisitShaders(void* visitor);
};
}
// FUNCTION: 0x00507020
void Graphics::MaterialTechnique::VisitShaders(void* visitor) {
    for (unsigned int i = 0; i < passes.size(); ++i) {
        (*passes.At(i))->VisitShaders(visitor);
    }
}
