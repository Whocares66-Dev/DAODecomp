namespace ECMemory {
void operator_delete(void* p);
}

namespace Input {
struct BindingList {};
}

namespace std {
template <class T>
struct list {
    void* unk0;
    void* head;
    void clear();
};
}

namespace stdext {
template <class K, class V>
class hash_map {
public:
    int unk0;
    struct ListHolder {
        std::list<int> lst;
        __forceinline void Release() {
            lst.clear();
            ECMemory::operator_delete(lst.head);
            lst.head = 0;
        }
    } unk4;
    void* unkC;
    void* unk10;
    void* unk14;
    void* unk18;
    void* unk1C;
    ~hash_map();
};
}

// FUNCTION: 0x00891A60
stdext::hash_map<int, Input::BindingList>::~hash_map()
{
    if (unk14 != 0) {
        ECMemory::operator_delete(unk14);
    }
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk4.Release();
}
