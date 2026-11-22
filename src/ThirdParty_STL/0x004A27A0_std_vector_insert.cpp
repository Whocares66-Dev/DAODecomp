#include "AddInItem.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class allocator;
template<class T, class A> struct _Vector_iterator;
template<> struct vector<AddInItem> {
    int _Alval;
    AddInItem* _Myfirst;
    AddInItem* _Mylast;
    AddInItem* _Myend;
    typedef _Vector_iterator<AddInItem, allocator<AddInItem> > iterator;
    unsigned size() const { return _Myfirst == 0 ? 0 : _Mylast - _Myfirst; }
    iterator begin();
    void _Insert_n(iterator, unsigned, const AddInItem&);
    iterator insert(iterator, const AddInItem&);
};

template<class T, class A> struct _Vector_iterator {
    const vector<T>* _Mycont;
    T* _Myptr;
    _Vector_iterator(T* ptr, const vector<T>* owner) {
        if (!(owner != 0 && owner->_Myfirst <= ptr && ptr <= owner->_Mylast))
            _invalid_parameter_noinfo();
        _Mycont = owner;
        _Myptr = ptr;
    }
    int operator-(const _Vector_iterator& right) const {
        if (!(_Mycont != 0 && _Mycont == right._Mycont))
            _invalid_parameter_noinfo();
        return _Myptr - right._Myptr;
    }
    _Vector_iterator& operator+=(int off) {
        if (!(_Mycont != 0)) _invalid_parameter_noinfo();
        if (!(_Myptr + off <= _Mycont->_Mylast && _Myptr + off >= _Mycont->_Myfirst))
            _invalid_parameter_noinfo();
        _Myptr += off;
        return *this;
    }
    _Vector_iterator operator+(int off) const {
        _Vector_iterator tmp = *this;
        return tmp += off;
    }
};
__forceinline vector<AddInItem>::iterator vector<AddInItem>::begin() {
    return iterator(_Myfirst, this);
}
}

// FUNCTION: 0x004A27A0 std::vector<AddInItem>::insert
std::vector<AddInItem>::iterator std::vector<AddInItem>::insert(iterator where, const AddInItem& value) {
    unsigned off = size() == 0 ? 0 : where - begin();
    _Insert_n(where, 1, value);
    return begin() + off;
}

