void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray;

// Checked iterator as in the matched sibling 0x00549A00 (ECDynArray::back)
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
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T* begin() const {
        if (first == 0 || size() == 0) {
            return 0;
        }
        CheckedDynIter<T> it(first, this);
        return &*it;
    }
    T* end() const {
        if (first == 0 || size() == 0) {
            return 0;
        }
        CheckedDynIter<T> it(last, this);
        return &*(it - 1) + 1;
    }
    int pad0;
    T* first;
    T* last;
};
}

namespace GraphicsStructures {
class Object {
public:
    virtual ~Object();
    virtual void vfunction1(void* array);
private:
    int pad0A[1];
};
}

// FUNCTION: 0x005494F0
void GraphicsStructures::Object::vfunction1(void* array)
{
    ECBase::ECDynArray<void*>* a = (ECBase::ECDynArray<void*>*)array;
    void** it = a->begin();
    while (it != a->end()) {
        ++it;
    }
}
