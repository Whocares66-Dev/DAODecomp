#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
namespace Gff4 {  }
void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class allocator {};
template<class T, class A = allocator<T> > class vector;
template<class T, class A> class _Vector_const_iterator {
public:
    vector<T,A>* _Mycont;
    T* _Myptr;
    _Vector_const_iterator(T* p, vector<T,A>* c) {
        if (!(c->first <= p && p <= c->last)) _invalid_parameter_noinfo();
        _Mycont = c;
        _Myptr = p;
    }
    _Vector_const_iterator& operator+=(int n) {
        if (!(_Myptr + n <= _Mycont->last && _Myptr + n >= _Mycont->first))
            _invalid_parameter_noinfo();
        _Myptr += n;
        return *this;
    }
};
template<class T, class A> class _Vector_iterator : public _Vector_const_iterator<T,A> {
public:
    _Vector_iterator(T* p, vector<T,A>* c): _Vector_const_iterator<T,A>(p,c) {}
    _Vector_iterator& operator+=(int n) {
        (*(_Vector_const_iterator<T,A>*)this) += n;
        return *this;
    }
    _Vector_iterator operator+(int n) const {
        _Vector_iterator tmp = *this;
        return tmp += n;
    }
};
template<class T, class A> class vector {
public:
    int unk0;
    T* first;
    T* last;
    typedef _Vector_iterator<T,A> iterator;
    unsigned size() const { return first == 0 ? 0 : last - first; }
    iterator begin() { return iterator(first,this); }
    iterator insert(iterator where, const T& val);
    void push_back(const T& val);
};
}
class GameModeController {
public:
    void InsertRequest(const Gff4::StructReader& value, unsigned index);
};
// FUNCTION: 0x00641220
void GameModeController::InsertRequest(const Gff4::StructReader& value, unsigned index) {
    std::vector<Gff4::StructReader>* requests = (std::vector<Gff4::StructReader>*)this;
    if (index < requests->size()) {
        std::vector<Gff4::StructReader>::iterator where = requests->begin() + index;
        requests->insert(where, value);
    }
    else
        requests->push_back(value);
}

