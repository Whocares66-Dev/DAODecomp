#include "GraphicsStructures/Object.h"
#include "Animation/ModelAnimationTree.h"
#include "Animation/ProceduralController.h"

// FUNCTION: 0x00547580
void GraphicsStructures::Object::UpdateControllers(double dt)
{
    for (unsigned int i = 0; i < animationTrees.InlineSize(); ++i) {
        animationTrees[i]->Advance(dt, applyAnimationTrees);
    }
    for (unsigned int i = 0; i < controllers.InlineSize(); ++i) {
        controllers[i]->Update(dt);
    }
}