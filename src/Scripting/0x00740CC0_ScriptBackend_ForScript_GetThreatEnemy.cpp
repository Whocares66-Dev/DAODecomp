extern "C" void __cdecl _invalid_parameter_noinfo(void);

struct ThreatEntry {
    unsigned int enemy;
    float threat;
    int unk8;
};

namespace std {
template<class T> struct vector {
    struct iterator {
        T* _Myptr;
        iterator(T* p) : _Myptr(p) {}
        T& operator*() const { return *_Myptr; }
        iterator& operator+=(int n) { _Myptr += n; return *this; }
        iterator operator+(int n) const { iterator tmp = *this; return tmp += n; }
    };
    int _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    iterator begin() { return iterator(_Myfirst); }
    T& operator[](unsigned int _Pos)
    {
        if (!(_Pos < size())) {
            _invalid_parameter_noinfo();
        }
        return *(begin() + _Pos);
    }
};
}

class ScriptBackend {
public:
    std::vector<ThreatEntry> threats;
    unsigned int ForScript_GetThreatEnemy(unsigned int index);
};

// FUNCTION: 0x00740CC0
unsigned int ScriptBackend::ForScript_GetThreatEnemy(unsigned int index)
{
    unsigned int result = 0xffffffff;
    if (index < threats.size()) {
        result = threats[index].enemy;
    }
    return result;
}
