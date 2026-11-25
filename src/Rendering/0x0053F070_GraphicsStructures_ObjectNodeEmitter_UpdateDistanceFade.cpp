#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"

// FUNCTION: 0x0053F070
void GraphicsStructures::ObjectNodeEmitter::UpdateDistanceFade(float dt)
{
    if (distanceFadeDirection > 0.0f) {
        Graphics::IRenderableNode* node = static_cast<Graphics::IRenderableNode*>(this);
        unsigned int flags = node->flags;
        unsigned int cleared = flags & 0xfffffbffu;
        node->flags = cleared;
        if (cleared != flags) {
            node->SyncUmbraProperties(flags);
        }
        if (distanceFade < 1.0f) {
            distanceFade = dt + distanceFade;
        }
        if (distanceFade >= 1.0f) {
            distanceFadeDirection = 0.0f;
            distanceFade = 1.0f;
        }
    } else {
        if (distanceFadeDirection < 0.0f) {
            if (distanceFade > 0.0f) {
                distanceFade = distanceFade - dt;
            }
            if (!(distanceFade <= 0.0f)) {
                return;
            }
            distanceFadeDirection = 0.0f;
            Graphics::IRenderableNode* node = static_cast<Graphics::IRenderableNode*>(this);
            distanceFade = 0.0f;
            unsigned int flags = node->flags;
            unsigned int set = flags | 0x400u;
            node->flags = set;
            if (set != flags) {
                node->SyncUmbraProperties(flags);
            }
        }
    }
}
