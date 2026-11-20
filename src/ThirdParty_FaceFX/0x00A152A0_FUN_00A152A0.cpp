struct FxFaceGraphNode { void vfunction4(int); };
struct FxCombinerNode : FxFaceGraphNode {
    void FUN_00A0F520(const char*, int, int);
    void vfunction4(int);
};
// FUNCTION: 0x00A152A0
void FxCombinerNode::vfunction4(int param_1)
{
    FxFaceGraphNode::vfunction4(param_1);
    ((FxCombinerNode*)param_1)->FUN_00A0F520("FxCombinerNode", 0, 0);
}
