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
};
}

class MessageRegistry {
public:
    std::vector<MessageRow> rows;
    int nextClassId;
    char pad0[0x28 - 0x14];
    MessageRegistry();
    static MessageRegistry* Get();
};

extern MessageRegistry* g_messageRegistry;

// FUNCTION: 0x004740B0
MessageRegistry* MessageRegistry::Get()
{
    if (g_messageRegistry == 0) {
        g_messageRegistry = new MessageRegistry();
    }
    return g_messageRegistry;
}
