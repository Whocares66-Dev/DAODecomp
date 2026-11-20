namespace OC3Ent { namespace Face {
class FxFaceGraphNode { public: virtual void vfunction4(void* arg); };
class FxBonePoseNodeData { public: void FUN_00A14C60(void* arg); };
class FxBonePoseNode : public FxFaceGraphNode {
public:
    int pad[16];
    FxBonePoseNodeData data;
    void FUN_00A0F520(const char* name, int a, int b);
    virtual void vfunction4(void* arg);
};
}}
// FUNCTION: 0x00A15050
void OC3Ent::Face::FxBonePoseNode::vfunction4(void* arg)
{
    FxFaceGraphNode::vfunction4(arg);
    ((FxBonePoseNode*)arg)->FUN_00A0F520("FxBonePoseNode", 0, 0);
    data.FUN_00A14C60(arg);
}
