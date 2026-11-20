namespace ECMemory {
void operator_delete(void* p);
}

struct Elem;

namespace std {
template <class T>
struct list {
    void* unk0;
    void* head;
    int size;
    void clear();
};
}

namespace stdext {
struct ListHolder {
    std::list<Elem> _List;
    int unk10;
    void* unk14;
    void* unk18;
    void* unk1C;
    void Release() {
        _List.clear();
        ECMemory::operator_delete(_List.head);
        _List.head = 0;
    }
};

class _Hash {
public:
    int comp;
    ListHolder unk4;
    void* unk20;
    void* unk24;
    void* unk28;
    ~_Hash();
};
}

// FUNCTION: 0x00570380
stdext::_Hash::~_Hash()
{
    if (unk4.unk14 != 0) {
        ECMemory::operator_delete(unk4.unk14);
    }
    unk4.unk14 = 0;
    unk4.unk18 = 0;
    unk4.unk1C = 0;
    unk4.Release();
}


