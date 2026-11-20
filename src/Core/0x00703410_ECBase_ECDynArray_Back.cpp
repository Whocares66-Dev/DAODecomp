void __cdecl _invalid_parameter_noinfo();

struct ScriptVariable {
    int pad[5];
};

namespace ECBase {

// Checked iterator in the shape of the sibling 0x00401740 (_SECURE_SCL style)
template<class T> class ECDynArray;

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
    void* Back();
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    int pad0;
    T* first;
    T* last;
    static T s_default;
};
}

// FUNCTION: 0x00703410
void* ECBase::ECDynArray<ScriptVariable>::Back()
{
    if (first != 0) {
        ScriptVariable* end = last;
        if (size() != 0) {
            CheckedDynIter<ScriptVariable> it(end, this);
            return &*(it - 1);
        }
    }
    return &s_default;
}
