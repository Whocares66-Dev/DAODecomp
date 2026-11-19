void __cdecl _invalid_parameter_noinfo();
int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace std {
class wstring {
public:
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    } bx;
    unsigned int mysize;
    unsigned int myres;
};

template<class T> class vector {
public:
    class iterator {
    public:
        vector* _Mycont;
        T* _Ptr;
        iterator(T* p, vector* c) : _Mycont(c), _Ptr(p) {}
        T& operator*() const {
            if (!(_Ptr < _Mycont->_Mylast))
                _invalid_parameter_noinfo();
            return *_Ptr;
        }
        iterator& operator++() {
            if (!(_Ptr < _Mycont->_Mylast))
                _invalid_parameter_noinfo();
            ++_Ptr;
            return *this;
        }
        bool operator==(const iterator& o) const {
            if (_Mycont != o._Mycont)
                _invalid_parameter_noinfo();
            return _Ptr == o._Ptr;
        }
    };

    int _Myproxy;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;

    iterator begin() {
        T* first = _Myfirst;
        if (first > _Mylast)
            _invalid_parameter_noinfo();
        return iterator(first, this);
    }
    iterator end() {
        T* last = _Mylast;
        if (_Myfirst > last)
            _invalid_parameter_noinfo();
        return iterator(last, this);
    }
};
}

namespace Graphics {
struct ParamNamed {
    int unk0;
    std::wstring name;
    const wchar_t* GetText() const {
        return (name.myres >= 8) ? name.bx.ptr : name.bx.buf;
    }
};

struct ParamElement {
    int unk0;
    int unk4;
    ParamNamed named;
};

class MaterialBuilderXML2 {
public:
    void* FindParamSet(const wchar_t* name);

    char pad0[0x2c];
    std::vector<ParamElement*> vec2c;
};
}

// FUNCTION: 0x0050B510
void* Graphics::MaterialBuilderXML2::FindParamSet(const wchar_t* name)
{
    std::vector<ParamElement*>::iterator it = vec2c.begin();
    void* result = 0;
    for (;;) {
        std::vector<ParamElement*>::iterator last = vec2c.end();
        if (it == last)
            break;
        ParamElement* e = *it;
        const wchar_t* s = e->named.GetText();
        if (_wcsicmp(s, name) == 0) {
            result = *it;
            break;
        }
        ++it;
    }
    return result;
}
