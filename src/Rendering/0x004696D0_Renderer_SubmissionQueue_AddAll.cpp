extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
void __cdecl _invalid_parameter_noinfo();

namespace Renderer {
class SubmissionQueue {
public:
    virtual ~SubmissionQueue();
    virtual void AddAll(void * items) = 0;
    virtual void Submit(void * item) = 0;
    virtual void Remove() = 0;
    virtual void Render(void * drawContext) = 0;
    virtual void Clear() = 0;
    int unk4;
};
}

// FUNCTION: 0x004696D0
void Renderer::SubmissionQueue::AddAll(void * items)
{
    void ** first = ((void ***)items)[1];
    int count;
    if (first == 0) {
        count = 0;
    } else {
        count = ((int)((char *)((void ***)items)[2] - (char *)first)) >> 2;
    }
    _ReadWriteBarrier();
    if (first != 0 && ((unsigned)(((void ***)items)[2] - first) > 0)) {
        if (first > ((void ***)items)[2]) _invalid_parameter_noinfo();
        if (first >= ((void ***)items)[2]) _invalid_parameter_noinfo();
        items = first;
    } else {
        items = 0;
    }
    for (unsigned i = 0; i < (unsigned)count; ++i) {
        Submit(((void **)items)[i]);
    }
}






