#include "Graphics/MaterialSemantic.h"  // verified class header (tools/adopt.py)
#include "MaterialObjectRef.h"
#include "ECBase/ECDynArray.h"


namespace std {
}
namespace Graphics {
class MaterialObjectInstance : public IMemoryFootprint {
public:
    bool HasSemanticAffinity(int affinity);
};
}
// FUNCTION: 0x004F2B40
bool Graphics::MaterialObjectInstance::HasSemanticAffinity(int affinity) {
    typedef ECBase::ECDynArray<MaterialSemantic*>* (MaterialObjectRef::*GetSemantics)();
    // The verified header says void, but the caller consumes the returned vector.
    GetSemantics get = reinterpret_cast<GetSemantics>(&MaterialObjectRef::CallShaderSlot4);
    ECBase::ECDynArray<MaterialSemantic*>* semantics = (reinterpret_cast<MaterialObjectRef*>(this)->*get)();
    for (unsigned i = 0; i < semantics->size(); ++i) {
        if ((*semantics)[i]->GetTechnique() == affinity) return true;
    }
    return false;
}

