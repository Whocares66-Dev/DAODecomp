class CCObject {
public:
    unsigned char GetShownInRoom();
};

class Stub {
public:
    unsigned char GetByte_0xC();
};

class CCCreature {
public:
    int pad0[0x4F8 / 4];
    int isInPartyAttr[4];
    int pad1[(0x7F0 - 0x508) / 4];
    int stealthMode;
    int GetShownInRoom();
};

// FUNCTION: 0x006A0E70
int CCCreature::GetShownInRoom()
{
    if (((CCObject*)this)->GetShownInRoom())
    {
        unsigned char inParty = ((Stub*)isInPartyAttr)->GetByte_0xC();
        if (inParty != 0 || stealthMode == 0)
        {
            return 1;
        }
    }
    return 0;
}
