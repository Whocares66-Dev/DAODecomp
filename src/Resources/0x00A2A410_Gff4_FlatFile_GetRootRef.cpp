// Candidate for 0x00A2A410 Gff4::FlatFile::GetRootRef. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
struct FlatRef {
    void* Set(unsigned int file, unsigned int index, unsigned int offset);
};

class FlatFile {
public:
    void* GetRootRef(void* out);
};
}

// FUNCTION: 0x00A2A410
void* Gff4::FlatFile::GetRootRef(void* out)
{
    ((Gff4::FlatRef*)out)->Set((unsigned int)this, 0, 0);
    return out;
}
