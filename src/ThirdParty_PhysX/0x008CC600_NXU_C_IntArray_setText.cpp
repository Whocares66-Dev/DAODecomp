namespace NXU {
extern int DAT_00B34D8C;
class C_IntArray {
public:
    char pad0[0x14];
    int unk14;
    char pad18[8];
    int unk20;
    void setText(int size, const char* text);
};
int Asc2Bin(const char* text, int size, const int& table, int flags);

// FUNCTION: 0x008CC600
void C_IntArray::setText(int size, const char* text)
{
    if (unk14 != 0 && unk20 == 0)
        unk20 = Asc2Bin(text, unk14, DAT_00B34D8C, 0);
}
}

