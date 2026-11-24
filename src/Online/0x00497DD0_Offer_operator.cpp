#include "ECBase/ECString.h"


class Offer {
public:
    Offer();
    ~Offer();
    Offer& operator=(const Offer& other);
    ECBase::ECString unk00;
    ECBase::ECString unk1C;
    ECBase::ECString unk38;
    int unk54;
    ECBase::ECString unk58;
    ECBase::ECString unk74;
    ECBase::ECString unk90;
    ECBase::ECString unkAC;
    ECBase::ECString unkC8;
    ECBase::ECString unkE4;
    ECBase::ECString unk100;
    ECBase::ECString unk11C;
    ECBase::ECString unk138;
    ECBase::ECString unk154;
    unsigned char unk170;
    unsigned char unk171;
    unsigned char unk172;
    unsigned char unk173;
};

// FUNCTION: 0x00497DD0
Offer& Offer::operator=(const Offer& other)
{
    unk00 = other.unk00;
    unk1C = other.unk1C;
    unk38 = other.unk38;
    unk54 = other.unk54;
    unk58 = other.unk58;
    unk74 = other.unk74;
    unk90 = other.unk90;
    unkAC = other.unkAC;
    unkC8 = other.unkC8;
    unkE4 = other.unkE4;
    unk100 = other.unk100;
    unk11C = other.unk11C;
    unk138 = other.unk138;
    unk154 = other.unk154;
    unk170 = other.unk170;
    unk171 = other.unk171;
    unk172 = other.unk172;
    unk173 = other.unk173;
    return *this;
}
