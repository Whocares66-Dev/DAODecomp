class FxMorphTargetNode;
struct FxGenericTargetNode { void vfunction4(FxMorphTargetNode*); };
class FxMorphTargetNode : public FxGenericTargetNode {
public:
    void FUN_00A0F520(const char*, int, int);
    void vfunction4(FxMorphTargetNode* node);
};
// FUNCTION: 0x00A17DB0
void FxMorphTargetNode::vfunction4(FxMorphTargetNode* node) {
    FxGenericTargetNode::vfunction4(node);
    node->FUN_00A0F520("FxMorphTargetNode", 0, 0);
}
