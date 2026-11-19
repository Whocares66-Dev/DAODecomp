// Candidate for 0x00699FD0 CCObject::ForScript_SetPlot. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCObject {
public:
    char pad0[0x2C4];
    unsigned char plot;
    void ForScript_SetPlot(unsigned char p);
};

// FUNCTION: 0x00699FD0
void CCObject::ForScript_SetPlot(unsigned char p)
{
    plot = p;
}
