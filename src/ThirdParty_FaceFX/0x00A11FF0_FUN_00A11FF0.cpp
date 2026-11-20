namespace OC3Ent { namespace Face {
class FxInverseLinkFn {
public:
    ~FxInverseLinkFn();
    FxInverseLinkFn* vfunction3(unsigned char flags);
};
void FxFree(void* p, int size);
}}
// FUNCTION: 0x00A11FF0
OC3Ent::Face::FxInverseLinkFn* OC3Ent::Face::FxInverseLinkFn::vfunction3(unsigned char flags) {
    this->~FxInverseLinkFn();
    if ((flags & 1) != 0)
        OC3Ent::Face::FxFree(this, 0x3c);
    return this;
}
