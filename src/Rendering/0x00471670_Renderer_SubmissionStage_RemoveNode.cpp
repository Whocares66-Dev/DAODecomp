#include "ECBase/ECDynArray.h"
// Candidate for 0x00471670 Renderer::SubmissionStage::RemoveNode.


namespace Renderer {
    class SubmissionStage {
    public:
        char pad0[0x10];
        ECBase::ECDynArray<void*> nodes;
        bool RemoveNode(void *item);
    };
}

// FUNCTION: 0x00471670
bool Renderer::SubmissionStage::RemoveNode(void *item)
{
    if (nodes.VectorContains(item)) {
        nodes.RemoveValue(item);
        return true;
    }
    return false;
}
