#include "Graphics/MaterialPass.h"
#include "Graphics/MaterialState.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"

// FUNCTION: 0x005040F0
bool Graphics::MaterialPass::Validate()
{
    if (vertexShaderName.empty())
        valid = false;
    if (pixelShaderName.empty())
        valid = false;
    if (!state.IsValid() || !state.Get()->IsValid())
        valid = false;

    unsigned int count = artParameters.InlineSize();
    for (unsigned int i = 0; i < count; ++i) {
        MaterialArtParameter* a = artParameters[i];
        if (a != 0) {
            if (!a->IsValid())
                valid = false;
            for (unsigned int j = i + 1; j < count; ++j) {
                MaterialArtParameter* b = artParameters[j];
                if (*static_cast<ECBase::ECString*>(a->GetName()) == *static_cast<ECBase::ECString*>(b->GetName()))
                    valid = false;
                if (a->GetType() == 0 && b->GetType() == 0 && static_cast<unsigned char>(static_cast<MaterialArtTexture*>(a)->HasSameStage(b)))
                    valid = false;
            }
        }
    }
    return valid;
}
