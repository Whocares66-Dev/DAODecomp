namespace std {
template<class A, class B> struct pair {
    A first;
    B second;
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    bool IsEmpty();
    int pad0;
    int unk4;
    int unk8;
};
}

// FUNCTION: 0x0062A150
bool ECBase::ECDynArray<std::pair<unsigned int, unsigned int> >::IsEmpty()
{
    int n = unk4;
    if (n == 0) {
        n = 0;
    } else {
        n = (unk8 - n) >> 3;
    }
    return n == 0;
}
