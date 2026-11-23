#pragma once
#include <xutility>

// VC8 standard containers shared by the scene and its wind world.
namespace std {
class wstring { public: int data[7]; ~wstring(); wstring operator+(const wchar_t*) const; };
template<class T> struct allocator {};
template<class T,class A=allocator<T> > class vector;
template<class T,class A> class _Vector_const_iterator {
public:
 const vector<T,A>* _Mycont; T* _Myptr;
 _Vector_const_iterator(T* p,const vector<T,A>* c) {
  if (!(c != 0 && c->first <= p && p <= c->last)) _invalid_parameter_noinfo();
  _Mycont=c; _Myptr=p;
 }
 T& operator*() const { if (_Mycont == 0) _invalid_parameter_noinfo(); if (!(_Myptr < _Mycont->last)) _invalid_parameter_noinfo(); return *_Myptr; }
 _Vector_const_iterator& operator+=(int n) { if (_Mycont == 0) _invalid_parameter_noinfo(); if (!(_Myptr+n <= _Mycont->last && _Myptr+n >= _Mycont->first)) _invalid_parameter_noinfo(); _Myptr+=n; return *this; }
 int operator-(const _Vector_const_iterator& b) const { return _Myptr-b._Myptr; }
};
template<class T,class A> class _Vector_iterator:public _Vector_const_iterator<T,A> {
public:
 _Vector_iterator(T* p,const vector<T,A>* c):_Vector_const_iterator<T,A>(p,c) {}
 _Vector_iterator& operator-=(int n) { return (*this += -n); }
 _Vector_iterator& operator+=(int n) { _Vector_const_iterator<T,A>::operator+=(n); return *this; }
 _Vector_iterator operator-(int n) const { _Vector_iterator tmp=*this; return tmp-=n; }
 int operator-(const _Vector_iterator& b) const { return this->_Myptr-b._Myptr; }
};
template<class T,class A> class vector {
public:
 int unk0; union {T* first;T* _Myfirst;}; union {T* last;T* _Mylast;}; union {T* capacity;T* _Myend;};
 vector(unsigned); void _Tidy() throw(); ~vector() { _Tidy(); } void resize(unsigned); void push_back(const T&);
 typedef _Vector_iterator<T,A> iterator;
 unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
 bool empty() const { return size()==0; }
 iterator begin() { return iterator(first,this); } iterator end() { return iterator(last,this); }
 T& front() { return *begin(); }
 T* Begin() { return !this->empty() ? &this->front() : 0; }
 T* data() { T* p=first; unsigned n=p==0?0:last-p; if(n>0) { if(p>last) _invalid_parameter_noinfo(); if(p>=last) _invalid_parameter_noinfo(); return p; } return 0; }
 T& operator[](unsigned i) { if (!(i<size())) _invalid_parameter_noinfo(); return first[i]; }
};
template<class T> struct _Tree_iterator { int pad[2]; };
template<class T> struct list {
 int unk0; void* head; unsigned size; T defaultValue;
 struct iterator { const list* container; void* node; };
 ~list() throw(); void clear() throw(); void push_back(const T&);
};
template<class It,class Diff,class Pred> void _Sort(It,It,Diff,Pred);
template<class It,class Pred> __forceinline void sort(It first,It last,Pred pred) { _Sort(first._Myptr,last._Myptr,last-first,pred); }
}
