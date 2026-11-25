#include "GraphicsStructures/Object.h"

// FUNCTION: 0x00546B90
void GraphicsStructures::Object::UpdatePhase(double t, unsigned int phase)
{
    if (phase == 0) {
        unk1F4 = 0;
        return;
    }
    if (unk1F4 & phase) {
        return;
    }
    switch (phase) {
    case 0x100:
        UpdateTreeWeights();
        break;
    case 1:
        UpdateControllers(t);
        break;
    case 0x10:
        if (exportValues.GetSize() > 0) {
            UpdateAnimationControllers(t);
        }
        break;
    case 0x1000:
        UpdateBoundsBoxAndExports(t);
        break;
    case 0x10000:
        if (exportValues.GetSize() > 0) {
            BuildClipLists(t);
        }
        break;
    }
    unk1F4 = unk1F4 | phase;
}