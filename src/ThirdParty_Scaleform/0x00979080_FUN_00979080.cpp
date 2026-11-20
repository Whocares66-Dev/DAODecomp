// Candidate for 0x00979080 FUN_00979080. Check: python tools/daocheck.py <this file>

// Stand-in: 8 floats, written as a 2x4 block: row 0 = {1,0,0,0}-style pattern.
class FUN_00979080_Stand {
public:
    float f0, f1, f2, f3, f4, f5, f6, f7;
    void Init();
};

// FUNCTION: 0x00979080
void FUN_00979080_Stand::Init() {
    f0 = 1.0f;
    f2 = 1.0f;
    f4 = 1.0f;
    f6 = 1.0f;
    f1 = 0.0f;
    f3 = 0.0f;
    f5 = 0.0f;
    f7 = 0.0f;
}
