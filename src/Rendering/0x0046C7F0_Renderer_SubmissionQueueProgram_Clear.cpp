void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int pad0;
    T* first;
    T* last;
    int size() { return first == 0 ? 0 : ((int)last - (int)first) >> 2; }
    bool empty() { return first == 0 || size() == 0; }
    struct iterator {
    T* ptr;
    vector* owner;
    iterator(T* p, vector* v) : ptr(p), owner(v) {}
    T& operator*() const { if (ptr > owner->last) _invalid_parameter_noinfo(); if (ptr >= owner->last) _invalid_parameter_noinfo(); return *ptr; }
};
iterator begin() { return iterator(first, this); }
T* data() { iterator it = begin(); if (!empty()) return &*it; return 0; }
};
}

namespace Renderer {
class SubmissionGroup {
public:
    void ClearObjects();
};

class SubmissionQueueProgram {
public:
    virtual ~SubmissionQueueProgram();
    int pad0[1];
    std::vector<SubmissionGroup*> groupsA;
    int pad1[8];
    unsigned unk34;
    void Clear();
};
}

// FUNCTION: 0x0046C7F0
void Renderer::SubmissionQueueProgram::Clear()
{
    unsigned count = groupsA.size();
    SubmissionGroup** base = groupsA.data();
    unsigned i = 0;
    while (i < count) {
        base[i]->ClearObjects();
        ++i;
    }
    unk34 = 0;
}

