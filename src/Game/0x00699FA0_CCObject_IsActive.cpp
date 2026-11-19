// Candidate for 0x00699FA0 CCObject::IsActive. Check: python tools/daocheck.py <this file>

#pragma pack(1)
class CCObject {
public:
    int pad0[0x94];
    unsigned char unk250;
    unsigned char unk251;
    unsigned char unk252;
    unsigned char unk253;
    unsigned char unk254;
    unsigned char active;
    int pad1[0x56];
    unsigned char unk3AE;
    unsigned char unk3AF;
    unsigned char unk3B0;
    unsigned char deactivationPending;
    int IsActive();
};
#pragma pack()

// FUNCTION: 0x00699FA0
int CCObject::IsActive()
{
    if (active != 0 && deactivationPending == 0) {
        return 1;
    }
    return 0;
}
