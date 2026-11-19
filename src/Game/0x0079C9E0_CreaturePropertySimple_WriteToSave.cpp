// Candidate for 0x0079C9E0 CreaturePropertySimple::WriteToSave. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
class BlockRef {
public:
    void SetFloat(unsigned int fieldId, float* value);
};
}

class CreaturePropertySimple {
public:
    int pad0[0x13];   // +0x00 .. +0x4C (stand-in for the base classes)
    float base;       // +0x4C
    void WriteToSave(void* structReaderOrWriter);
};

// FUNCTION: 0x0079C9E0
void CreaturePropertySimple::WriteToSave(void* structReaderOrWriter)
{
    reinterpret_cast<Gff4::BlockRef*>(structReaderOrWriter)->SetFloat(0x3fac, &base);
}
