// Candidate for 0x0063A240 CCParty::CloneObject.

class CCParty {
public:
    CCParty(const CCParty& other);
    void* CloneObject();
    int pad0[0x4b0 / 4];
};

// FUNCTION: 0x0063A240
void* CCParty::CloneObject()
{
    return new CCParty(*(CCParty*)((char*)this - 0x18));
}
