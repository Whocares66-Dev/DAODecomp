// Candidate for 0x0062F9D0 CCParty::GetActiveCount.

class CCParty {
public:
    int pad0[0x238 / 4];
    int activeBegin;
    int activeEnd;
    int GetActiveCount();
};

// FUNCTION: 0x0062F9D0
int CCParty::GetActiveCount()
{
    if (this->activeBegin == 0) {
        return 0;
    }
    return (this->activeEnd - this->activeBegin) >> 2;
}
