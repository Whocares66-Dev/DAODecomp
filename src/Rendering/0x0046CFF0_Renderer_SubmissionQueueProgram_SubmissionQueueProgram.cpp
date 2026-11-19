namespace std {
template<class T>
struct vector {
    int data[4];
    vector(unsigned n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
struct wstring {
    int data[7];
    wstring();
    ~wstring();
};
}

namespace Renderer {
class SubmissionQueue {
public:
    SubmissionQueue(int type);
    virtual ~SubmissionQueue();
    virtual void AddAll(void* items) = 0;
    virtual void Submit() = 0;
    virtual void Remove() = 0;
    virtual void Render(void* drawContext) = 0;
    virtual void Clear() = 0;
};

struct Zero3 {
    int a, b, c;
    Zero3() : a(0), b(0), c(0) {}
};

class SubmissionQueueProgram : public SubmissionQueue {
public:
    int pad0[1];
    std::vector<void*> groupsA;
    std::wstring name;
    Zero3 pad1;
    unsigned unk40;
    std::vector<void*> groupsB;
    static unsigned s_nextSerial;
    SubmissionQueueProgram();
    virtual ~SubmissionQueueProgram();
    virtual void AddAll(void* items);
    virtual void Submit();
    virtual void Remove();
    virtual void Render(void* drawContext);
    virtual void Clear();
    void Clear(bool releaseStorage);
    void SetActiveList(unsigned which);
    void MakeDefault();
};
}

__declspec(noinline) void Renderer::SubmissionQueueProgram::SetActiveList(unsigned which)
{
    unk40 = which;
}

// FUNCTION: 0x0046CFF0
Renderer::SubmissionQueueProgram::SubmissionQueueProgram()
    : SubmissionQueue(1), groupsA(0), pad1(), groupsB(0)
{
    unk40 = s_nextSerial << 16;
    s_nextSerial = (s_nextSerial + 1) & 0xffff;
    SetActiveList(0);
    MakeDefault();
}
