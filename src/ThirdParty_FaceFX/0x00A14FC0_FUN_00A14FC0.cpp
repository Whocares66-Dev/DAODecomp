namespace OC3Ent { namespace Face {
class FxBonePoseNode {
public:
    ~FxBonePoseNode();
    FxBonePoseNode* vfunction3(unsigned char flags);
};
void FxFree(void* p, int size);
}}

// FUNCTION: 0x00A14FC0
OC3Ent::Face::FxBonePoseNode* OC3Ent::Face::FxBonePoseNode::vfunction3(unsigned char flags)
{
    this->~FxBonePoseNode();
    if ((flags & 1) != 0)
        OC3Ent::Face::FxFree(this, 0x50);
    return this;
}
