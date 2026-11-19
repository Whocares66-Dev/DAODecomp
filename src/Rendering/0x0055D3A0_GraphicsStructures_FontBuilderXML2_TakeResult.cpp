// Candidate for 0x0055D3A0 GraphicsStructures::FontBuilderXML2::TakeResult.

namespace GraphicsStructures {
class FontBuilderXML2 {
public:
    int unk0;
    void* unk4;
    int pad8[4];
    bool unk18;
    void* TakeResult();
};
}

// FUNCTION: 0x0055D3A0
void* GraphicsStructures::FontBuilderXML2::TakeResult()
{
    if (!unk18)
        return 0;
    void* r = unk4;
    unk18 = false;
    unk4 = 0;
    return r;
}
