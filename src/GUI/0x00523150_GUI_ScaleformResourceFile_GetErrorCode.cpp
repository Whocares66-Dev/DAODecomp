// Candidate for 0x00523150 GUI::ScaleformResourceFile::GetErrorCode.

#include "Resources.h"  // verified class header (tools/adopt.py)

namespace GUI {
class ScaleformResourceFile {
public:
    int pad0[11];
    Resources GFile_data;
    int unk30;
    int unk34;
    int GetErrorCode();
};
}

// FUNCTION: 0x00523150
int GUI::ScaleformResourceFile::GetErrorCode() {
    if (GFile_data.resource != 0 && unk30 != 0) {
        return 0;
    }
    return 0x1001;
}
