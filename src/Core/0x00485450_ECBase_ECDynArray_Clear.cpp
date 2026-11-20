void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};

template<class T> inline void swap(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

template<class T> class allocator {
public:
    bool operator==(const allocator&) const { return true; }
};

template<class T> class vector {
public:
    class iterator {
    public:
        __forceinline iterator(T* p, const vector* c) {
            if (!(c != 0 && c->_Myfirst <= p && p <= c->_Mylast)) {
                _invalid_parameter_noinfo();
            }
            _Mycont = c;
            _Myptr = p;
        }
        const vector* _Mycont;
        T* _Myptr;
    };

    vector() { _Myfirst = 0; _Mylast = 0; _Myend = 0; }
    ~vector() { _Tidy(); }
    void _Tidy();
    iterator begin() { return iterator(_Myfirst, this); }
    iterator end() { return iterator(_Mylast, this); }
    iterator erase(iterator first, iterator last);
    void resize(unsigned int n, T value);
    void resize(unsigned int n) { resize(n, T()); }
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    bool empty() const { return size() == 0; }
    vector(const vector& r);
    vector& operator=(const vector& r);
    void swap(vector& r) {
        if (_Alval == r._Alval) {
            std::swap(_Myfirst, r._Myfirst);
            std::swap(_Mylast, r._Mylast);
            std::swap(_Myend, r._Myend);
        } else {
            vector ts = *this;
            *this = r;
            r = ts;
        }
    }

    allocator<T> _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
};
}

struct OnlineRec24 {
    int a;
    int b;
    std::wstring text;
};

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool freeMemory);
};
}

// FUNCTION: 0x00485450
void ECBase::ECDynArray<OnlineRec24>::Clear(bool freeMemory)
{
    if (freeMemory) {
        erase(begin(), end());
        std::vector<OnlineRec24>().swap(*this);
        return;
    }
    if (!empty()) {
        resize(0);
    }
}
