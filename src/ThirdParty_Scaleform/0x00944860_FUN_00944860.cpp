struct Target {
    int unk0, unk4;
    unsigned short unk8, unkA;
    Target(unsigned short value);
};
// Initializes two words and two short fields, with the last field supplied by the caller.
// FUNCTION: 0x00944860
Target::Target(unsigned short value) {
    unk0 = 0;
    unk4 = 0;
    unk8 = 0;
    unkA = value;
}
