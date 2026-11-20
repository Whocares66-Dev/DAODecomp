namespace OC3Ent { namespace Face {
struct FxFaceGraphNode { void vfunction4(int); };
struct FxCurrentTimeNode : FxFaceGraphNode {
    void FUN_00A0F520(const char*, int, int);
    void vfunction4(int);
};
}}

// FUNCTION: 0x00A18550
void OC3Ent::Face::FxCurrentTimeNode::vfunction4(int param_1)
{
    FxFaceGraphNode::vfunction4(param_1);
    ((FxCurrentTimeNode*)param_1)->FUN_00A0F520("FxCurrentTimeNode", 0, 0);
}
