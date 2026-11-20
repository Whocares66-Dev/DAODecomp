#include <stddef.h>

class GFxShapeWithStyles {
public:
    int pad0[0x5c / 4];
    int field_0x5C;
    unsigned field_0x60;
    int vfunction11(unsigned* out);
};

// FUNCTION: 0x0094CDB0
int GFxShapeWithStyles::vfunction11(unsigned* out) {
    *out = field_0x60;
    if (field_0x60 > 0)
        return field_0x5C;
    return 0;
}
