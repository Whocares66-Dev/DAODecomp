// Candidate for 0x00543D90 GraphicsStructures::TriggerSubObject::GetMemoryFootprint. Check: python tools/daocheck.py <this file>

namespace GraphicsStructures {
class TriggerSubObject {
public:
    void GetMemoryFootprint(unsigned int* systemBytes, unsigned int* otherBytes);
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
};
}

// FUNCTION: 0x00543D90
void GraphicsStructures::TriggerSubObject::GetMemoryFootprint(unsigned int* systemBytes, unsigned int* otherBytes)
{
    *systemBytes = 0;
    *otherBytes = 0;
    *systemBytes += 0x160;
    *systemBytes = (unk14 + unk08) * 0x10 + *systemBytes;
}
