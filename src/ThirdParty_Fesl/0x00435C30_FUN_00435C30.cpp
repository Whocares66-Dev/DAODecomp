namespace Fesl {
class FeslDate {
public:
    ~FeslDate();
    FeslDate* vfunction3(unsigned char flags);
};
}
namespace FESL {
void Free(void* p, int size);
}

// FUNCTION: 0x00435C30
Fesl::FeslDate* Fesl::FeslDate::vfunction3(unsigned char flags)
{
    this->~FeslDate();
    if ((flags & 1) != 0)
        FESL::Free(this, 0x1b8);
    return this;
}
