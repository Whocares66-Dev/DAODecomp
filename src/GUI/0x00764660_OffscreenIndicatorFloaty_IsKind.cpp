// Candidate for 0x00764660 OffscreenIndicatorFloaty::IsKind. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class OffscreenIndicatorFloaty {
public:
    bool IsKind(int kind);
};

// FUNCTION: 0x00764660
bool OffscreenIndicatorFloaty::IsKind(int kind)
{
    return kind == 5;
}
