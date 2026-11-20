namespace OC3Ent { namespace Face {
class FxFaceGraphNode {
public:
    FxFaceGraphNode();
    virtual ~FxFaceGraphNode();
    int pad0[12];
};
class FxGenericTargetNode : public FxFaceGraphNode {
public:
    FxGenericTargetNode();
    virtual ~FxGenericTargetNode();
    unsigned char unk34;
};
}}

// FUNCTION: 0x00A15460
OC3Ent::Face::FxGenericTargetNode::FxGenericTargetNode() {
    unk34 = 0;
}
