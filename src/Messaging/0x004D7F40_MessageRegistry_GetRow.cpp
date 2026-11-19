struct MessageRow {
    int data[4];
};

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace std {
template<class T> struct allocator { };
template<class T, class A = allocator<T> >
class vector {
public:
    A _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    T& operator[](unsigned int pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return *(_Myfirst + pos);
    }
};
}

class MessageRegistry {
public:
    std::vector<MessageRow> rows;
    int nextClassId;
    static MessageRow s_defaultRow;
    MessageRow& GetRow(unsigned int index);
};

// FUNCTION: 0x004D7F40
MessageRow& MessageRegistry::GetRow(unsigned int index)
{
    if (index < rows.size())
        return rows[index];
    return s_defaultRow;
}
