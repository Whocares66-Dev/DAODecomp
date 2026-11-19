namespace ECBase {
struct OnlineRec24 {
    int pad[9];
};

template<class T> class ECDynArray {
public:
    unsigned int GetCount();
    int pad0;
    int unk4;
    int unk8;
};
}

// FUNCTION: 0x00479910
unsigned int ECBase::ECDynArray<ECBase::OnlineRec24>::GetCount()
{
    if (unk4 == 0) {
        return 0;
    }
    return (unk8 - unk4) / 0x24;
}
