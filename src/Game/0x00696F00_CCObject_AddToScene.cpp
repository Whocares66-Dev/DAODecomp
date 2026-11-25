#include "CCObject.h"
#include "AnimBase.h"

// FUNCTION: 0x00696F00
void CCObject::AddToScene(void* scene)
{
    if (scene != 0) {
        AnimBase* anim = GetAnimation();
        if (anim != 0) {
            if (scene != anim->GetSceneInstance()) {
                anim->AddToScene(scene);
                ClearModelStateMasks();
            }
        }
        UpdateRoom();
    }
}
