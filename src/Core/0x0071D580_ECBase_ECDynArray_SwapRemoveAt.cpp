void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    void resize(unsigned int n, T v);
};
}

namespace ECBase {
template<class T> class ECDynArray;

// Checked iterator in the shape of the sibling 0x00814460 / 0x008143F0 (_SECURE_SCL style)
template<class T> struct CheckedDynIter {
    const ECDynArray<T>* _Mycont;
    T* _Myptr;

    __forceinline CheckedDynIter(T* p, const ECDynArray<T>* c) {
        if (!(c != 0 && (T*)c->first <= p && p <= (T*)c->last)) {
            _invalid_parameter_noinfo();
        }
        _Mycont = c;
        _Myptr = p;
    }

    __forceinline CheckedDynIter operator+(int off) const {
        CheckedDynIter tmp = *this;
        if (!(tmp._Mycont != 0)) {
            _invalid_parameter_noinfo();
        }
        if (!(tmp._Myptr + off <= (T*)tmp._Mycont->last && tmp._Myptr + off >= (T*)tmp._Mycont->first)) {
            _invalid_parameter_noinfo();
        }
        tmp._Myptr += off;
        return tmp;
    }

    __forceinline CheckedDynIter operator-(int off) const {
        CheckedDynIter tmp = *this;
        if (!(tmp._Mycont != 0)) {
            _invalid_parameter_noinfo();
        }
        if (!(tmp._Myptr - off <= (T*)tmp._Mycont->last && tmp._Myptr - off >= (T*)tmp._Mycont->first)) {
            _invalid_parameter_noinfo();
        }
        tmp._Myptr -= off;
        return tmp;
    }

    T& operator*() const {
        if (!(_Mycont != 0)) {
            _invalid_parameter_noinfo();
        }
        if (!(_Myptr < (T*)_Mycont->last)) {
            _invalid_parameter_noinfo();
        }
        return *_Myptr;
    }
};

template<class T> class ECDynArray {
public:
    void SwapRemoveAt(unsigned int index);
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    int pad0;
    T* first;
    T* last;
};
}

// FUNCTION: 0x0071D580
void ECBase::ECDynArray<void*>::SwapRemoveAt(unsigned int index)
{
    if (first == 0) {
        return;
    }
    if (!(index < size())) {
        return;
    }
    CheckedDynIter<void*> it(last, this);
    void** src = &*(it - 1);
    CheckedDynIter<void*> begin(first, this);
    CheckedDynIter<void*> dst = begin + index;
    *dst = *src;
    int n = first == 0 ? 0 : (int)(last - first);
    ((std::vector<int>*)this)->resize(n - 1, 0);
}

