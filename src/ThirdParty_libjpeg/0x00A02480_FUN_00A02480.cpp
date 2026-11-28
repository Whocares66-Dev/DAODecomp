struct InnerA02480
{
    int pad0[7];
    unsigned char unk1C;
};
struct OuterA02480
{
    int pad0[106];
    InnerA02480 *unk1A8;
};
// FUNCTION: 0x00A02480
void FUN_00A02480(OuterA02480 *p)
{
    p->unk1A8->unk1C = 1;
}
