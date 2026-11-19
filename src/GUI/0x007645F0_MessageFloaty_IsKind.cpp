// Candidate for 0x007645F0 MessageFloaty::IsKind. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class MessageFloaty {
public:
    bool IsKind(int kind);
};

// FUNCTION: 0x007645F0
bool MessageFloaty::IsKind(int kind)
{
    return kind == 2;
}
