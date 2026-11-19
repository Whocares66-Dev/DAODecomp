class CCVisualEffect;

namespace std {
template<class A, class B> struct pair {
    A first;
    B second;
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void Reserve(unsigned int n);
    void FUN_0079DD60(unsigned int n);
    int pad0;
    T* first;
    T* last;
};
}

// FUNCTION: 0x0079DE70
void ECBase::ECDynArray<std::pair<unsigned int, CCVisualEffect*>>::Reserve(unsigned int n)
{
    int cap;
    if (first == 0) {
        cap = 0;
    } else {
        cap = ((int)last - (int)first) >> 3;
    }
    if (n > (unsigned int)cap) {
        FUN_0079DD60(n);
        return;
    }
}
