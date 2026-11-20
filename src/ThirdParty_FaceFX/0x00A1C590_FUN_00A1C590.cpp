struct VecLike { float x, y, z, w; int unk10; VecLike* FUN_00A1C590(float,float,float,float); };
// Initializes four float components and clears the following field.
// FUNCTION: 0x00A1C590
VecLike* VecLike::FUN_00A1C590(float a,float b,float c,float d) {
    x = a;
    unk10 = 0;
    y = b;
    z = c;
    w = d;
    return this;
}
