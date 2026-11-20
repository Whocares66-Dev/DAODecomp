namespace OC3Ent { namespace Face {
class FxSqrtLinkFn {
public:
    ~FxSqrtLinkFn();
    FxSqrtLinkFn* vfunction3(unsigned char flags);
};
void FxFree(void* p, int size);
}}

// FUNCTION: 0x00A11E70
OC3Ent::Face::FxSqrtLinkFn* OC3Ent::Face::FxSqrtLinkFn::vfunction3(unsigned char flags)
{
    this->~FxSqrtLinkFn();
    if ((flags & 1) != 0)
        OC3Ent::Face::FxFree(this, 0x3c);
    return this;
}
