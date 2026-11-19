namespace std {
template<class T>
struct vector {
    vector(int);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Graphics {
unsigned __int64 ParseMaterialCategory(const wchar_t* name);
}

namespace Renderer {
class SubmissionQueue {
public:
    SubmissionQueue(int type);
    virtual ~SubmissionQueue();
    virtual void AddAll(void * items);
    virtual void Submit() = 0;
    virtual void Remove() = 0;
    virtual void Render(void * drawContext) = 0;
    virtual void Clear() = 0;
};

class SubmissionQueueNULL : public Renderer::SubmissionQueue {
public:
    int pad0[1];
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    int f1C;
    std::vector<void*> items;
    SubmissionQueueNULL();
    virtual ~SubmissionQueueNULL();
    virtual void AddAll(void * items);
    virtual void Submit();
    virtual void Remove();
    virtual void Render(void * drawContext);
    virtual void Clear();
};
}

// FUNCTION: 0x004697D0
Renderer::SubmissionQueueNULL::SubmissionQueueNULL()
    : SubmissionQueue(0), f8(-1), fC(-1), f10(-1), items(0)
{
    unsigned __int64 r = Graphics::ParseMaterialCategory(L"LowLOD");
    f18 = (int)r;
    f1C = (int)(r >> 32);
}
