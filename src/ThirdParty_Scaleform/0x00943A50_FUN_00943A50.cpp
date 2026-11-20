struct Src943A50 {
    char pad[0x10];
    unsigned char b10, b11, b12, b13, b14, b15, b16;
    char pad17[5];
    unsigned short w1c;
    unsigned short w1e;
    unsigned int d20;
};
struct Obj943A50 {
    char pad[7];
    unsigned char b7, b8, b9, bA;
    char padB[8];
    unsigned char b13, b14, b15, b16;
    char pad17;
    unsigned int d18;
    unsigned short w1c;
    unsigned short w1e;
    void Copy(const Src943A50& src);
};
// FUNCTION: 0x00943A50
void Obj943A50::Copy(const Src943A50& src) {
    b8 = src.b10;
    b9 = src.b11;
    b7 = 0x80;
    bA = src.b12;
    if ((src.b13 & 1) == 0) {
        b13 = src.b13 & 0xfe;
        b14 = src.b14;
        b15 = src.b15;
        b16 = src.b16;
        d18 = src.d20;
        w1c = src.w1c;
        w1e = src.w1e;
    }
}

