namespace Renderer {
class ADNodeInvisibleShadowCasterAffinity {
public:
    int unk0;
    unsigned unk4;
    bool Matches(void* node) const;
};
}

struct ADNodeInvisibleShadowCasterNode {
    int unk0;
    unsigned unk4;
    int pad8[7];
    unsigned flags24;
};

// FUNCTION: 0x0046E750
bool Renderer::ADNodeInvisibleShadowCasterAffinity::Matches(void* node) const {
    if (unk4 & ((ADNodeInvisibleShadowCasterNode*)node)->unk4) {
        if (((ADNodeInvisibleShadowCasterNode*)node)->flags24 & 0x10000)
            return true;
    }
    return false;
}
