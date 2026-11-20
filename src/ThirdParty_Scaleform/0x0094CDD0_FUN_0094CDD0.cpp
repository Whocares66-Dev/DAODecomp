class GFxShapeWithStyles {
public:
    char pad0[0x68];
    unsigned field_68;
    unsigned field_6C;
    int vfunction12(unsigned* out);
};

// Writes the style count and returns the value at +0x68 when the count is nonzero.
// FUNCTION: 0x0094CDD0
int GFxShapeWithStyles::vfunction12(unsigned* out)
{
    *out = field_6C;
    if (field_6C > 0)
        return field_68;
    return 0;
}

