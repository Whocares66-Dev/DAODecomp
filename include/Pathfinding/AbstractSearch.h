#pragma once
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
void __cdecl _invalid_parameter_noinfo();
namespace ECMemory { void operator_delete(void* p) throw(); }
#ifndef DAO_PATHFINDING_VECTOR_DEFINED
#define DAO_PATHFINDING_VECTOR_DEFINED
namespace std {
struct _Container_base {};
struct _Iterator_base {
    const _Container_base* owner;
    __forceinline _Iterator_base() : owner(0) {}
};
template<class T>
class vector : public _Container_base {
public:
    vector() : first(0), last(0), capacityEnd(0) {}
    struct _Iter {
        vector* c; T* p;
        _Iter(vector* c_, T* p_) : c(c_), p(p_) {}
    };
    _Iter erase(_Iter a, _Iter b);
    void FUN_0072C730(int n);
    void resize(unsigned int count, T value);
    unsigned size();
    void _Tidy() throw() {
        if (first != 0) ECMemory::operator_delete(first);
        first = 0; last = 0; capacityEnd = 0;
    }
    ~vector() { _Tidy(); }

    class const_iterator : public _Iterator_base {
    public:
        __forceinline const vector* container() const { return static_cast<const vector*>(owner); }
        T* ptr;
        __forceinline const_iterator() : ptr(0) {}
        __forceinline const_iterator(T* p, const vector* v) {
            if (!(v != 0 && v->first <= p && p <= v->last)) _invalid_parameter_noinfo();
            owner=v; ptr=p;
        }
        __forceinline bool operator==(const const_iterator& rhs) const {
            if (!(container() != 0 && container() == rhs.container())) _invalid_parameter_noinfo();
            return ptr == rhs.ptr;
        }
        __forceinline const T& operator*() const {
            if (container() == 0) _invalid_parameter_noinfo();
            if (!(ptr < container()->last)) _invalid_parameter_noinfo();
            return *ptr;
        }
        __forceinline const_iterator& operator++() {
            if (container() == 0) _invalid_parameter_noinfo();
            if (!(ptr < container()->last)) _invalid_parameter_noinfo();
            ++ptr; return *this;
        }
    };
    class iterator : public const_iterator {
    public:
        __forceinline iterator() {}
        __forceinline iterator(T* p, const vector* owner) : const_iterator(p, owner) {}
        __forceinline T& operator*() const { return const_cast<T&>(const_iterator::operator*()); }
        __forceinline iterator& operator++() { const_iterator::operator++(); return *this; }
    };
    __forceinline iterator begin() { return iterator(first, this); }
    __forceinline iterator end() { return iterator(last, this); }
    __forceinline const_iterator begin() const { return const_iterator(first,this); }
    __forceinline const_iterator end() const { return const_iterator(last,this); }
    int unk0;
    T* first;
    T* last;
    T* capacityEnd;
};
}

#endif
#include <Pathfinding/SearchEnvironment.h>
#include <EC/ITimer.h>
namespace Pathfinding {
struct Quad { float priority; float costSoFar; unsigned id; unsigned parent; };
class AStarSearch {
public:
    AStarSearch();
    ~AStarSearch() throw();
    Quad* HeapFront(Quad* result);
    void HeapPop();
    void HeapPush(const Quad& node);
    void HeapPush(void* node);
    void HeapUpdate(void* node);
    void Clear();
    int NodeState(Quad* node);
    void BuildPath(const Quad* node, std::vector<unsigned>* route);
    std::vector<unsigned> heap;
    char pad10[0x40];
};
class AbstractSearch : public AStarSearch {
public:
    AbstractSearch();
    void PushOpenNode(void* cur, float* node, void* env, unsigned goal);
    void RelaxOpenNode(void* cur, float* node, void* env, unsigned goal);
    void Search(SearchEnvironment* env, unsigned start, unsigned goal, std::vector<unsigned>* route, EC::ITimer* timer, float timeLimit);
    unsigned expanded;
    std::vector<unsigned> neighbours;
};
}
