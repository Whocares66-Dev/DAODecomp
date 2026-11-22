// Isolate the incidental Object declaration supplied by Dependency.h.
#define Object DependencyObjectHeaderView
#include "GraphicsStructures/Dependency.h"
#undef Object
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
    void ReleaseDependents();
private:
    int pad0[0x25c / 4];
    ECBase::ECDynArray<Dependency*> dependents;
};

// FUNCTION: 0x00549690
void Object::ReleaseDependents()
{
    Dependency** it = dependents.begin();
    while (it != dependents.end()) {
        // This call site supplies no argument to OnDetached (vtable slot 0x20).
        // The shared header describes its one-argument variant.
        typedef void (__thiscall *DetachedCallback)(Dependency*);
        Dependency* dependency = *it;
        DetachedCallback callback = reinterpret_cast<DetachedCallback>((*reinterpret_cast<void***>(dependency))[8]);
        callback(dependency);
        (*it)->Forget();
        ++it;
    }
}

}
