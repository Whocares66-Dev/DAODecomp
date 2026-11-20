// Destructor of stdext::hash_map: frees the bucket array, then clears the
// node list and frees its head node.

namespace ECMemory {
void operator_delete(void* p);
}

namespace std {
struct wstring { int pad[7]; };
template<class A, class B> struct pair { A first; B second; };
template<class T> struct list {
    void* unk0;
    void* head;
    void clear();
};
}

namespace stdext {
struct ListHolder {
    std::list<std::pair<unsigned int, std::wstring> > lst;
    __forceinline void Release() {
        lst.clear();
        ECMemory::operator_delete(lst.head);
        lst.head = 0;
    }
};

class hash_map {
public:
    int unk0;
    ListHolder unk4;
    void* unkC;
    void* unk10;
    void* unk14;
    void* unk18;
    void* unk1C;
    ~hash_map();
};
}

// FUNCTION: 0x005CAC10
stdext::hash_map::~hash_map()
{
    if (unk14 != 0) {
        ECMemory::operator_delete(unk14);
    }
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk4.Release();
}
