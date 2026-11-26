namespace Physics {
class Physics {
public:
    void ReserveContactVector(unsigned int n);
    void FUN_00824BA0(unsigned int n);
    int unk0;
    int unk4;
    int unk8;
};
}

// FUNCTION: 0x00825E90
void Physics::Physics::ReserveContactVector(unsigned int n)
{
    unsigned int cnt;
    if (unk4 == 0) {
        cnt = 0;
    } else {
        cnt = (unsigned int)((unk8 - unk4) >> 5);
    }
    if (n > cnt) {
        FUN_00824BA0(n);
    }
}
