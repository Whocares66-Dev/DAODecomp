// Candidate for 0x0048C9B0 OnlineFeatures::CancelLogin. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class OnlineFeatures {
public:
    void CancelLogin();
    void Logout();
private:
    int pad0[57];          // 0x00..0xE4
    unsigned char unkE4;   // 0xE4
    unsigned char unkE5;   // 0xE5
};

// FUNCTION: 0x0048C9B0
void OnlineFeatures::CancelLogin()
{
    unkE4 = 1;
    unkE5 = 1;
    Logout();
}
