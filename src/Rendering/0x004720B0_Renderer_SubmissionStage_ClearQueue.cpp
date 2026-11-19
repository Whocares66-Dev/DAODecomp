// Candidate for 0x004720B0 Renderer::SubmissionStage::ClearQueue.

class Core {
public:
    void VectorClear(char flag);
};

namespace Renderer {
    class SubmissionStage {
    public:
        char pad0[0x10];
        void ClearQueue();
    };
}

// FUNCTION: 0x004720B0
void Renderer::SubmissionStage::ClearQueue()
{
    ((Core*)((char*)this + 0x10))->VectorClear(0);
}
