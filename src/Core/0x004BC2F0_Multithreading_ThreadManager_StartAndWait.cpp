#include "Multithreading/Thread.h"  // verified class header (tools/adopt.py)
void __cdecl _invalid_parameter_noinfo();
namespace Multithreading {

class Event { public: bool Wait(unsigned int timeoutMs); char pad0[5]; bool unk5; };
}
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* limit;
    class iterator {
    public:
        ECDynArray* cont;
        T* ptr;
        __forceinline iterator(T* p, ECDynArray* v) {
            if (!(v == 0 || (v->first <= p && p <= v->last))) _invalid_parameter_noinfo();
            cont = v;
            ptr = p;
        }
        __forceinline T& operator*() const {
            if (cont == 0) _invalid_parameter_noinfo();
            if (!(ptr < cont->last)) _invalid_parameter_noinfo();
            return *ptr;
        }
        __forceinline iterator& operator+=(int off) {
            if (cont == 0) _invalid_parameter_noinfo();
            if (!(ptr + off <= cont->last && ptr + off >= cont->first)) _invalid_parameter_noinfo();
            ptr += off;
            return *this;
        }
        __forceinline iterator operator-(int off) const {
            iterator tmp = *this;
            return tmp += -off;
        }
    };
    unsigned size() const { return first == 0 ? 0 : last - first; }
    bool empty() const { return size() == 0; }
    iterator begin() { return iterator(first, this); }
    iterator end() { return iterator(last, this); }
    T& front() { return *begin(); }
    T& back() { return *(end() - 1); }
    T* Begin() { return !empty() ? &front() : 0; }
    T* End() { return !empty() ? &back() + 1 : 0; }
};
}
namespace Multithreading {
class ThreadManager {
public:
    virtual ~ThreadManager();
    ECBase::ECDynArray<Thread*> ThreadManager_data;
    char pad1[0x4c];
    Event event;
    void StartAndWait();
};
}
// FUNCTION: 0x004BC2F0
void Multithreading::ThreadManager::StartAndWait() {
    for (Thread** cur = ThreadManager_data.Begin(); cur != ThreadManager_data.End(); ++cur) {
        (*cur)->Resume();
    }
    event.unk5 = true;
    event.Wait(0xffffffff);
}
