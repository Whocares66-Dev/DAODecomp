namespace std {
struct wstring {
    char data[0x1c];
    void operator=(const wstring& o);
};
}

struct OnlineRec24 {
    int a;
    int b;
    std::wstring s;
    OnlineRec24& operator=(const OnlineRec24& o) { a = o.a; b = o.b; s = o.s; return *this; }
};

namespace std {
// FUNCTION: 0x00475730 std::_Copy_backward_opt<OnlineRec24*,OnlineRec24*>
template <class _BI1, class _BI2>
inline _BI2 _Copy_backward_opt(_BI1 _First, _BI1 _Last, _BI2 _Dest) {
    if (_First != _Last) {
        do {
            --_Last;
            --_Dest;
            *_Dest = *_Last;
        } while (_Last != _First);
        return _Dest;
    }
    return _Dest;
}
}

template OnlineRec24* std::_Copy_backward_opt<OnlineRec24*, OnlineRec24*>(OnlineRec24*, OnlineRec24*, OnlineRec24*);
