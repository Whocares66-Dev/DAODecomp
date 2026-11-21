void __cdecl _invalid_parameter_noinfo();
namespace Multithreading { template<class T> class SynchSafePointer { public: void* p; int x; SynchSafePointer(void*); SynchSafePointer(const SynchSafePointer&); ~SynchSafePointer() {} }; }
namespace General { typedef Multithreading::SynchSafePointer<int> SafePointer; }
namespace std {
template<class T> inline void swap(T& a,T& b) { T t=a; a=b; b=t; }
template<class T> class vector {
public:
 struct iterator { const vector* c; T* p; iterator(T* q,const vector* v) { if (!(v == 0 || (v->first <= q && q <= v->last))) _invalid_parameter_noinfo(); c=v; p=q; } };
 struct allocator { bool operator==(const allocator&) const { return true; } } alloc; T* first; T* last; T* end;
 vector() : first(0),last(0),end(0) {}
 ~vector() { _Tidy(); }
 void _Tidy();
 iterator erase(iterator,iterator);
 void resize(unsigned int,T);
 vector(const vector&); vector& operator=(const vector&);
 void swap(vector& r) { if (alloc == r.alloc) { std::swap(first,r.first); std::swap(last,r.last); std::swap(end,r.end); } else { vector t=*this; *this=r; r=t; } }
 void Clear(bool release);
};
}
// FUNCTION: 0x004F7F00
void std::vector<General::SafePointer>::Clear(bool release) {
 if (release) {
  erase(iterator(first,this),iterator(last,this));
  vector tmp;
  tmp.swap(*this);


 } else if (first && (unsigned int)(last-first) > 0) resize(0,T(0));
}





