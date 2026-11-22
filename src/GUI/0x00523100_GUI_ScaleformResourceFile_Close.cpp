// Candidate for 0x00523100 GUI::ScaleformResourceFile::Close. Check: python tools/daocheck.py <this file>

#include "Resources.h"  // verified class header (tools/adopt.py)


namespace GUI {
class ScaleformResourceFile {
public:
    int pad0[11];
    Resources GFile_data;
    int unk30;
    int unk34;
    bool Close();
};
}

// FUNCTION: 0x00523100
bool GUI::ScaleformResourceFile::Close() {
    GFile_data.Release();
    unk30 = 0;
    unk34 = 0;
    return true;
}
