void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
};
template<class T> class _Vector_const_iterator {
public:
    const vector<T>* _Mycont;
    T* _Myptr;
    _Vector_const_iterator& operator++() {
        if (_Mycont == 0) _invalid_parameter_noinfo();
        if (!(_Myptr < _Mycont->_Mylast)) _invalid_parameter_noinfo();
        ++_Myptr;
        return *this;
    }
};
}
// FUNCTION: 0x00503BD0 std::_Vector_const_iterator<?*>::operator++
template class std::_Vector_const_iterator<void*>;
