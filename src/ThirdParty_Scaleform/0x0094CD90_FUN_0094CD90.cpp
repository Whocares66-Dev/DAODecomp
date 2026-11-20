// Candidate for 0x0094CD90 FUN_0094CD90. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GFxShapeWithStyles {
public:
    char pad_0000[0x74];
    float field_0x74;
    void SetField74(float v);
};

// FUNCTION: 0x0094CD90
void GFxShapeWithStyles::SetField74(float v)
{
    field_0x74 = v;
}
