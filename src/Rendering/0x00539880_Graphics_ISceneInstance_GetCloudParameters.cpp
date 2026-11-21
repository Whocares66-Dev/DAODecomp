// Minimal VC8 checked vector declarations and accessors used by ECDynArray.
void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector;
template<class T> class _Vector_const_iterator {
public:
    const vector<T>* _Mycont;
    T* _Myptr;
    _Vector_const_iterator(T* p, const vector<T>* v) {
        if (!(v != 0 && v->_Myfirst <= p && p <= v->_Mylast)) _invalid_parameter_noinfo();
        _Mycont = v;
        _Myptr = p;
    }
    T& operator*() const {
        if (!(_Mycont != 0)) _invalid_parameter_noinfo();
        if (!(_Myptr < _Mycont->_Mylast)) _invalid_parameter_noinfo();
        return *_Myptr;
    }
};
template<class T> class _Vector_iterator : public _Vector_const_iterator<T> {
public:
    _Vector_iterator(T* p, const vector<T>* v) : _Vector_const_iterator<T>(p,v) {}
    T& operator*() const { return **(_Vector_const_iterator<T>*)this; }
};
template<class T> class vector {
public:
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    typedef _Vector_iterator<T> iterator;
    iterator begin() { return iterator(_Myfirst,this); }
    unsigned size() const { return _Myfirst==0 ? 0 : _Mylast-_Myfirst; }
    bool empty() const { return size()==0; }
    T& front() { return *begin(); }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    T* Begin() { return !this->empty() ? &this->front() : 0; }
};
}
namespace Math {
class Vector4f {
public:
    float x, y, z, w;
};
}

namespace Graphics {
class ISceneInstance {
public:
    int pad0[17];
    ECBase::ECDynArray<Math::Vector4f> cloudParameters;
    void GetCloudParameters(void** outData, unsigned int* outBytes);
};
}

// FUNCTION: 0x00539880
void Graphics::ISceneInstance::GetCloudParameters(void** outData, unsigned int* outBytes)
{
    *outData = cloudParameters.Begin();
    *outBytes = cloudParameters.size() * sizeof(Math::Vector4f);
}

