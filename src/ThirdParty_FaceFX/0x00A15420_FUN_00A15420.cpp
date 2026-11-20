namespace OC3Ent { namespace Face {
class FxFaceGraphNode {
public:
    void __thiscall vfunction6(int arg);
};
class FxCombinerNode {
public:
    void __thiscall vfunction6(int arg);
};
}}

// FUNCTION: 0x00A15420
void __thiscall OC3Ent::Face::FxCombinerNode::vfunction6(int arg)
{
    if (arg != 0) {
        ((OC3Ent::Face::FxFaceGraphNode*)this)->vfunction6(arg);
    }
}
