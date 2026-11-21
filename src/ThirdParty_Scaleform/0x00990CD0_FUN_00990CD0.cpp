struct FUN_00990CD0_data {
    int pad[76];
    unsigned char unk130;
    unsigned char unk131;
    volatile unsigned char unk132;
    unsigned char unk133;
    unsigned char unk134;
    unsigned char unk135;
    unsigned char unk136;
    unsigned char unk137;
    unsigned short unk138;
    unsigned short unk13A;
    unsigned short unk13C;
    unsigned short unk13E;
    unsigned int unk140;
    __forceinline FUN_00990CD0_data()
        : unk130(0), unk131(0), unk132(16), unk133(128),
          unk134(64), unk135(64), unk136(16), unk137(255),
          unk138(450), unk13A(80), unk13C(57), unk13E(57), unk140(0) {}
};
// Resets the text filter fields at offsets 0x130 through 0x140 to defaults.
// FUNCTION: 0x00990CD0
void __fastcall FUN_00990CD0(FUN_00990CD0_data* self) {
    self->FUN_00990CD0_data::FUN_00990CD0_data();
}
