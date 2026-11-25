#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialTechnique.h"

// FUNCTION: 0x004F3340
void Graphics::MaterialObjectInstance::ApplyPassParameters(MaterialPass* pass, unsigned int index)
{
    if (flag10) {
        MaterialParameterBlock* block = passBlocks[index];
        ParameterRequest** cur;
        ParameterRequest** end;
        pass->parameterRequests.GetRange(&cur, &end);
        for (; cur < end; ++cur) {
            ParameterRequest* request = *cur;
            if (!ProvideParameter(request, block))
                materialObject.Get()->ProvideParameter(request, block);
        }
    }
}
