struct GFxShapeWithStyles {
    int pad0[0x58 / 4];
    int field_0x5C, field_0x60, pad64, field_0x68, field_0x6C;
    virtual void vfunction13(int* out);
};
// FUNCTION: 0x0094CE40
void GFxShapeWithStyles::vfunction13(int* out) {
    out[18] = field_0x60;
    out[19] = field_0x6C;
    out[1] = (unsigned)out[18] > 0 ? field_0x5C : 0;
    out[2] = (unsigned)out[19] > 0 ? field_0x68 : 0;
}

