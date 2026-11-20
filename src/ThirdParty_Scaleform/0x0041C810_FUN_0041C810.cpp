#include <stdio.h>

class GFILEFile {
public:
    int pad0[6];
    FILE* unk18;

    int vfunction14();
};

// FUNCTION: 0x0041C810
int GFILEFile::vfunction14() {
    int result = fflush(unk18);
    return !result;
}
