namespace ECBase {
template<class T> class ECDynArray {
public:
    void Clear(bool freeMemory);
};
}
namespace Renderer { class SubmissionGroup; }
void _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned size() const { if (!first) return 0; return last - first; }
    __forceinline T* data() { if (size() > 0) { T* p = first; if (p > last) _invalid_parameter_noinfo(); if (p >= last) _invalid_parameter_noinfo(); return p; } return 0; }

};
}
namespace Renderer {
class SubmissionGroup {
public:
    bool Classify(void* obj);
};
class SubmissionQueueProgram {
public:
    int pad0[0x10];
    unsigned version;
    int pad1[4];
    std::vector<SubmissionGroup*>* activeList;
    void Classify(void* obj);
};
}
void _invalid_parameter_noinfo();
// FUNCTION: 0x0046CB00
void Renderer::SubmissionQueueProgram::Classify(void* obj)
{
    ((ECBase::ECDynArray<unsigned>*)((char*)obj + 0x10))->Clear(false);
    unsigned count = activeList->size();
    SubmissionGroup** first = activeList->data();
    for (unsigned i = 0; i < count; ++i) {
        if (first[i]->Classify(obj)) break;
    }
    *(unsigned*)((char*)obj + 0xc) = version;
}
