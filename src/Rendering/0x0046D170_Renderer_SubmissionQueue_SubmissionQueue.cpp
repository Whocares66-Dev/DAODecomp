// Candidate for 0x0046D170 Renderer::SubmissionQueue::SubmissionQueue. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class SubmissionQueue {
public:
    SubmissionQueue(int type);
    virtual ~SubmissionQueue();
    virtual void AddAll(void * items) = 0;
    virtual void Submit() = 0;
    virtual void Remove() = 0;
    virtual void Render(void * drawContext) = 0;
    virtual void Clear() = 0;
    int unk4;
};
}

// FUNCTION: 0x0046D170
Renderer::SubmissionQueue::SubmissionQueue(int type)
{
    unk4 = type;
}
