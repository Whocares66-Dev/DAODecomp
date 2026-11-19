// Candidate for 0x00747B50 CAppearance::SetGender.

class CAppearance {
public:
    char pad0[0x50];                       // 0x00..0x4F
    unsigned char gender;                  // +0x50
    void SetGender(unsigned char gender);
};

// FUNCTION: 0x00747B50
void CAppearance::SetGender(unsigned char g)
{
    if ((unsigned char)(g - 1) <= 2) {
        gender = g;
        return;
    }
    gender = 1;
}
