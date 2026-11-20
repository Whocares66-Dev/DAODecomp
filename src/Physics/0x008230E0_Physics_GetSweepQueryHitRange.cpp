#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* capacity;
    class iterator {
    public:
        vector* container;
        T* ptr;
        __forceinline iterator(T* p, vector* v) : container(v), ptr(p) {
            if (!v || v->first > p || p > v->last) _invalid_parameter_noinfo();
        }
        __forceinline T& operator*() const {
            if (!container) _invalid_parameter_noinfo();
            if (ptr >= container->last) _invalid_parameter_noinfo();
            return *ptr;
        }
        __forceinline iterator& operator+=(int n) {
            if (!container) _invalid_parameter_noinfo();
            if (ptr + n > container->last || ptr + n < container->first) _invalid_parameter_noinfo();
            ptr += n;
            return *this;
        }
        __forceinline iterator operator-(int n) const {
            iterator temp = *this;
            temp += -n;
            return temp;
        }
    };
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline iterator begin() { return iterator(first, this); }
    __forceinline iterator end() { return iterator(last, this); }
    __forceinline T& front() { return *begin(); }
    __forceinline T& back() { return *(end() - 1); }
};
}
class Physics {
public:
    std::vector<NxSweepQueryHit> hits;
    void GetSweepQueryHitRange(NxSweepQueryHit** begin, NxSweepQueryHit** end);
};
// FUNCTION: 0x008230E0
void Physics::GetSweepQueryHitRange(NxSweepQueryHit** begin, NxSweepQueryHit** end) {
    if (hits.size()) {
        *begin = &hits.front();
        *end = &hits.back() + 1;
    } else {
        *begin = 0;
        *end = 0;
    }
}
