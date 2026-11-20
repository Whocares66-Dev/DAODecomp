namespace FESL {
void Free(void* p, int size);
}
namespace Fesl {
class FeslDate {
public:
    ~FeslDate();
    FeslDate* vfunction3(unsigned char flags);
};
}

// FUNCTION: 0x00433DE0
Fesl::FeslDate* Fesl::FeslDate::vfunction3(unsigned char flags)
{
    this->~FeslDate();
    if ((flags & 1) != 0)
        FESL::Free(this, 0xa8);
    return this;
}
