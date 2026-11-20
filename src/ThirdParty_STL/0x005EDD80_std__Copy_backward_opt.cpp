namespace std {
struct wstring {
    int pad[7];
    wstring& operator=(const wstring& other);
};

template<class _BI1, class _BI2>
_BI2 _Copy_backward_opt(_BI1 _First, _BI1 _Last, _BI2 _Dest)
{
    while (_First != _Last)
        *--_Dest = *--_Last;
    return _Dest;
}
}

struct Elem2C {
    std::wstring text;
    int a, b, c;
    unsigned char d, e, f, g;
};

// FUNCTION: 0x005EDD80 std::_Copy_backward_opt<Elem2C*,Elem2C*>
template Elem2C* std::_Copy_backward_opt<Elem2C*, Elem2C*>(Elem2C*, Elem2C*, Elem2C*);
