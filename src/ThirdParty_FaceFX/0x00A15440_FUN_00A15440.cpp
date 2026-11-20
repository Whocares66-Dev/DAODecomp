namespace OC3Ent { namespace Face {
struct FxFaceGraphNode { void vfunction4(int); };
struct FxGenericTargetNode : FxFaceGraphNode {
    void FUN_00A0F520(const char*, int, int);
    void vfunction4(int);
};
}}
// Serializes the base node and its generic target node type.
// FUNCTION: 0x00A15440
void OC3Ent::Face::FxGenericTargetNode::vfunction4(int param)
{
    FxFaceGraphNode::vfunction4(param);
    ((FxGenericTargetNode*)param)->FUN_00A0F520("FxGenericTargetNode", 0, 0);
}
