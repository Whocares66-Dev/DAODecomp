// Candidate for 0x00764600 MessageFloaty::HasStyle. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class MessageFloaty {
public:
    bool HasStyle(int style);
private:
    int pad0[0x14];   // 0x00..0x4F
    int unk50;        // 0x50
};

// FUNCTION: 0x00764600
bool MessageFloaty::HasStyle(int style)
{
    return style == unk50;
}
