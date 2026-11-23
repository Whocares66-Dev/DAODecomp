#pragma once
#include "ScriptVariableNames/String.h"
#include <memory>
#include <string.h>
#include "Math/VectorUA4f.h"

namespace std {
template<class T> struct vector;
template<class T> struct _Vector_iterator {
    const vector<T>* _Mycont; T* _Myptr;
    _Vector_iterator(T* ptr, const vector<T>* owner) {
        if (!(owner && owner->first <= ptr && ptr <= owner->last)) _invalid_parameter_noinfo();
        _Mycont = owner; _Myptr = ptr;
    }
};
template<class T> struct vector {
    int unk0; T* first; T* last; T* end;
    vector(unsigned); vector(const vector&);
    void push_back(const T&);
    void resize(unsigned);
    void _Tidy() throw(); ~vector() { _Tidy(); }
    static T s_default;
    typedef _Vector_iterator<T> iterator;
    iterator insert(iterator, const T&);
    __forceinline unsigned size() const { if (first == 0) return 0; return last-first; }
    unsigned capacity() const { return first ? end-first : 0; }
    __forceinline T* _Ufill(T* ptr, unsigned count, const T& value) {
        std::allocator<T> alloc;
        stdext::unchecked_uninitialized_fill_n(ptr, count, value, alloc);
        return ptr + count;
    }
    void appendEmpty(const T& empty) {
        if (first && size() < (unsigned)(end-first)) { last = _Ufill(last, 1, T()); }
        else { insert(iterator(last, this), empty); }
    }
    __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& Get(unsigned i) { if (i < size()) return (*this)[i]; return s_default; }
};
}
struct Elem20 { int data[5]; };
struct Elem14 { int data[5]; };
namespace std {
template<> struct vector<Elem14> { int pad[4]; ~vector() throw(); };
template<class K, class V> struct map {
    struct node { node* next; };
    struct iterator { map* owner; node* ptr; };
    int unk0; node* head; int count; int unkC;
    iterator erase(iterator first, iterator last);
    ~map() throw() { iterator first = {this, head->next}; iterator last = {this, head}; erase(first, last); operator delete(head); head = 0; count = 0; }
};
}
struct Map {
    std::map<unsigned int, Math::VectorUA4f> values;
    std::vector<Elem14> others;
    Map(std::vector<Elem20>);
    __forceinline ~Map() {}
};
class ScriptVariableNames {
public:
    struct Entry;
    std::vector<Entry*> entries;
    union { Entry* buckets[4096]; char names[0x4000]; };
    int unk4010;
    Map group;
    static ScriptVariableNames s_instance;
    static void RegisterEntry(Entry* entry);
    static void RegisterWellKnown();
    static Entry* CreateEntry(ScriptVariableNames*, wchar_t*, unsigned, Entry*);
    __forceinline Entry* GetEntry(unsigned index) { return entries.Get(index); }
    ScriptVariableNames();
    ~ScriptVariableNames();
};

#include "ScriptVariableNames/Entry.h"
