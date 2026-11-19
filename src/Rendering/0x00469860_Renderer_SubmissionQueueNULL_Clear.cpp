// Candidate for 0x00469860 Renderer::SubmissionQueueNULL::Clear.

namespace Core {
struct Vector {
    void VectorClear(int flags);
};
}

namespace Renderer {
class SubmissionQueueNULL {
public:
    int pad0[8];                          // +0x00 .. +0x1F
    Core::Vector items;                   // +0x20
    void Clear();
};
}

// FUNCTION: 0x00469860
void Renderer::SubmissionQueueNULL::Clear()
{
    items.VectorClear(0);
}
