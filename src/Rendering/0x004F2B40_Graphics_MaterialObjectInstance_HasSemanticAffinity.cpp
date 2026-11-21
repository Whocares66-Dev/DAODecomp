extern "C" void __cdecl _invalid_parameter_noinfo();
#include "MaterialObjectRef.h"
#include "Graphics/IMemoryFootprint.h"
namespace Graphics { class MaterialSemantic { public: int GetAffinity(); }; }
namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    unsigned size();
    static T s_default;
    __forceinline unsigned boundsSize() const {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    __forceinline T& checkedAt(unsigned i) {
        if (!(i < boundsSize())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    __forceinline T& operator[](unsigned i) {
        if (i < boundsSize()) return checkedAt(i);
        return s_default;
    }
};
}
namespace Graphics {
class MaterialObjectInstance : public IMemoryFootprint {
public:
    bool HasSemanticAffinity(int affinity);
};
}
// FUNCTION: 0x004F2B40
bool Graphics::MaterialObjectInstance::HasSemanticAffinity(int affinity) {
    typedef std::vector<MaterialSemantic*>* (MaterialObjectRef::*GetSemantics)();
    // The verified header says void, but the caller consumes the returned vector.
    GetSemantics get = reinterpret_cast<GetSemantics>(&MaterialObjectRef::CallShaderSlot4);
    std::vector<MaterialSemantic*>* semantics = (reinterpret_cast<MaterialObjectRef*>(this)->*get)();
    for (unsigned i = 0; i < semantics->size(); ++i) {
        if ((*semantics)[i]->GetAffinity() == affinity) return true;
    }
    return false;
}
