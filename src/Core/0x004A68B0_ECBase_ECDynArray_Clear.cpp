void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring&);
    ~wstring();
    int pad[7];
};

template<class T> class allocator {
public:
};
template<class T> inline bool operator==(const allocator<T>&, const allocator<T>&) { return true; }

template<class T> inline void swap(T& l, T& r) { T t = l; l = r; r = t; }

template<class T> class vector {
public:
    struct iterator {
        const vector* _Mycont;
        T* _Myptr;
        __forceinline iterator(T* p, const vector* c) {
            if (!(c != 0 && c->_Myfirst <= p && p <= c->_Mylast)) {
                _invalid_parameter_noinfo();
            }
            _Mycont = c;
            _Myptr = p;
        }
    };
    vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    ~vector();
    iterator begin() { return iterator(_Myfirst, this); }
    iterator end() { return iterator(_Mylast, this); }
    unsigned int size() const { return _Myfirst == 0 ? 0 : _Mylast - _Myfirst; }
    bool empty() const { return size() == 0; }
    iterator erase(iterator first, iterator last);
    void resize(unsigned int n) { resize(n, T()); }
    void resize(unsigned int n, T val);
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

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool release);
};
}

// FUNCTION: 0x004A68B0
template<class T> void ECBase::ECDynArray<T>::Clear(bool release)
{
    std::vector<T>& v = *this;
    if (release) {
        v.erase(v.begin(), v.end());
        std::vector<T> tmp;
        tmp.swap(v);
    } else {
        if (!v.empty()) {
            v.resize(0);
        }
    }
}

template void ECBase::ECDynArray<std::wstring>::Clear(bool);
