struct MessageRow {
    int data[4];
};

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
    T& operator[](unsigned int pos);
};
}

class MessageRegistry {
public:
    std::vector<MessageRow> rows;
    int nextClassId;
    char pad0[0x28 - 0x14];

    class Row {
    public:
        std::vector<unsigned int> slots;
        unsigned int* GetSlot(unsigned int index);
    };

    MessageRow& GetRow(unsigned int index);
    bool HasHandler(int* a, int* b);
};

// FUNCTION: 0x004D8230
bool MessageRegistry::HasHandler(int* a, int* b)
{
    if (*a >= 0 && *b >= 0) {
        if ((unsigned int)*a < rows.size()) {
            Row* row = (Row*)&GetRow(*a);
            if (row->slots._Myfirst != 0) {
                if ((unsigned int)*b < row->slots.size()) {
                    unsigned int* slot = ((Row*)&GetRow(*a))->GetSlot(*b);
                    if (*slot != 0)
                        return true;
                }
            }
        }
    }
    return false;
}
