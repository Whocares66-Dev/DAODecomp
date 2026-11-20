namespace OC3Ent { namespace Face {
void* FxAlloc(unsigned int);
class FxFaceGraphNode {
public:
    FxFaceGraphNode();
    virtual ~FxFaceGraphNode();
    int pad04[12];
};
class FxGenericTargetNode : public FxFaceGraphNode {
public:
    static void* operator new(unsigned int n) { return FxAlloc(n); }
    FxGenericTargetNode() : FxFaceGraphNode() { unk34 = 0; }
    virtual ~FxGenericTargetNode();
    unsigned char unk34;
    char pad35[15];
};
}}
// Allocates and initializes a generic target node.
// FUNCTION: 0x00A15490
OC3Ent::Face::FxFaceGraphNode* FUN_00A15490_() {
    return new OC3Ent::Face::FxGenericTargetNode();
}

