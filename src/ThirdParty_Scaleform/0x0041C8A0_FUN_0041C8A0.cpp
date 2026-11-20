class GFILEFile {
public:
    unsigned char vfunction17(int);
};

// FUNCTION: 0x0041C8A0
unsigned char GFILEFile::vfunction17(int) {
    // Not sure how clear arg is consumed; disassembly ignores it.
    *(int*)((char*)this + 0x20) = 0x1003;
    return 0;
}
