// Forwards four arguments through a stack temporary, then initializes an embedded object.
typedef struct {
    int unk0[298];
    int FUN_004320C0(int, int, int, int);
} Temp;

typedef struct {
    int unk0;
    int unk4;
    int FUN_004311F0(int);
} Inner;

typedef struct {
    int state;
    Inner inner;
    int pad8[1];
    int unkC;
    int pad10[29];
    int unk84;
    int pad88[7];
    int unkA4;
    int padA8[254];
    int unk4A4;
    int FUN_00432150(int, int, int, int);
} Outer;

// FUNCTION: 0x00432150
int Outer::FUN_00432150(int a, int b, int c, int d) {
    int local_4a8[298];
    state = 3;
    Inner* p = &inner;
    ((unsigned char*)p)[4] = 0;
    ((unsigned char*)p)[0x84] = 0;
    ((unsigned char*)p)[0xa4] = 0;
    ((unsigned char*)p)[0x4a4] = 0;
    p->unk0 = 2;
    int result = ((Temp*)local_4a8)->FUN_004320C0(a, b, c, d);
    p->FUN_004311F0(result);
    return (int)this;
}
