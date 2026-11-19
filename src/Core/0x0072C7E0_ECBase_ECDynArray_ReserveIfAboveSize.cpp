namespace ECBase {
template<class T> class ECDynArray {
public:
    void FUN_0072C730(unsigned int n);
    void ReserveIfAboveSize(unsigned int n);
    int pad0;
    int unk4;
    int unk8;
};
}

// FUNCTION: 0x0072C7E0
void ECBase::ECDynArray<unsigned char>::ReserveIfAboveSize(unsigned int n)
{
    int count;
    if (unk4 == 0) {
        count = 0;
    }
    else {
        count = (unk8 - unk4) >> 2;
    }
    if (n > (unsigned int)count) {
        FUN_0072C730(n);
    }
}
