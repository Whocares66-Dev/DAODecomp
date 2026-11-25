#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialParameterBlock.h"
#include "Graphics/MaterialTechnique.h"

// FUNCTION: 0x004F4250
void Graphics::MaterialObjectInstance::PreparePassBlock(MaterialPass* pass, unsigned int index)
{
    while (!(index < passBlocks.InlineSize())) {
        MaterialParameterBlock* block = new MaterialParameterBlock();
        passBlocks.push_back(block);
    }
    MaterialParameterBlock* pb = passBlocks[index];
    if (pb->owner != pass)
        pass->InitParameterBlock(pb);
    else
        pb->Allocate(pass->registers);
}
