// Candidate for 0x006AA890 CCCreature::SetVisible.

#include "CCObject.h"
#include "CCCreature.h"


// FUNCTION: 0x006AA890
void CCCreature::SetVisible(bool visible)
{
    if (visible != this->visible) {
        CCObject::SetVisible(visible);
        if (!visible) {
            this->timeSinceFullUpdate = 0.0f;
            this->modelOnScreen = visible;
        } else {
            this->timeSinceFullUpdate = -1.0f;
        }
        this->UpdateAILevel();
        UpdateCoarseSelectionActor();
        SetEquippedItemsEffectsActive(visible);
        RefreshControllerInteraction();
        this->movementController.visible = visible;
    }
}
