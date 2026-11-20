struct Pair { int pad[2]; float unk08; float unk0C; };
// Compares two floating-point components, selecting the first component on an unordered result.
// FUNCTION: 0x009E3810
bool FUN_009E3810(const Pair* a, const Pair* b)
{
    if (a->unk08 != b->unk08)
        return a->unk08 < b->unk08;
    return a->unk0C < b->unk0C;
}
