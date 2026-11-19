// Candidate for 0x00587C20 GraphicsStructures::MorphBuilderXML::TakeMorph. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class MorphBuilderXML {
public:
    int pad0[4];
    void* unk10;
    int unk14;
    void* unk18;
    void* TakeMorph();
};
}

// FUNCTION: 0x00587C20
void* GraphicsStructures::MorphBuilderXML::TakeMorph()
{
    void* p = unk10;
    unk10 = 0;
    unk18 = 0;
    return p;
}
