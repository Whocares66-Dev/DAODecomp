void __cdecl _invalid_parameter_noinfo();

namespace Graphics { class MaterialState; }

namespace Multithreading {
template<class T>
struct SynchSafePointer {
    T* p;
    int unk4;
};
}

namespace std {
template<class T> class vector;

template<class T> struct CheckedVecIter {
    const vector<T>* _Mycont;
    T* _Myptr;

    __forceinline CheckedVecIter(T* p, const vector<T>* c) {
        if (!(c != 0 && (T*)c->first <= p && p <= (T*)c->last)) {
            _invalid_parameter_noinfo();
        }
        _Mycont = c;
        _Myptr = p;
    }

    __forceinline CheckedVecIter operator-(int off) const {
        CheckedVecIter tmp = *this;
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

template<class T> class vector {
public:
    T& back();
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    int pad0;
    T* first;
    T* last;
    static T s_default;
};
}

// FUNCTION: 0x004FBF90
template<>
Multithreading::SynchSafePointer<Graphics::MaterialState>& std::vector<Multithreading::SynchSafePointer<Graphics::MaterialState> >::back()
{
    if (first != 0) {
        Multithreading::SynchSafePointer<Graphics::MaterialState>* end = last;
        if (size() != 0) {
            CheckedVecIter<Multithreading::SynchSafePointer<Graphics::MaterialState> > it(end, this);
            return *(it - 1);
        }
    }
    return s_default;
}
