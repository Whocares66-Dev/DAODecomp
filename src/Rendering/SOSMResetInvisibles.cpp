#include "../../include/Renderer/SOSMResetInvisibles.h"

__declspec(noinline) Renderer::ISubmissionOperation::ISubmissionOperation(void* arg)
{
    unk4 = 0;
    unk8 = arg;
}

namespace Graphics {
class IRenderableNode {
public:
    int pad0[3];
    int stamp;
    int pad2[5];
    unsigned flags;
    void SyncUmbraProperties(unsigned oldFlags);
};
}

// From src/Rendering/0x0046F610_Renderer_SOSMResetInvisibles_SOSMResetInvisibles.cpp
// FUNCTION: 0x0046F610
Renderer::SOSMResetInvisibles::SOSMResetInvisibles() : ISubmissionOperation((void*)1) {
}

// From src/Rendering/0x0046F630_Renderer_SOSMResetInvisibles_ExecuteOnObject.cpp
// FUNCTION: 0x0046F630
void Renderer::SOSMResetInvisibles::ExecuteOnObject(void* object)
{
    Graphics::IRenderableNode* node = (Graphics::IRenderableNode*)object;
    unsigned oldFlags = node->flags;
    node->flags = oldFlags & 0xfffeffff;
    if (node->flags != oldFlags) {
        node->SyncUmbraProperties(oldFlags);
    }
    node->stamp = -1;
}

