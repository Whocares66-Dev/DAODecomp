extern "C" void _invalid_parameter_noinfo();
namespace std {
template <class T>
class _Vector_const_iterator {
public:
    typedef _Vector_const_iterator<T> _Myt;
    _Vector_const_iterator() : _Myptr(0) {}
    _Vector_const_iterator(T* p) : _Myptr(p) {}
    const T& operator*() const { return *_Myptr; }
    _Myt& operator+=(int _Off) { _Myptr += _Off; return *this; }
    _Myt operator+(int _Off) const { _Myt _Tmp = *this; return (_Tmp += _Off); }
    T* _Myptr;
};
template <class T>
class _Vector_iterator : public _Vector_const_iterator<T> {
public:
    typedef _Vector_iterator<T> _Myt;
    typedef _Vector_const_iterator<T> _Mybase;
    _Vector_iterator() {}
    _Vector_iterator(T* p) : _Mybase(p) {}
    T& operator*() const { return (T&)**(_Mybase*)this; }
    _Myt& operator+=(int _Off) { (*(_Mybase*)this) += _Off; return *this; }
    _Myt operator+(int _Off) const { _Myt _Tmp = *this; return (_Tmp += _Off); }
};
template <class T>
class vector {
public:
    typedef _Vector_iterator<T> iterator;
    typedef unsigned size_type;
    iterator begin() { return iterator(_Myfirst); }
    size_type size() const { return _Myfirst == 0 ? 0 : (size_type)(_Mylast - _Myfirst); }
    T& operator[](size_type _Pos) { if (!(_Pos < size())) _invalid_parameter_noinfo(); return _Myfirst[_Pos]; }
    int _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
 static T s_default;
 __forceinline T& operator[](unsigned index) {
   if (index < size()) return std::vector<T>::operator[](index);
   return s_default;
 }
};
}
namespace EC {
namespace Cutscene {
class Curve {
public:
    float ValueAt(float time);
};
}
}

namespace EC {
namespace Cutscene {
namespace Actor {
class Action {
public:
    virtual ~Action();
    float EvalCurve(int curveIndex, float tLocal);
    float start;
    float stop;
    unsigned char type;
    unsigned char category;
    unsigned short pad0E;
    void* actor;
    bool firstFrame;
    ECBase::ECDynArray<Curve*> curves;
};
}
}
}

// FUNCTION: 0x007D30B0
float EC::Cutscene::Actor::Action::EvalCurve(int curveIndex, float tLocal)
{
    Curve*& c = curves[curveIndex];
    float time = start + tLocal;
    return c->ValueAt(time);
}
