namespace ECMemory {
    void operator_delete(void* p);
}

namespace std {
template<class T> struct list {
    void clear();
    int unk0;
    void* head;
    int size;
    ~list() { clear(); ECMemory::operator_delete(head); head = 0; }
};
}

struct DefHolder {
    int a;
    void FUN_00483980();
};

class ListWithDefault {
public:
    ListWithDefault(int d);
    ~ListWithDefault();
    std::list<int> items;
    DefHolder def;
};

// FUNCTION: 0x0048A900
ListWithDefault::~ListWithDefault()
{
    def.FUN_00483980();
}
