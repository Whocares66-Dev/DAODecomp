class MessageHandler;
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
    T& operator[](unsigned int i) { if (i >= size()) _invalid_parameter_noinfo(); return *(_Myfirst + i); }
};
}

struct MessageRow {
    std::vector<MessageHandler*> slots;
};

class MessageRegistry {
public:
    std::vector<MessageRow> rows;
    int nextClassId;
    char pad0[0x28 - 0x14];
    bool HasHandler(int* a, int* b);
    MessageHandler* Find(int* a, int* b);
    static MessageRow s_defaultRow;
    static MessageHandler* s_defaultSlot;
};

// FUNCTION: 0x004D82A0
MessageHandler* MessageRegistry::Find(int* a, int* b)
{
    int* p;
    do {
        if (b == 0) {
            return 0;
        }
        for (p = a; p != 0; p = (int*)p[1]) {
            if (HasHandler(p, b)) {
                MessageRow* begin = rows._Myfirst;
                unsigned int idx = (unsigned int)p[0];
                MessageRow* row;
                if (begin == 0 || idx >= rows.size()) {
                    row = &s_defaultRow;
                } else {
                    row = begin + idx;
                }
                unsigned int bi = (unsigned int)b[0];
                MessageHandler** q;
                if (bi < row->slots.size()) {
                    q = &row->slots[bi];
                } else {
                    q = &s_defaultSlot;
                }
                return *q;
            }
        }
        b = (int*)b[1];
    } while (true);
}
