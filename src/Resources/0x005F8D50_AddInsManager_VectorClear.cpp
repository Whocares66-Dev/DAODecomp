#include "Legacy/AddInRecordStandIns.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> inline void swap(T& a, T& b) { T tmp = a; a = b; b = tmp; }
// The checked vector specialization uses the VC8 checked-iterator layout.
template<> class vector<AddInRecord> {
public:
    struct iterator {
        vector* owner;
        AddInRecord* ptr;
        iterator(AddInRecord* p, vector* v) {
            if (!(v != 0 && v->first <= p && p <= v->last)) _invalid_parameter_noinfo();
            owner = v; ptr = p;
        }
    };
    int allocator;
    AddInRecord* first;
    AddInRecord* last;
    AddInRecord* limit;
    vector() : first(0), last(0), limit(0) {}
    vector(const vector&);
    vector& operator=(const vector&);
    void _Tidy();
    ~vector() { _Tidy(); }
    iterator begin() { return iterator(first, this); }
    iterator end() { return iterator(last, this); }
    iterator erase(iterator first, iterator last);
    bool empty() const { return (first == 0 ? 0 : last - first) == 0; }
    void resize(unsigned int size, AddInRecord value = AddInRecord());
    void swap(vector& other) {
        if (allocatorsEqual(other)) {
            std::swap(first, other.first);
            std::swap(last, other.last);
            std::swap(limit, other.limit);
        } else {
            vector tmp = *this; *this = other; other = tmp;
        }
    }
    bool allocatorsEqual(const vector&) const { return true; }
};
}

class AddInsManager {
public:
    template<class T> void VectorClear(bool freeStorage);
};

// FUNCTION: 0x005F8D50
template<class T> void AddInsManager::VectorClear(bool freeStorage)
{
    std::vector<T>& v = *(std::vector<T>*)this;
    if (freeStorage) {
        v.erase(v.begin(), v.end());
        std::vector<T> tmp;
        tmp.swap(v);
    } else {
        if (!v.empty()) {
            v.resize(0);
        }
    }
}

template void AddInsManager::VectorClear<AddInRecord>(bool);
