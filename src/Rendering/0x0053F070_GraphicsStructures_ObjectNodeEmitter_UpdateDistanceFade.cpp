namespace Graphics {

class IRenderableNode {
public:
    char pad0[0x24];
    unsigned int flags;
    void SyncUmbraProperties(unsigned int oldFlags);
};

}

namespace GraphicsStructures {

class ObjectNodeEmitter {
public:
    char pad0[0x180];
    Graphics::IRenderableNode renderable;
    char pad1[0x4f4 - 0x1a8];
    float distanceFade;
    float distanceFadeDirection;

    void UpdateDistanceFade(float dt);
};

}

// FUNCTION: 0x0053F070
void GraphicsStructures::ObjectNodeEmitter::UpdateDistanceFade(float dt)
{
    if (distanceFadeDirection > 0.0f) {
        Graphics::IRenderableNode* node = &renderable;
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
            Graphics::IRenderableNode* node = &renderable;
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
