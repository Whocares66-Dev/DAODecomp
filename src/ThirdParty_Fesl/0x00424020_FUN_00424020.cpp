struct FeslUnknown {
    int pad[3];
    unsigned short unkC;
    unsigned short unkE;
    void Set2(unsigned short value);
};
// FUNCTION: 0x00424020
void FeslUnknown::Set2(unsigned short value) { unkE = value; }
