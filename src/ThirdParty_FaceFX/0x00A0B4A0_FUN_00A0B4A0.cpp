namespace OC3Ent { namespace Face {
class FxActor {
public:
    ~FxActor();
    FxActor* vfunction3(unsigned char flags);
};
void FxFree(void* p, int size);
}}

// FUNCTION: 0x00A0B4A0
OC3Ent::Face::FxActor* OC3Ent::Face::FxActor::vfunction3(unsigned char flags)
{
    this->~FxActor();
    if ((flags & 1) != 0)
        OC3Ent::Face::FxFree(this, 0x60a4);
    return this;
}
