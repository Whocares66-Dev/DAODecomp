class GFxEditTextCharacter {
    struct State { char pad0[0x10]; struct Positions { char pad[0x24]; unsigned a, b; } *unk10; char pad14[0x50]; unsigned char bit0:1, bit1:1; };
    char pad0[0x98];
    struct { char pad[0x50]; unsigned char padbits:3, bit3:1, padbit4:1, bit5:1; } *unk98;
    struct { char pad[0x11c]; State *unk11C; } *unk9C;
public:
    unsigned FUN_0092B1C0();
};
// Returns the smaller position when the text state permits it.
// FUNCTION: 0x0092B1C0
unsigned GFxEditTextCharacter::FUN_0092B1C0() {
    State *state = unk9C->unk11C;
    if ((!(state ? state->bit0 : unk98->bit3) || (state ? state->bit1 : unk98->bit5)) && state) {
    unsigned b = state->unk10->b;
    unsigned a = state->unk10->a;
    return a < b ? a : b;
    }
    return 0;
}
