namespace OC3Ent {
namespace Face {

void FxFree(void* p, unsigned int size);

class FxAnimGroup {
public:
    void* vfunction3(unsigned char flags);
    ~FxAnimGroup();
};

}
}

// FUNCTION: 0x00A0CCD0
void* OC3Ent::Face::FxAnimGroup::vfunction3(unsigned char flags)
{
    this->~FxAnimGroup();
    if ((flags & 1) != 0) {
        OC3Ent::Face::FxFree(this, 0x14);
    }
    return this;
}
