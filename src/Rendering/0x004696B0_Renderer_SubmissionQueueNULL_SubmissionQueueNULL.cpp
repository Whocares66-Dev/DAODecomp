// Candidate for 0x004696B0 Renderer::SubmissionQueueNULL::~SubmissionQueueNULL. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T>
struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Renderer {
class SubmissionQueue {
public:
    virtual ~SubmissionQueue();
    virtual void AddAll(void * items);
    virtual void Submit() = 0;
    virtual void Remove() = 0;
    virtual void Render(void * drawContext) = 0;
    virtual void Clear() = 0;
};

class SubmissionQueueNULL : public Renderer::SubmissionQueue {
public:
    int pad0[7];                          // +0x04 .. +0x1F
    std::vector<void*> items;             // +0x20
    virtual ~SubmissionQueueNULL();
    virtual void Submit();
    virtual void Remove();
    virtual void Render(void * drawContext);
    virtual void Clear();
};
}

// FUNCTION: 0x004696B0
Renderer::SubmissionQueueNULL::~SubmissionQueueNULL()
{
}
