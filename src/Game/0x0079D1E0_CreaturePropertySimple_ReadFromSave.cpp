// Candidate for 0x0079D1E0 CreaturePropertySimple::ReadFromSave. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
class BlockRef {
public:
    float GetFloat(unsigned int fieldId, float* value);
};
}

class CreaturePropertySimple {
public:
    int pad0[0x13];   // +0x00 .. +0x4C (stand-in for the base classes)
    float base;       // +0x4C
    void ReadFromSave(void* structReaderOrWriter);
};

// FUNCTION: 0x0079D1E0
void CreaturePropertySimple::ReadFromSave(void* structReaderOrWriter)
{
    base = reinterpret_cast<Gff4::BlockRef*>(structReaderOrWriter)->GetFloat(0x3fac, &base);
}
