namespace OC3Ent { namespace Face {
class FxQuadraticLinkFn {
public:
    ~FxQuadraticLinkFn();
    FxQuadraticLinkFn* vfunction3(unsigned char flags);
};
void FxFree(void* p, int size);
}}

// FUNCTION: 0x00A11C90
OC3Ent::Face::FxQuadraticLinkFn* OC3Ent::Face::FxQuadraticLinkFn::vfunction3(unsigned char flags)
{
    this->~FxQuadraticLinkFn();
    if ((flags & 1) != 0)
        OC3Ent::Face::FxFree(this, 0x3c);
    return this;
}
