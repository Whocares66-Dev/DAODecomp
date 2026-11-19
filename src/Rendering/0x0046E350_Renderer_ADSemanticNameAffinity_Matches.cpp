namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class Stub {
public:
    int GetDword_0x3C();
};

namespace Renderer {
class ADSemanticNameAffinity {
public:
    int unk0;
    int unk4;
    bool Matches(void* node);
};
}

class ADSemanticNode {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void* vslot6();
};

// FUNCTION: 0x0046E350
bool Renderer::ADSemanticNameAffinity::Matches(void* node) {
    void* a = ((ADSemanticNode*)node)->vslot6();
    void* b = ((SmartData::Attribute*)a)->Get();
    int v = ((Stub*)b)->GetDword_0x3C();
    if (v == unk4) return true;
    return false;
}
