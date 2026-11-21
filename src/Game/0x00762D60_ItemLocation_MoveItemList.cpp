extern "C" void __cdecl _invalid_parameter_noinfo();
class CCItem;

namespace ECBase {
template<class T> struct ECDynArray {
    static T s_default;
};
}

namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    unsigned int size() const;
    bool empty();
    void append(void* other);
    inline const T& at(unsigned int i) const;
};
}

template<class T> inline const T& std::vector<T>::at(unsigned int i) const
{
    unsigned n = first == 0 ? 0 : (unsigned)(last-first);
    if (i < n) {
        if (!(i < (first == 0 ? 0 : (unsigned)(last-first)))) _invalid_parameter_noinfo();
        return first[i];
    }
    return ECBase::ECDynArray<T>::s_default;
}

class ItemMove {
public:
    ItemMove();
    ~ItemMove();
    unsigned char success;
    char pad1[0x1f];
    std::vector<void*> displaced;
    int itemChanged;
    int count;
    int pad2[11];
};

class ItemLocation {
public:
    static ItemMove MoveItemList(const std::vector<CCItem*>& list, ItemLocation* dest);
    static ItemMove MoveItemFindingPlace(void* item, ItemLocation* dest);
};

// FUNCTION: 0x00762D60
ItemMove ItemLocation::MoveItemList(const std::vector<CCItem*>& list, ItemLocation* dest)
{
    ItemMove result;
    result.success = 1;
    for (unsigned int i = 0; i < list.size(); ++i) {
        ItemMove local = MoveItemFindingPlace(list.at(i), dest);
        if (!local.success) {
            result.success = 0;
        }
        if (!local.displaced.empty()) {
            reinterpret_cast<std::vector<unsigned int>*>(&result.displaced)->append(&local.displaced);
        }
    }
    return result;
}
