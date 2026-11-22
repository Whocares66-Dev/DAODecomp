#include "Resources.h"  // verified class header (tools/adopt.py)
namespace GUI {
class ScaleformResourceFile {
public:
    int pad0[11];
    Resources GFile_data;
    int GetLength();
};
}

// FUNCTION: 0x00523140
int GUI::ScaleformResourceFile::GetLength() {
    if (GFile_data.resource != 0) {
        return GFile_data.Size();
    }
    return 0;
}
