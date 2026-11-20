class CCItem;
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> struct ECDynArray {
    void* unk0;
    T* first;
    T* last;
    void* unk1;
    void Clear(bool);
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

#define V(n) virtual void v##n();
#define V10(n) V(n##0) V(n##1) V(n##2) V(n##3) V(n##4) V(n##5) V(n##6) V(n##7) V(n##8) V(n##9)
class CCItem {
public:
    V10(0) V10(1) V10(2) V10(3) V10(4) V10(5) V10(6) V10(7) V10(8) V10(9)
    V(100) V(101)
    virtual void ForScript_DestroyObject(int);
};

class ItemMove {
public:
    char pad0[0x20];
    ECBase::ECDynArray<CCItem*> displaced;
    void DestroyDisplacedItems();
};

// FUNCTION: 0x007621E0
void ItemMove::DestroyDisplacedItems() {
    for (unsigned int i = 0; i < displaced.Size(); ++i) {
        displaced[i]->ForScript_DestroyObject(0);
    }
    ((ECBase::ECDynArray<unsigned int>*)&displaced)->Clear(0);
}
