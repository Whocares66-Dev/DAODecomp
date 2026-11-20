struct GFxShapeNoStyles {
    int pad0[0x40 / 4];
    unsigned unk40;
    unsigned unk44;
    void vfunction19(unsigned* param1, unsigned* param2);
};

// Gets the two style-related values when output pointers are provided.
// FUNCTION: 0x00945AD0
void GFxShapeNoStyles::vfunction19(unsigned* param1, unsigned* param2) {
    if (param1 != 0)
        *param1 = unk44;
    if (param2 != 0)
        *param2 = unk40;
}
