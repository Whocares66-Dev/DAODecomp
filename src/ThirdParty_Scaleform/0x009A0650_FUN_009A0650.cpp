class Holder
{
  public:
    int pad0[5];
    unsigned short unk14;
    unsigned short unk16;
    unsigned short unk18;
    unsigned short unk1A;
    unsigned short unk1C;
    unsigned short pad1E;
    int unk20;
    int pad24;
    unsigned char unk28;
    unsigned char pad29;
    unsigned short flags2A;
    void Release();
    void FUN_009A0650();
};

// Clears the holder's state flags and releases its held resource.
// FUNCTION: 0x009A0650
void Holder::FUN_009A0650()
{
    unk20 = 0;
    unk14 = 0;
    unk28 = 0;
    unk16 = 0;
    unk18 = 0;
    unk1A = 0;
    unk1C = 0;
    flags2A = (flags2A & 0xff41) | 1;
    Release();
    flags2A &= 0xffbf;
}
