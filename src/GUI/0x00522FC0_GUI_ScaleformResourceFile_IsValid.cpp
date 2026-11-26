// Candidate for 0x00522FC0 GUI::ScaleformResourceFile::IsValid. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class ScaleformResourceFile {
public:
    char pad0[0x30];
    int unk30;
    bool IsValid() const;
};
}

// FUNCTION: 0x00522FC0
bool GUI::ScaleformResourceFile::IsValid() const {
    return unk30 != 0;
}

