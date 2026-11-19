// Candidate for 0x0063A3B0 CCParty::Clone.

class CCParty {
public:
    void* CloneObject();
    void* Clone();
};

// FUNCTION: 0x0063A3B0
void* CCParty::Clone()
{
    void* p = CloneObject();
    if (p != 0) {
        return (char*)p + 0x18;
    }
    return 0;
}
