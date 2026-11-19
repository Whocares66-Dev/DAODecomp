// Candidate for 0x004DB5B0 Gff4::File::IsRootBlockValid. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
class File {
public:
    int pad0[12];                 // 0x00..0x2F
    void* rootBlock;              // +0x30
    bool IsBlockSizeValid(void* block);
    bool IsRootBlockValid();
};
}

// FUNCTION: 0x004DB5B0
bool Gff4::File::IsRootBlockValid() {
    return IsBlockSizeValid(rootBlock);
}
