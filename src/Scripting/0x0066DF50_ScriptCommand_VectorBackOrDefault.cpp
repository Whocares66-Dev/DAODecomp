#include <windows.h>

void __cdecl _invalid_parameter_noinfo();

class CCItem;

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

class ScriptCommand {
public:
    int unk0;
    CCItem** first;
    CCItem** last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    CCItem** VectorBackOrDefault();
};

// Checked iterator in the shape of sibling 0x00401740 (ECBase::ECDynArray<T>::Back)
template<class T> struct CheckedDynIter {
    const ScriptCommand* _Mycont;
    T* _Myptr;

    __forceinline CheckedDynIter(T* p, const ScriptCommand* c) {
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

// FUNCTION: 0x0066DF50
CCItem** ScriptCommand::VectorBackOrDefault()
{
    if (first != 0) {
        CCItem** end = last;
        if (size() != 0) {
            CheckedDynIter<CCItem*> it(end, this);
            return &*(it - 1);
        }
    }
    return &ECBase::ECDynArray<CCItem*>::s_default;
}
