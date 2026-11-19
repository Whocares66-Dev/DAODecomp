// Candidate for 0x00642E10 Gff4::BlockRef::GetTypeWord. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {

class BlockRef {
public:
    int* GetTypeWord(int* out);
private:
    int pad0[2];
    int unk8;
};

}

// FUNCTION: 0x00642E10
int* Gff4::BlockRef::GetTypeWord(int* out)
{
    *out = unk8;
    return out;
}
