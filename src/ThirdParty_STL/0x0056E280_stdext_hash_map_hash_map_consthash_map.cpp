// stdext::_Hash copy constructor (the base of stdext::hash_map<unsigned int,int>), with the members
// the VC8 header constructs: the list (_List) and the vector of iterators (_Vec), then operator=(right).
// The original is out of line; this stand-in keeps that with __declspec(noinline).

namespace std {
template <class T>
struct list {
    void* unk0;
    void* head;
    int size;
    void* _Buynode();
    void clear();
    list() {
        head = _Buynode();
        size = 0;
    }
    ~list();
};

template <class T>
struct vector {
    void* first;
    void* last;
    void* end;
    vector() {
        first = 0;
        last = 0;
        end = 0;
    }
    ~vector();
};
}

namespace stdext {
struct _Hash {
    char comp;          // hash_compare traits base (empty, one byte)
    std::list<int> _List;
    int unk10;
    std::vector<int> _Vec;
    int _Mask;
    int _Maxidx;
    __declspec(noinline) _Hash(const _Hash& _Right);
    void operator=(const _Hash& _Right);
};
}

// FUNCTION: 0x0056E280 stdext::_Hash::_Hash
stdext::_Hash::_Hash(const stdext::_Hash& _Right)
    : _List(), _Vec()
{
    operator=(_Right);
}
