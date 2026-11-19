extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace std {
template<class T> struct vector {
    int _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    T& operator[](unsigned int i)
    {
        if (i >= size())
            _invalid_parameter_noinfo();
        return *(_Myfirst + i);
    }
};
}

class MessageRegistry {
public:
    static unsigned int s_defaultSlot;

    class Row {
    public:
        std::vector<unsigned int> slots;

        unsigned int* GetSlot(unsigned int index);
    };
};

// FUNCTION: 0x004D7F80
unsigned int* MessageRegistry::Row::GetSlot(unsigned int index)
{
    if (index < slots.size())
        return &slots[index];
    return &MessageRegistry::s_defaultSlot;
}
