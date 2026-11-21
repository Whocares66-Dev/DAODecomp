#pragma once
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
extern "C" void _invalid_parameter_noinfo();
void operator delete(void*) throw();
void* operator new(size_t);
void* operator_new(unsigned int);
class MeleeRing;
namespace std {
template<class A, class B> struct pair { A first; B second; };
template<class T> __forceinline void swap(T& a,T& b) { T t=a; a=b; b=t; }
template<class T> struct vector {
    void* _Myfirstiter; T* first; T* last; T* end;
    vector() : first(0), last(0), end(0) {}
    vector(unsigned int);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    unsigned int size() const;
    __forceinline unsigned int _Size() const { return first == 0 ? 0 : (unsigned int)(last-first); }
    T& operator[](unsigned int i) { if (!(i < _Size())) _invalid_parameter_noinfo(); return first[i]; }
    void resize(unsigned int); void resize(unsigned int,T);
    void clear() { T* l=last; if (first>l) _invalid_parameter_noinfo(); T* f=first; if (f>last) _invalid_parameter_noinfo(); if (f!=l) { int n=last-l; T* p=f+n; if (n>0) memmove_s(f,n*sizeof(T),l,n*sizeof(T)); last=p; } }
    vector(const vector&); vector& operator=(const vector&);
    void swap(vector& other) { if (equal(other)) { std::swap(first,other.first); std::swap(last,other.last); std::swap(end,other.end); } else { vector tmp(*this); *this=other; other=tmp; } }
    bool equal(const vector&) const { return true; }
};
}
struct TemporaryRings {
    void* unk0; MeleeRing** first; MeleeRing** last; MeleeRing** end;
    TemporaryRings(unsigned n=0) : first(0), last(0), end(0) { if (n) first=(MeleeRing**)operator new(n*sizeof(MeleeRing*)); }
    ~TemporaryRings() throw() { if (first) operator delete(first); }
    TemporaryRings(const TemporaryRings&); TemporaryRings& operator=(const TemporaryRings&);
    bool equal(const TemporaryRings&) const { return true; }
    void swap(TemporaryRings& other) { if (equal(other)) { std::swap(first,other.first); std::swap(last,other.last); std::swap(end,other.end); } else { TemporaryRings tmp(*this); *this=other; other=tmp; } }
};
namespace ECBase { template<class T> struct ECDynArray { static T s_default; }; }
template<class T> struct FixedArray { T* data; unsigned count; void Resize(unsigned); };
struct Vector3 { float x,y,z; };
__declspec(align(16)) struct Vec4f { float x,y,z,w; };
class MeleeRing { public:
    Vector3 position; int unkC; float radius; char pad14[0x3c];
    MeleeRing(); ~MeleeRing() throw();
    void ClearBody(unsigned); void ReleaseClaim(unsigned); void GetBodiesInArc(void*,float,float);
    static void* operator new(unsigned int size) { return operator_new(size); }
};
class MeleeRings { public:
    std::vector<MeleeRing*> rings;
    static std::pair<unsigned,float> s_emptyEdgeKey;
    MeleeRings(); ~MeleeRings(); void DestroyRings();
    void ClearBody(unsigned); void BuildEdgeDistanceKeys(FixedArray<std::pair<unsigned,float> >*,Vec4f*);
    void ReleaseClaim(unsigned); void GetBodiesInArc(void*,float,float,unsigned); void Clear(bool);
    MeleeRing* At(unsigned);
    __forceinline MeleeRing*& Slot(unsigned i) { if (i < rings._Size()) return rings[i]; return ECBase::ECDynArray<MeleeRing*>::s_default; }
};



