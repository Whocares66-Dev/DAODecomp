// Candidate for 0x0041DC30 Fesl::FeslDateTime::operator=. Check: python tools/daocheck.py <this file>

namespace Fesl {
class FeslDateTime {
public:
    FeslDateTime();
    ~FeslDateTime();
    FeslDateTime& operator=(const FeslDateTime& rhs);
private:
    unsigned char unk0[4];
    unsigned char f4;
    unsigned char f5;
    unsigned short f6;
    unsigned char f8;
    unsigned char f9;
    unsigned char fa;
};
}

// FUNCTION: 0x0041DC30
namespace Fesl {
FeslDateTime& FeslDateTime::operator=(const FeslDateTime& rhs) {
    this->f4 = rhs.f4;
    this->f5 = rhs.f5;
    this->f6 = rhs.f6;
    this->f8 = rhs.f8;
    this->f9 = rhs.f9;
    this->fa = rhs.fa;
    return *this;
}
}
