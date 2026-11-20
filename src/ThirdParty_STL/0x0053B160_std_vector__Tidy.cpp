void __cdecl operator_delete(void* p);

namespace std {
// 16-byte element: a std::vector<void*> (three pointers and the allocator slot)
template<class T> class vector {
public:
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    // FUNCTION: 0x0053B160 std::vector<std::vector<?>>::_Tidy
    void _Tidy();
};

template<> class vector<void*> {
public:
    int unk0;
    void** _Myfirst;
    void** _Mylast;
    void** _Myend;
    void _Tidy();
};
}

template<class T> void std::vector<T>::_Tidy()
{
    if (_Myfirst != 0) {
        T* last = _Mylast;
        for (T* p = _Myfirst; p != last; p = p + 1)
            p->_Tidy();
        operator_delete(_Myfirst);
    }
    _Myfirst = 0;
    _Mylast = 0;
    _Myend = 0;
}

template class std::vector<std::vector<void*> >;
