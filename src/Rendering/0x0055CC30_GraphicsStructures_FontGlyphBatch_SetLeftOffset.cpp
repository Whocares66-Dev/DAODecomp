// Candidate for 0x0055CC30 GraphicsStructures::FontGlyphBatch::SetLeftOffset. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class FontGlyphBatch {
public:
    void SetLeftOffset(unsigned int offset);
    int pad0[0x838 / 4];
    unsigned int unk838;
};
}

// FUNCTION: 0x0055CC30
void GraphicsStructures::FontGlyphBatch::SetLeftOffset(unsigned int offset)
{
    unk838 = offset;
}
