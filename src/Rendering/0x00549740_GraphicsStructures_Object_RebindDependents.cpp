void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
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

class Dependency {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void SetTarget(void* target);
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void NoOp();
};

class Object {
public:
    void RebindDependents();
private:
    int pad0[0x25c / 4];
    ECBase::ECDynArray<Dependency*> dependents;
};

// FUNCTION: 0x00549740
void Object::RebindDependents()
{
    Dependency** it = dependents.begin();
    while (it != dependents.end()) {
        (*it)->SetTarget((char*)this - 8);
        (*it)->NoOp();
        ++it;
    }
}

}
