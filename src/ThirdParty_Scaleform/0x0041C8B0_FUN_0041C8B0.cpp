struct GFILEFile {
    char pad0[0x14];
    bool unk14;
    void* unk18;
    char pad1[4];
    int unk20;
    unsigned char vfunction19();
};
int __cdecl fclose(void* stream);
int FUN_0041C590();

// FUNCTION: 0x0041C8B0
unsigned char GFILEFile::vfunction19() {
    if (fclose(unk18) != 0) {
        unk20 = FUN_0041C590();
        return 0;
    }
    unk14 = false;
    unk18 = 0;
    unk20 = 0;
    return 1;
}
