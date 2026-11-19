// Candidate for 0x00A33A60 CNetLayer::EndSession.

class CNetLayer {
public:
    int EndSession();
private:
    char pad0[0x43114];
    int sessionOpen;
};

// FUNCTION: 0x00A33A60
int CNetLayer::EndSession()
{
    if (sessionOpen == 0)
        return 0;
    sessionOpen = 0;
    return 1;
}
