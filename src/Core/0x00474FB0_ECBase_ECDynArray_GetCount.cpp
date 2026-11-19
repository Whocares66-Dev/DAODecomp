namespace ECBase {
struct AddInRecord {
    int pad[0x2a4 / 4];
};

template<class T> class ECDynArray {
public:
    unsigned int GetCount();
    int pad0;
    int unk4;
    int unk8;
};
}

// FUNCTION: 0x00474FB0
unsigned int ECBase::ECDynArray<ECBase::AddInRecord>::GetCount()
{
    if (unk4 == 0) {
        return 0;
    }
    return (unk8 - unk4) / 0x2a4;
}
