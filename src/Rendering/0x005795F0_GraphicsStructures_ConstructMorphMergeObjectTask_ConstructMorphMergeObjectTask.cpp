#include <stddef.h>

namespace std {
template<class T> struct vector {
    ~vector();
};
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Multithreading {
struct SynchSafePointer {
    void* ptr;
    void Release();
    ~SynchSafePointer() { Release(); }
};
class Task {
public:
    virtual ~Task() {}
    virtual int RunInline(float timeout);
};
}

namespace GraphicsStructures {
class ConstructTask : public Multithreading::Task {
public:
};
class ConstructMorphMergeObjectTask : public ConstructTask {
public:
    int unk4[7];
    std::vector<std::wstring>* field20;
    Multithreading::SynchSafePointer field24;
    int unk28[2];
    std::wstring field30;
    virtual ~ConstructMorphMergeObjectTask();
};
}

void operator delete(void* p);

// FUNCTION: 0x005795F0
GraphicsStructures::ConstructMorphMergeObjectTask::~ConstructMorphMergeObjectTask()
{
    std::vector<std::wstring>* v = field20;
    if (v) {
        v->~vector();
        ::operator delete(v);
        field20 = 0;
    }
}
