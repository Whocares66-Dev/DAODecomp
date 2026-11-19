// Candidate for 0x0046E6F0 Renderer::ADNodeShadowCasterAffinity::Matches. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class ADNodeShadowCasterAffinity {
public:
    int unk0;
    unsigned unk4;
    bool Matches(void* node) const;
};
}

struct ADNodeShadowCasterNode {
    int unk0;
    unsigned unk4;
};

// FUNCTION: 0x0046E6F0
bool Renderer::ADNodeShadowCasterAffinity::Matches(void* node) const {
    if (unk4 & ((ADNodeShadowCasterNode*)node)->unk4)
        return true;
    return false;
}
