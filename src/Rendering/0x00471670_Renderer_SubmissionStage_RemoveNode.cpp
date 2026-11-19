// Candidate for 0x00471670 Renderer::SubmissionStage::RemoveNode.

class Core {
public:
    bool VectorContains(unsigned int *value);
    void VectorRemoveValue(void *value);
};

namespace Renderer {
    class SubmissionStage {
    public:
        char pad0[0x10];
        bool RemoveNode(void *item);
    };
}

// FUNCTION: 0x00471670
bool Renderer::SubmissionStage::RemoveNode(void *item)
{
    Core *list = (Core*)((char*)this + 0x10);
    if (list->VectorContains((unsigned int*)&item)) {
        list->VectorRemoveValue(&item);
        return true;
    }
    return false;
}
