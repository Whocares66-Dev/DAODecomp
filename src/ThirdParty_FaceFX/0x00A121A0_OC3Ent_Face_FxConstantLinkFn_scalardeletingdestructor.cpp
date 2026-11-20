// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
namespace OC3Ent { namespace Face {
class FxActor {
public:
    ~FxActor();
    FxActor* vfunction3(unsigned char flags);
};
void FxFree(void* p, int size);
}}

// FUNCTION: 0x00A121A0
OC3Ent::Face::FxActor* OC3Ent::Face::FxActor::vfunction3(unsigned char flags)
{
    this->~FxActor();
    if ((flags & 1) != 0)
        OC3Ent::Face::FxFree(this, 0x3c);
    return this;
}
