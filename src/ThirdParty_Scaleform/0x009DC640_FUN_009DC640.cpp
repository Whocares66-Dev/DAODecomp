#include <string.h>
struct Element { int unk0[5]; int unk14; int unk18[4]; };
struct Array {
    Element* data;
    unsigned size;
    int unk8[4];
    bool unk18, unk19;
    void FUN_00991A30(unsigned);
    bool FUN_009DC640(int);
};
// Removes the first element whose field at offset 0x14 matches the argument.
// FUNCTION: 0x009DC640
bool Array::FUN_009DC640(int value) {
    unsigned count = size;
    for (unsigned i = 0; i < count; ++i) {
        if (data[i].unk14 == value) {
            if (count == 1) FUN_00991A30(0);
            else {
                memmove(data + i, data + i + 1, (count - i - 1) * sizeof(Element));
                --size;
            }
            unk18 = false;
            unk19 = false;
            return true;
        }
    }
    return false;
}

