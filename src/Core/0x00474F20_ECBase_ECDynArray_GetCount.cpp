namespace ECBase {
template<class T> class ECDynArray {
public:
    unsigned int GetCount();
    int pad0;
    int unk4;
    int unk8;
};
}

// FUNCTION: 0x00474F20
unsigned int ECBase::ECDynArray<unsigned char>::GetCount()
{
    if (unk4 == 0) {
        return 0;
    }
    return unk8 - unk4;
}
