#include <string.h>
void __cdecl _invalid_parameter_noinfo();
void operator delete(void*) throw();
void* operator new(size_t);
class MeleeRing { public: ~MeleeRing() throw(); };
namespace std {
template<class T> __forceinline void swap(T& a, T& b) { T t = a; a = b; b = t; }
template<class T> class vector {
public:
    void* unk0; T* first; T* last; T* end;
    vector(unsigned int n = 0) : first(0), last(0), end(0) { if (n) first = (T*)operator new(n*sizeof(T)); }
    ~vector() throw() { if (first) operator delete(first); }
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last-first); }
    T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    void resize(unsigned int, T);
    void clear() {
        T* l = last;
        if (first > l) _invalid_parameter_noinfo();
        T* f = first;
        if (f > last) _invalid_parameter_noinfo();
        if (f != l) {
            int n = last-l;
            T* p = f+n;
            if (n > 0) memmove_s(f, n*sizeof(T), l, n*sizeof(T));
            last = p;
        }
    }
    vector(const vector&); vector& operator=(const vector&);
    void swap(vector& other) { if (equal(other)) { std::swap(first, other.first); std::swap(last, other.last); std::swap(end, other.end); } else { vector tmp(*this); *this = other; other = tmp; } }
    bool equal(const vector&) const { return true; }
};
}
class MeleeRings { public: std::vector<MeleeRing*> rings; void Clear(bool freeStorage); };
// FUNCTION: 0x007CCAE0
void MeleeRings::Clear(bool freeStorage) {
    unsigned int count = rings.size();
    for (unsigned int i = 0; i < count; ++i) {
        MeleeRing* ring = rings[i];
        if (ring != 0) { ring->~MeleeRing(); operator delete(ring); }
    }
    if (freeStorage) {
        rings.clear();
        std::vector<MeleeRing*>().swap(rings);
    } else {
        rings.resize(0, 0);
    }
}





