#include "AnimModelLods.h"
#include "AnimBase.h"
#include "ECBase/ECString.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"

// FUNCTION: 0x00A5D210
bool AnimBase::SetTintMask(void* meshName, void* texture)
{
    const ECBase::ECString* textureName = (const ECBase::ECString*)texture;
    if (!textureName->empty()) {
        Graphics::IRenderableNode* node = modelLods->currentModel->FindRenderableNodeByName((const ECBase::ECString*)meshName);
        if (node != 0) {
            static_cast<Graphics::MaterialObjectInstance*>(node->GetMaterialInstance())->SetTextureParameter(L"mml_tTintMask", *textureName);
        }
    }
    return true;
}
