class GFxConstShapeWithStyles {
public:
    int pad0[0x38 / 4];
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    void vfunction14(int* param1, int* param2, int* param3, int* param4);
};

// Copies four stored style values to the caller's output pointers.
// FUNCTION: 0x0094CB10
void GFxConstShapeWithStyles::vfunction14(int* param1, int* param2, int* param3, int* param4) {
    *param1 = unk38;
    *param2 = unk40;
    *param3 = unk3C;
    *param4 = unk44;
}
