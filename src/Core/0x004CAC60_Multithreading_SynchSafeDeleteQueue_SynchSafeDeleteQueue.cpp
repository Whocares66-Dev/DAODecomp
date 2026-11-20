// Candidate for 0x004CAC60 Multithreading::SynchSafeDeleteQueue::~SynchSafeDeleteQueue.

void __cdecl _invalid_parameter_noinfo();
void __cdecl operator_delete(void* p) throw();

namespace std {
template <class T>
struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    bool empty();
    struct Iter {
        const vector* c;
        T* p;
        __forceinline Iter& operator+=(int n) {
            if (!(p + n <= c->last && p + n >= c->first)) { _invalid_parameter_noinfo(); }
            p += n;
            return *this;
        }
        __forceinline Iter& operator-=(int n) { return *this += -n; }
        __forceinline Iter operator-(int n) const {
            Iter t = *this;
            return t -= n;
        }
        __forceinline T& operator*() const {
            if (!(p < c->last)) { _invalid_parameter_noinfo(); }
            return *p;
        }
    };
    __forceinline Iter endIt() {
        Iter i; i.p = last; i.c = this;
        if (!(first <= i.p)) { _invalid_parameter_noinfo(); }
        return i;
    }
    T& back() {
        Iter it = endIt();
        Iter r = it - 1;
        return *r;
    }
    void pop_back() {
        if ((first == 0 ? 0 : last - first) != 0) {
            --last;
        }
    }
    void _Tidy() throw() {
        if (first != 0) {
            operator_delete(first);
        }
        first = 0;
        last = 0;
        end = 0;
    }
    ~vector() throw() { _Tidy(); }
};
}

namespace Multithreading {
class ReferencedObject {
public:
    virtual ~ReferencedObject();
};

class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
    char pad[0x20];
};

class SynchSafeDeleteQueue {
public:
    ~SynchSafeDeleteQueue();
    std::vector<void*> queue;
    Mutex drainMutex;
    Mutex addMutex;
    unsigned char flag;
};
}

// FUNCTION: 0x004CAC60
Multithreading::SynchSafeDeleteQueue::~SynchSafeDeleteQueue()
{
    while (!queue.empty()) {
        void*& p = queue.back();
        if (p != 0) {
            delete (Multithreading::ReferencedObject*)p;
        }
        queue.pop_back();
    }
}
