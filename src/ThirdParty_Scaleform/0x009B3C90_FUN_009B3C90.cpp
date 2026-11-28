class ScaleformObject
{
  public:
    unsigned char pad0[0x679];
    unsigned char unk679, unk67A, unk67B;
    unsigned char FUN_009B3C90(unsigned offset);
};
// Returns the byte associated with one of three queried field offsets.
// FUNCTION: 0x009B3C90
unsigned char ScaleformObject::FUN_009B3C90(unsigned offset)
{
    switch (offset)
    {
    case 0x14:
        return unk67A;
    case 0x90:
        return unk679;
    case 0x91:
        return unk67B;
    default:
        return 0;
    }
}
