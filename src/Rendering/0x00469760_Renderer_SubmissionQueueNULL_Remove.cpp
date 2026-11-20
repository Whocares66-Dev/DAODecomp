namespace std {
template<class T>
struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

void __cdecl _invalid_parameter_noinfo();

struct Core {
    template<class T> void VectorRemoveValue(T value);
};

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
    void Remove(void* objects);
};
}

struct RawVecRange {
    int pad0;
    void** first;
    void** last;
};

// FUNCTION: 0x00469760
void Renderer::SubmissionQueueNULL::Remove(void* objects)
{
    RawVecRange* v = (RawVecRange*)objects;
    void** value = v->first;
    unsigned int n;
    if (value == 0) {
        n = 0;
    } else {
        n = v->last - value;
    }
    if (value != 0) {
        void** end = v->last;
        unsigned m = end - value;
        if (m != 0) { if (m < 0) _invalid_parameter_noinfo();
            if (value > end) {
                _invalid_parameter_noinfo();
            }
            if (value >= v->last) {
                _invalid_parameter_noinfo();
            }
        } else {
            value = 0;
        }
    } else {
        value = 0;
    }
    if (n > 0) {
        Core* c = (Core*)&items;
        do {
            c->VectorRemoveValue<void*>(value);
            value = value + 1;
            n = n - 1;
        } while (n != 0);
    }
}




