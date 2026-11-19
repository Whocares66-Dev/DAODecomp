namespace ECBase {
struct Elem148 {
    int pad[37];
};

template<class T> class ECDynArray {
public:
    int GetCount();
    int pad0;
    int unk4;
    int unk8;
};
}

// FUNCTION: 0x00474F50
int ECBase::ECDynArray<ECBase::Elem148>::GetCount()
{
    if (unk4 == 0) {
        return 0;
    }
    return (unk8 - unk4) / 0x94;
}
