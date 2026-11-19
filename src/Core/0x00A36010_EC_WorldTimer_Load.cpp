namespace Gff4 {
class BlockRef {
public:
    unsigned int GetRawDword(unsigned int id, unsigned int* out);
};
}

namespace EC {
class WorldTimer {
public:
    virtual int Load(void* reader);
    void SetWorldTime(int day, int ms, int update);
    void Advance();
    char pad0[0x20];
    unsigned char fixedStep;
    int fixedStepRate;
};
}

// FUNCTION: 0x00A36010
int EC::WorldTimer::Load(void* reader)
{
    Gff4::BlockRef* r = (Gff4::BlockRef*)reader;
    unsigned int a = 0;
    int day = r->GetRawDword(0x413d, &a);
    unsigned int b = 0;
    int ms = r->GetRawDword(0x413e, &b);
    SetWorldTime(day, ms, 0);
    Advance();
    Advance();
    return 1;
}
