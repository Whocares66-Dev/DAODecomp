// Candidate for 0x00A64630 EffectsHolder::HasEffectListField. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
class BlockRef {
public:
    bool HasField(unsigned int id);
};
}

class EffectsHolder {
public:
    static bool HasEffectListField(void* saveStruct);
};

// FUNCTION: 0x00A64630
bool EffectsHolder::HasEffectListField(void* saveStruct)
{
    return ((Gff4::BlockRef*)saveStruct)->HasField(0x40ef);
}
