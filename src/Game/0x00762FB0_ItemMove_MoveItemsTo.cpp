class CCItem;
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> struct ECDynArray {
    void* unk0;
    T* first;
    T* last;
    void* unk1;
    void Clear(bool freeMemory);
    static T s_default;
    unsigned int Size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& at(unsigned int n) {
        if (!(n < Size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    T& operator[](unsigned int i) {
        if (i < Size()) return at(i);
        return s_default;
    }
};
}

class ItemLocation;

class ItemMove {
public:
    char pad0[0x20];
    ECBase::ECDynArray<CCItem*> displaced;
    int pad30[0xc];
    ~ItemMove();
    void MoveItemsTo(ItemLocation* holder);
};

class ItemLocation {
public:
    static ItemMove MoveItemFindingPlace(void* item, ItemLocation* dest);
};

// FUNCTION: 0x00762FB0
void ItemMove::MoveItemsTo(ItemLocation* holder) {
    for (unsigned int i = 0; i < displaced.Size(); ++i) {
        ItemLocation::MoveItemFindingPlace(displaced[i], holder);
    }
    ((ECBase::ECDynArray<unsigned int>*)&displaced)->Clear(0);
}
