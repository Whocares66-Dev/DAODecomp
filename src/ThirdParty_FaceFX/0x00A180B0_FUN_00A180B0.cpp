namespace OC3Ent { namespace Face {
class FxGenericTargetNode {
public:
    void vfunction4(void* value);
    void FUN_00A0F520(const char*, int, int);
};
class FxEmotionsWeightNode : public FxGenericTargetNode {
public:
    void vfunction4(FxGenericTargetNode* value);
};
}}
// Registers the node type after forwarding to its base implementation.
// FUNCTION: 0x00A180B0
void OC3Ent::Face::FxEmotionsWeightNode::vfunction4(FxGenericTargetNode* value) {
    FxGenericTargetNode::vfunction4(value);
    value->FUN_00A0F520("FxEmotionsWeightNode", 0, 0);
}
