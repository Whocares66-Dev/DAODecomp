#include "Graphics/MaterialObject.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialArtParameter.h"

// FUNCTION: 0x00502BB0
bool Graphics::MaterialObject::ApplyMaterialDefaults()
{
    if (!handle.IsValid() || !((Material*)handle.Get())->IsValid()) {
        field10 = false;
    }
    if (field10) {
        ECBase::ECDynArray<MaterialSemantic*>* semantics = ((Material*)handle.Get())->GetSemantics();
        for (unsigned int i = semantics->Count(); i != 0; ) {
            MaterialTechnique* technique = (MaterialTechnique*)(*semantics)[--i]->GetTechnique();
            if (technique) {
                ECBase::ECDynArray<MaterialPass*>* passes = technique->vf0C();
                for (unsigned int j = passes->Count(); j != 0; ) {
                    if (!ApplyParamDefaults(*(*passes)[--j]->GetArtParameters())) {
                        field10 = false;
                        break;
                    }
                }
            }
        }
    }
    return field10;
}
