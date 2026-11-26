#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialSemantic.h"  // verified class header (tools/adopt.py)
#include "MaterialObjectRef.h"
#include "ECBase/ECDynArray.h"

namespace Math { class VectorUA4f; }

template<class T> Graphics::MaterialObjectInstance::IParameterValueProvider<T>::~IParameterValueProvider()
{
}

// From src/Rendering/0x004F25C0_Graphics_MaterialObjectInstance_IParameterValueProvider_IParameterValueProvider.cpp
// FUNCTION: 0x004F25C0 Graphics::MaterialObjectInstance::IParameterValueProvider<Math::VectorUA4f>::~IParameterValueProvider
template Graphics::MaterialObjectInstance::IParameterValueProvider<Math::VectorUA4f>::~IParameterValueProvider();

// From src/Rendering/0x004F2B40_Graphics_MaterialObjectInstance_HasSemanticAffinity.cpp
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
