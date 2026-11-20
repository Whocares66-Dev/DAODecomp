namespace OC3Ent { namespace Face {
class FxPhonemeMap {
public:
    ~FxPhonemeMap();
    FxPhonemeMap* vfunction3(unsigned char flags);
};
void FxFree(void* p, int size);
}}

// FUNCTION: 0x00A17800
OC3Ent::Face::FxPhonemeMap* OC3Ent::Face::FxPhonemeMap::vfunction3(unsigned char flags)
{
    this->~FxPhonemeMap();
    if ((flags & 1) != 0)
        OC3Ent::Face::FxFree(this, 0x1c);
    return this;
}
