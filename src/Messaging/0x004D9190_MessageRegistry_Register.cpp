extern "C" void __cdecl _invalid_parameter_noinfo();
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
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void resize(unsigned int n);
    void push_back(const vector<void*>& tmp);
    T& operator[](unsigned int index) { if (!(index < size())) _invalid_parameter_noinfo(); return _Myfirst[index]; }
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
};
}

typedef std::vector<unsigned int> SlotRow;

class MessageRegistry {
public:
    std::vector<SlotRow> rows;
    int nextClassId;
    char pad0[0x28 - 0x14];
    static SlotRow s_defaultRow;
    static unsigned int s_defaultSlot;
    void AssignClassId(int* classId);
    inline SlotRow* GetRow(unsigned int index) {
        if (index < rows.size())
            return &rows[index];
        return &s_defaultRow;
    }
    void Register(unsigned int* classId, unsigned int* slot, unsigned int value);
};

inline unsigned int& GetSlot(SlotRow* row, unsigned int index) { if (index < row->size()) return (*row)[index]; return MessageRegistry::s_defaultSlot; }

// FUNCTION: 0x004D9190
void MessageRegistry::Register(unsigned int* classId, unsigned int* slot, unsigned int value)
{
    if (*classId == (unsigned int)-1) {
        rows.push_back(std::vector<void*>(0));
        *classId = rows.size() - 1;
    }
    AssignClassId((int*)slot);
    SlotRow* row = GetRow(*classId);
    if (row->_Myfirst == 0 || !((unsigned int)*slot < row->size())) {
        row->resize(*slot + 1);
    }
    if (GetSlot(row, *slot) == 0) {
        GetSlot(row, *slot) = value;
    }
}

