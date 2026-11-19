namespace Gff4 {
struct StructReader {
    int a, b, c, d;
    StructReader(int a_, int b_, int c_, int d_) : a(a_), b(b_), c(c_), d(d_) {}
};
class ListReader {
public:
    int* unk0;
    int unk4;
    int unk8;
    int unkC;
    StructReader GetStructReader(unsigned int index);
};
}

// FUNCTION: 0x004D5120
Gff4::StructReader Gff4::ListReader::GetStructReader(unsigned int index)
{
    return StructReader(unk4, unk8, unk0[index + 1], unkC);
}
