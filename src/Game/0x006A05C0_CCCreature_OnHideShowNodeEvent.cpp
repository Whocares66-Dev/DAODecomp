#include "Graphics/IRenderableNode.h"
#include "CCCreature.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "MovementAnimController.h"

// FUNCTION: 0x006A05C0
bool CCCreature::OnHideShowNodeEvent(AnimEvent* event)
{
    AnimBase* anim = GetAnimation();
    int type = event->type;
    const wchar_t* nameStr = event->value;
    int isHide = (type == 0x27);
    int isShow = (type == 0x28);
    ECBase::ECString nodeName(nameStr);
    Graphics::IBaseObject* model = anim->modelLods->currentModel;
    if (model != 0) {
        Graphics::IRenderableNode* node = model->FindRenderableNodeByName(&nodeName);
        if (node != 0) {
            if (isHide) {
                unsigned int oldFlags = node->flags;
                unsigned int newFlags = oldFlags | 0x400;
                node->flags = newFlags;
                if (newFlags != oldFlags) {
                    node->SyncUmbraProperties(oldFlags);
                }
            } else if (isShow) {
                unsigned int oldFlags = node->flags;
                unsigned int newFlags = oldFlags & ~0x400;
                node->flags = newFlags;
                if (newFlags != oldFlags) {
                    node->SyncUmbraProperties(oldFlags);
                }
            }
        }
    }
    return true;
}
