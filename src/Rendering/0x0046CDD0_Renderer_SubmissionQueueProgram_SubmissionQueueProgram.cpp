namespace std {
template<class T>
struct vector {
    int data[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
struct wstring {
    int data[8];
    ~wstring();
};
}

namespace Renderer {
class SubmissionQueue {
public:
    virtual ~SubmissionQueue();
    virtual void AddAll(void* items) = 0;
    virtual void Submit() = 0;
    virtual void Remove() = 0;
    virtual void Render(void* drawContext) = 0;
    virtual void Clear() = 0;
};

class SubmissionQueueProgram : public SubmissionQueue {
public:
    int pad0[1];
    std::vector<void*> groupsA;
    std::wstring name;
    int pad1[3];
    std::vector<void*> groupsB;
    virtual ~SubmissionQueueProgram();
    virtual void AddAll(void* items);
    virtual void Submit();
    virtual void Remove();
    virtual void Render(void* drawContext);
    virtual void Clear();
    void Clear(bool releaseStorage);
};
}

// FUNCTION: 0x0046CDD0
Renderer::SubmissionQueueProgram::~SubmissionQueueProgram()
{
    Clear(true);
}
