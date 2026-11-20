#include <stdio.h>

int FUN_0041C590();

class GFILEFile {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    int pad14[5];
    FILE* unk18;
    int unk1C;
    int unk20;
    int FUN_0041C600();
};

// Gets the current file position and stores the file error on failure.
// FUNCTION: 0x0041C600
int GFILEFile::FUN_0041C600() {
    int pos = ftell(unk18);
    if (pos < 0) {
        unk20 = FUN_0041C590();
    }
    return pos;
}