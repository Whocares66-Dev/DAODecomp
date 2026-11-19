// Candidate for 0x0048C590 OnlineFeatures::LogoutByPlayer. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class OnlineFeatures {
public:
    void Logout();
    void LogoutByPlayer();
private:
    int pad0[57];          // 0x00..0xE4
    unsigned char unkE4;   // 0xE4
};

// FUNCTION: 0x0048C590
void OnlineFeatures::LogoutByPlayer()
{
    unkE4 = 1;
    Logout();
}
