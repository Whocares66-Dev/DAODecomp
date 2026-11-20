// Destructor of stdext::hash_map: frees the bucket array at +0x14, zeroes the three
// pointers after it, then clears the node list at +4 and frees its head node.

namespace ECMemory {
void operator_delete(void* p);
}

namespace std {
template <class T> struct allocator;
template <class A, class B> struct pair;
template <class C> struct char_traits;
template <class C, class T, class A> struct basic_string;
typedef basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > wstring;
template <class T>
struct list {
    void* unk0;
    void* head;
    void clear();
};
}

namespace stdext {
struct ListHolder {
    std::list<std::pair<std::wstring, std::wstring> > lst;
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

// FUNCTION: 0x004839E0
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
