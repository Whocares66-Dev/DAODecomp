void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T>
class vector {
public:
    void* _Myproxy;
    T* _Myfirst;
    T* _Mylast;
    struct _Iter {
        vector<T>* _Mycont;
        T* _Myptr;
        _Iter(vector<T>* c, T* p) : _Mycont(c), _Myptr(p) {}
        _Iter& operator-=(int n) {
            if (_Myptr <= _Mycont->_Myfirst) {
                _invalid_parameter_noinfo();
            }
            _Myptr = _Myptr - n;
            return *this;
        }
        _Iter operator-(int n) const {
            _Iter t = *this;
            t -= n;
            return t;
        }
        T& operator*() const {
            if (_Myptr >= _Mycont->_Mylast) {
                _invalid_parameter_noinfo();
            }
            return *_Myptr;
        }
    };
    T& back() {
        T* e = _Mylast;
        if (_Myfirst > e) {
            _invalid_parameter_noinfo();
        }
        return *(_Iter(this, e) - 1);
    }
};
}

namespace GraphicsStructures {
class PHYToXMLBuilder {
public:
    char pad0[8];
    std::vector<void*> nodes8;
    bool SetAttribute(void* element, void* name, void* value);
    void SetShapeFadeable(bool fadeable);
};
}

// FUNCTION: 0x005AD290
void GraphicsStructures::PHYToXMLBuilder::SetShapeFadeable(bool fadeable)
{
    static void* s_Fadeable;
    const wchar_t* str = fadeable ? L"true" : L"false";
    SetAttribute(nodes8.back(), s_Fadeable, (void*)str);
}
