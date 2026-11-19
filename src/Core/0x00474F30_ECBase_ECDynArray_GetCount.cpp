namespace OnlineRec84 {
}

namespace ECBase {
struct OnlineRec84 {
    int pad[33];
};

template<class T> class ECDynArray {
public:
    unsigned int GetCount();
    int pad0;
    int unk4;
    int unk8;
};
}

// FUNCTION: 0x00474F30
unsigned int ECBase::ECDynArray<ECBase::OnlineRec84>::GetCount()
{
    if (unk4 == 0) {
        return 0;
    }
    return (unk8 - unk4) / 0x84;
}
