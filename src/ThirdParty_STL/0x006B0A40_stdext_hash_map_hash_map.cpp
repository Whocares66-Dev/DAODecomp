namespace ECMemory {
void operator_delete(void* p);
}

struct NamedEntry;
struct Resources;
namespace std {
struct wstring { int pad[7]; };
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
        std::list<NamedEntry> lst;
        __forceinline void Release() {
            lst.clear();
            ECMemory::operator_delete(lst.head);
            lst.head = 0;
        }
    };
    ListHolder unk4;
    void* unkC;
    void* unk10;
    void* unk14;
    void* unk18;
    void* unk1C;
    ~hash_map();
};
}

// FUNCTION: 0x006B0A40
stdext::hash_map<std::wstring, Resources>::~hash_map()
{
    if (unk14 != 0) {
        ECMemory::operator_delete(unk14);
    }
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk4.Release();
}
