#include <string.h>
struct StringData { char pad[12]; char text[1]; };
struct Unnamed00984DB0 {
    char pad[0x40];
    StringData* unk40;
    StringData* unk44;
    int unk48, unk4C, unk50;
    char unk54;
    int FUN_00984DB0(const Unnamed00984DB0& other);
};
// Compares two sets of strings and associated fields.
// FUNCTION: 0x00984DB0
int Unnamed00984DB0::FUN_00984DB0(const Unnamed00984DB0& other) {
    if (strcmp(unk40->text, other.unk40->text) == 0 &&
        strcmp(unk44->text, other.unk44->text) == 0 &&
        unk48 == other.unk48 && unk4C == other.unk4C &&
        unk50 == other.unk50 && unk54 == other.unk54)
        return 1;
    return 0;
}
