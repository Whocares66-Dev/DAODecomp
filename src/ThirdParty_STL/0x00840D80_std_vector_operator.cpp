extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace Console { class ConsoleFunc; }

namespace std {
template<class T>
class vector {
public:
    void* _Myfirstiter;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    static T s_default;

    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    T& _Get(unsigned int pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return *(_Myfirst + pos);
    }
    T* operator[](unsigned int index);
};

template<class T> T vector<T>::s_default;
}

// FUNCTION: 0x00840D80
Console::ConsoleFunc** std::vector<Console::ConsoleFunc*>::operator[](unsigned int index)
{
    if (index < size())
        return &_Get(index);
    return &s_default;
}
