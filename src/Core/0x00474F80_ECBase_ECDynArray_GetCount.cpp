namespace ECBase {
struct Achievement {
    int pad[73];
};

template<class T> class ECDynArray {
public:
    unsigned int GetCount();
    int pad0;
    int unk4;
    int unk8;
};
}

// FUNCTION: 0x00474F80
unsigned int ECBase::ECDynArray<ECBase::Achievement>::GetCount()
{
    if (unk4 == 0) {
        return 0;
    }
    return (unk8 - unk4) / 0x124;
}
