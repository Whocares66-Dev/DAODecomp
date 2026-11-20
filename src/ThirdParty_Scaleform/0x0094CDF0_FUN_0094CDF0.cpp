class GFxShapeWithStyles {
public:
    int pad0[0x5c / 4];
    unsigned unk5C;
    unsigned unk60;
    int unk64;
    unsigned unk68;
    unsigned unk6C;
    void vfunction14(int* param1, int* param2, int* param3, int* param4);
};

// Returns the two style arrays and their counts, using null for empty arrays.
// FUNCTION: 0x0094CDF0
void GFxShapeWithStyles::vfunction14(int* param1, int* param2, int* param3, int* param4)
{
    *param2 = unk60;
    *param4 = unk6C;
    int value;
    if (unk60 > 0)
        value = unk5C;
    else
        value = 0;
    *param1 = value;
    *param3 = unk6C > 0 ? unk68 : 0;
}

