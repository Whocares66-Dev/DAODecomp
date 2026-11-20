class GFxShapeBase {
public:
    char pad0[0x28]; unsigned char flags; char pad2d[3];
    GFxShapeBase(); virtual ~GFxShapeBase();
};
class GFxConstShapeWithStyles : public GFxShapeBase {
public:
    int unk30, unk34, unk38, unk3c, unk40, unk44;
    float unk48; volatile float unk4c, unk50, unk54, unk58;
    GFxConstShapeWithStyles(); virtual ~GFxConstShapeWithStyles();
};
// FUNCTION: 0x0094CAA0
GFxConstShapeWithStyles::GFxConstShapeWithStyles() {
    flags |= 0xc0;
    unk48 = 100.0f;
    unk30 = 0; unk34 = 0; unk38 = 0; unk3c = 0; unk44 = 0; unk40 = 0;
    unk4c = 0; unk50 = 0; unk54 = 0; unk58 = 0;
}

