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
    void* FormatVec4(void* v);
    bool SetAttribute(void* element, void* name, void* value);
    void SetShapePose(void* param_1, void* param_2);
};
}

// FUNCTION: 0x005AD580
void GraphicsStructures::PHYToXMLBuilder::SetShapePose(void* param_1, void* param_2)
{
    static void* s_Position;
    static void* s_Rotation;
    SetAttribute(nodes8.back(), s_Position, FormatVec4(param_1));
    SetAttribute(nodes8.back(), s_Rotation, FormatVec4(param_2));
}
