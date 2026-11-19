void __cdecl _invalid_parameter_noinfo();

struct ScriptElem8 {
    int a;
    int b;
};

namespace std {
template<class T>
class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* FrontOrNull();
};
}

// FUNCTION: 0x0066DD20
template<class T>
T* std::vector<T>::FrontOrNull()
{
    int count = 0;
    T* f = first;
    if (f != 0) {
        count = last - f;
    }
    if (f != 0 && count != 0) {
        if (f > last) {
            _invalid_parameter_noinfo();
        }
        if (f >= last) {
            _invalid_parameter_noinfo();
        }
        return f;
    }
    return 0;
}

template ScriptElem8* std::vector<ScriptElem8>::FrontOrNull();
